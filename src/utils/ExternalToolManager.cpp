/*
 * This file is part of SparkNotePad.
 *
 * Adapted from Notepad++ Run menu and variable macro expansion concept
 * ($(FULL_CURRENT_PATH), $(CURRENT_DIRECTORY), $(FILE_NAME), etc.)
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "ExternalToolManager.h"
#include "ScintillaNext.h"
#include "ConfigIntegrityGuard.h"

#include <algorithm>
#include <array>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QSettings>
#include <QUrl>
#include <QDesktopServices>
#include <QStandardPaths>
#include <QUuid>

namespace {
QString stripShellControlChars(QString s) {
    s.remove(QLatin1Char('\0'));
    s.replace(QLatin1Char('\r'), QLatin1Char(' '));
    s.replace(QLatin1Char('\n'), QLatin1Char(' '));
    return s;
}

QString escapeForDoubleQuotes(const QString &raw) {
    QString out = stripShellControlChars(raw);
    out.replace(QLatin1Char('\\'), QStringLiteral("\\\\"));
    out.replace(QLatin1Char('"'), QStringLiteral("\\\""));
    out.replace(QLatin1Char('$'), QStringLiteral("\\$"));
    out.replace(QLatin1Char('`'), QStringLiteral("\\`"));
    return out;
}

QString quoteForPosixShell(const QString &raw) {
    QString clean = stripShellControlChars(raw);
    clean.replace(QLatin1Char('\''), QStringLiteral("'\\''"));
    return QStringLiteral("'") + clean + QStringLiteral("'");
}

void replacePlaceholderContextually(QString &target, const QString &placeholder, const QString &rawValue) {
    qsizetype searchPos = 0;
    while (true) {
        const qsizetype idx = target.indexOf(placeholder, searchPos);
        if (idx < 0) {
            break;
        }
        const qsizetype afterIdx = idx + placeholder.size();
        const bool wrappedInDoubleQuotes = (idx > 0 && target.at(idx - 1) == QLatin1Char('"') &&
                                            afterIdx < target.size() && target.at(afterIdx) == QLatin1Char('"'));
        const QString replacement =
            wrappedInDoubleQuotes ? escapeForDoubleQuotes(rawValue) : quoteForPosixShell(rawValue);
        target.replace(idx, placeholder.size(), replacement);
        searchPos = idx + replacement.size();
    }
}
}  // namespace

QString ExternalToolManager::posixShellExecutable() {
    QString shellExe = QStandardPaths::findExecutable(QStringLiteral("bash"));
    if (shellExe.isEmpty()) {
        shellExe = QStandardPaths::findExecutable(QStringLiteral("sh"));
    }
    if (shellExe.isEmpty()) {
        shellExe = QStringLiteral("/bin/sh");
    }
    return shellExe;
}

QString ExternalToolManager::getSelectedOrCurrentWord(ScintillaNext *editor) {
    if (!editor) {
        return {};
    }

    const auto selStart = static_cast<int>(editor->selectionNStart(0));
    if (const auto selEnd = static_cast<int>(editor->selectionNEnd(0)); selEnd > selStart) {
        const int len = selEnd - selStart;
        QByteArray bytes(len + 1, '\0');
        editor->getRange(selStart, selEnd, bytes.data());
        bytes.resize(len);
        return QString::fromUtf8(bytes);
    }

    // Fallback to word under caret
    const auto pos = static_cast<int>(editor->currentPos());
    const auto wStart = static_cast<int>(editor->wordStartPosition(pos, true));
    if (const auto wEnd = static_cast<int>(editor->wordEndPosition(pos, true)); wEnd > wStart) {
        const int len = wEnd - wStart;
        QByteArray bytes(len + 1, '\0');
        editor->getRange(wStart, wEnd, bytes.data());
        bytes.resize(len);
        return QString::fromUtf8(bytes);
    }

    return {};
}

QString ExternalToolManager::expandVariables(const QString &cmdTemplate, ScintillaNext *editor) {
    QString result = cmdTemplate;
    if (result.isEmpty()) {
        return result;
    }

    QString fullPath;
    QString dirPath;
    QString fileName;
    QString namePart;
    QString extPart;
    int line = 1;
    int col = 1;

    if (editor) {
        if (editor->isFile()) {
            QFileInfo const fi = editor->getFileInfo();
            fullPath = fi.canonicalFilePath();
            if (fullPath.isEmpty()) {
                fullPath = fi.absoluteFilePath();
            }
            dirPath = fi.dir().canonicalPath();
            if (dirPath.isEmpty()) {
                dirPath = fi.dir().absolutePath();
            }
            fileName = fi.fileName();
            namePart = fi.completeBaseName();
            extPart = fi.suffix();
        }

        line = static_cast<int>(editor->lineFromPosition(editor->currentPos())) + 1;
        col = static_cast<int>(editor->column(editor->currentPos())) + 1;
    }

    const QString currentWord = getSelectedOrCurrentWord(editor);
    const QString appDir = QCoreApplication::applicationDirPath();

    replacePlaceholderContextually(result, QStringLiteral("$(FULL_CURRENT_PATH)"), fullPath);
    replacePlaceholderContextually(result, QStringLiteral("$(CURRENT_DIRECTORY)"), dirPath);
    replacePlaceholderContextually(result, QStringLiteral("$(FILE_NAME)"), fileName);
    replacePlaceholderContextually(result, QStringLiteral("$(NAME_PART)"), namePart);
    replacePlaceholderContextually(result, QStringLiteral("$(EXT_PART)"), extPart);
    replacePlaceholderContextually(result, QStringLiteral("$(CURRENT_WORD)"), currentWord);
    result.replace(QStringLiteral("$(CURRENT_LINE)"), QString::number(line));
    result.replace(QStringLiteral("$(CURRENT_COLUMN)"), QString::number(col));
    replacePlaceholderContextually(result, QStringLiteral("$(APP_DIR)"), appDir);
    replacePlaceholderContextually(result, QStringLiteral("$(NOTEPAD_DIR)"), appDir);

    return result;
}

bool ExternalToolManager::executeCommand(const QString &commandLine, const QString &workingDir, bool inTerminal,
                                         QString *errorOut) {
    const QString trimmed = commandLine.trimmed();
    if (trimmed.isEmpty()) {
        if (errorOut) {
            *errorOut = tr("Command line is empty.");
        }
        return false;
    }

    // Security: Validate external command to prevent shell hijacking & privilege escalation
    if (!ConfigIntegrityGuard::isExternalCommandSafe(trimmed, errorOut)) {
        return false;
    }

    if (inTerminal) {
        openTerminal(workingDir, trimmed);
        return true;
    }

    // Direct background execution
#ifdef Q_OS_WIN
    bool ok = QProcess::startDetached(QStringLiteral("cmd.exe"), {QStringLiteral("/c"), trimmed}, workingDir);
#else
    bool const ok = QProcess::startDetached(posixShellExecutable(), {QStringLiteral("-c"), trimmed}, workingDir);
#endif

    if (!ok && errorOut) {
        *errorOut = tr("Failed to start process: %1").arg(trimmed);
    }
    return ok;
}

bool ExternalToolManager::executeTool(const ExternalTool &tool, ScintillaNext *editor, QString *errorOut) {
    if (tool.saveBeforeRun && editor && !editor->isSavedToDisk()) {
        editor->save();
    }

    const QString expandedCmd = expandVariables(tool.command, editor);
    QString expandedDir = expandVariables(tool.workingDirectory, editor);

    if (expandedDir.isEmpty() && editor && editor->isFile()) {
        expandedDir = editor->getFileInfo().dir().absolutePath();
    }

    return executeCommand(expandedCmd, expandedDir, tool.runInTerminal, errorOut);
}

void ExternalToolManager::openTerminal(const QString &dirPath, const QString &cmdToRun) {
    QString workDir = dirPath;
    if (workDir.isEmpty()) {
        workDir = QDir::currentPath();
    }

#ifdef Q_OS_MACOS
    if (cmdToRun.isEmpty()) {
        QProcess::startDetached(QStringLiteral("open"), {QStringLiteral("-a"), QStringLiteral("Terminal"), workDir});
    } else {
        QString fullShellCmd = cmdToRun;
        if (!workDir.isEmpty()) {
            fullShellCmd = QStringLiteral("cd %1 && %2").arg(quoteForPosixShell(workDir), cmdToRun);
        }
        QString escapedCmd = stripShellControlChars(fullShellCmd);
        escapedCmd.replace(QLatin1Char('\\'), QStringLiteral("\\\\"));
        escapedCmd.replace(QLatin1Char('"'), QStringLiteral("\\\""));
        QString const appleScript = QStringLiteral("tell application \"Terminal\" to do script \"%1\"").arg(escapedCmd);
        QProcess::startDetached(QStringLiteral("osascript"),
                                {QStringLiteral("-e"), QStringLiteral("tell application \"Terminal\" to activate"),
                                 QStringLiteral("-e"), appleScript});
    }
#elif defined(Q_OS_WIN)
    QString finalCmd = cmdToRun;
    if (finalCmd.isEmpty()) {
        finalCmd = QStringLiteral("title SparkNotePad Terminal");
    }
    QProcess::startDetached(QStringLiteral("cmd.exe"), {QStringLiteral("/k"), finalCmd}, workDir);
#else
    // Linux / BSD
    QString term = qEnvironmentVariable("TERMINAL");
    if (term.isEmpty()) {
        const QStringList candidates = {QStringLiteral("x-terminal-emulator"),
                                        QStringLiteral("gnome-terminal"),
                                        QStringLiteral("konsole"),
                                        QStringLiteral("xfce4-terminal"),
                                        QStringLiteral("alacritty"),
                                        QStringLiteral("kitty"),
                                        QStringLiteral("xterm")};
        const auto it = std::find_if(candidates.cbegin(), candidates.cend(),
                                     [](const QString &c) { return !QStandardPaths::findExecutable(c).isEmpty(); });
        if (it != candidates.cend()) {
            term = *it;
        }
    }
    if (term.isEmpty()) {
        term = QStringLiteral("xterm");
    }

    const QString shellExe = posixShellExecutable();
    const QString interactiveScript = QStringLiteral("%1; exec %2").arg(cmdToRun, quoteForPosixShell(shellExe));

    if (cmdToRun.isEmpty()) {
        QProcess::startDetached(term, {}, workDir);
    } else {
        if (term.contains(QStringLiteral("gnome-terminal"))) {
            QProcess::startDetached(term, {QStringLiteral("--working-directory=") + workDir, QStringLiteral("--"),
                                           shellExe, QStringLiteral("-c"), interactiveScript});
        } else if (term.contains(QStringLiteral("konsole"))) {
            QProcess::startDetached(term, {QStringLiteral("--workdir"), workDir, QStringLiteral("-e"), shellExe,
                                           QStringLiteral("-c"), interactiveScript});
        } else {
            QProcess::startDetached(term, {QStringLiteral("-e"), shellExe, QStringLiteral("-c"), interactiveScript},
                                    workDir);
        }
    }
#endif
}

void ExternalToolManager::revealInFileManager(const QString &filePath) {
    if (filePath.isEmpty()) {
        return;
    }

#ifdef Q_OS_MACOS
    QProcess::startDetached(QStringLiteral("open"), {QStringLiteral("-R"), filePath});
#elif defined(Q_OS_WIN)
    QProcess::startDetached(QStringLiteral("explorer.exe"),
                            {QStringLiteral("/select,"), QDir::toNativeSeparators(filePath)});
#else
    QFileInfo fi(filePath);
    QString dir = fi.isDir() ? filePath : fi.dir().absolutePath();
    QProcess::startDetached(QStringLiteral("xdg-open"), {dir});
#endif
}

void ExternalToolManager::openInBrowser(const QString &pathOrUrl) {
    if (pathOrUrl.isEmpty()) {
        return;
    }

    if (pathOrUrl.startsWith(QStringLiteral("http://"), Qt::CaseInsensitive) ||
        pathOrUrl.startsWith(QStringLiteral("https://"), Qt::CaseInsensitive) ||
        pathOrUrl.startsWith(QStringLiteral("file://"), Qt::CaseInsensitive)) {
        QDesktopServices::openUrl(QUrl(pathOrUrl));
    } else {
        QDesktopServices::openUrl(QUrl::fromLocalFile(pathOrUrl));
    }
}

void ExternalToolManager::webSearch(const QString &query, const QString &service) {
    const QString trimmed = query.trimmed();
    const QString encoded = QString::fromUtf8(QUrl::toPercentEncoding(trimmed));
    QString urlStr;

    if (service == QStringLiteral("wikipedia")) {
        urlStr = trimmed.isEmpty()
                     ? QStringLiteral("https://en.wikipedia.org/wiki/Special:Search?search=")
                     : QStringLiteral("https://en.wikipedia.org/wiki/Special:Search?search=%1").arg(encoded);
    } else if (service == QStringLiteral("php")) {
        urlStr = trimmed.isEmpty() ? QStringLiteral("https://www.php.net/")
                                   : QStringLiteral("https://www.php.net/manual-lookup.php?pattern=%1").arg(encoded);
    } else if (service == QStringLiteral("rust")) {
        urlStr = trimmed.isEmpty() ? QStringLiteral("https://doc.rust-lang.org/std/")
                                   : QStringLiteral("https://doc.rust-lang.org/std/?search=%1").arg(encoded);
    } else if (service == QStringLiteral("python")) {
        urlStr = trimmed.isEmpty() ? QStringLiteral("https://docs.python.org/3/")
                                   : QStringLiteral("https://docs.python.org/3/search.html?q=%1").arg(encoded);
    } else if (service == QStringLiteral("github")) {
        urlStr = QStringLiteral("https://github.com/search?q=%1").arg(encoded);
    } else if (service == QStringLiteral("stackoverflow")) {
        urlStr = QStringLiteral("https://stackoverflow.com/search?q=%1").arg(encoded);
    } else {
        // Default Google
        urlStr = QStringLiteral("https://www.google.com/search?q=%1").arg(encoded);
    }

    QDesktopServices::openUrl(QUrl(urlStr));
}

namespace {
QString resolveInterpreterCommand(const QString &ext, const QString &filePath, ScintillaNext *editor) {
    static const QMap<QString, QString> s_extMap = {{QStringLiteral("py"), QStringLiteral("python3 \"%1\"")},
                                                    {QStringLiteral("js"), QStringLiteral("node \"%1\"")},
                                                    {QStringLiteral("mjs"), QStringLiteral("node \"%1\"")},
                                                    {QStringLiteral("cjs"), QStringLiteral("node \"%1\"")},
                                                    {QStringLiteral("ts"), QStringLiteral("npx ts-node \"%1\"")},
                                                    {QStringLiteral("sh"), QStringLiteral("bash \"%1\"")},
                                                    {QStringLiteral("bash"), QStringLiteral("bash \"%1\"")},
                                                    {QStringLiteral("zsh"), QStringLiteral("zsh \"%1\"")},
                                                    {QStringLiteral("rb"), QStringLiteral("ruby \"%1\"")},
                                                    {QStringLiteral("pl"), QStringLiteral("perl \"%1\"")},
                                                    {QStringLiteral("php"), QStringLiteral("php \"%1\"")},
                                                    {QStringLiteral("lua"), QStringLiteral("lua \"%1\"")},
                                                    {QStringLiteral("go"), QStringLiteral("go run \"%1\"")}};

    if (const auto it = s_extMap.constFind(ext); it != s_extMap.constEnd()) {
        QString tmpl = it.value();
        if ((ext == QLatin1String("sh") || ext == QLatin1String("bash")) &&
            QStandardPaths::findExecutable(QStringLiteral("bash")).isEmpty()) {
            tmpl = QStringLiteral("sh \"%1\"");
        }
        return tmpl.arg(escapeForDoubleQuotes(filePath));
    }

    if (!editor) {
        return {};
    }

    if (const auto lineLen = static_cast<int>(editor->lineLength(0)); lineLen <= 2) {
        return {};
    }

    const QByteArray firstLineBytes = editor->getLine(0);
    const QString firstLine = QString::fromUtf8(firstLineBytes).trimmed();
    if (!firstLine.startsWith(QStringLiteral("#!"))) {
        return {};
    }

    const QString shebang = firstLine.mid(2).trimmed();
    static constexpr std::array<std::pair<const char *, const char *>, 8> shebangInterpreters = {{{"python", "python3"},
                                                                                                  {"node", "node"},
                                                                                                  {"bash", "bash"},
                                                                                                  {"sh", "sh"},
                                                                                                  {"perl", "perl"},
                                                                                                  {"ruby", "ruby"},
                                                                                                  {"php", "php"},
                                                                                                  {"lua", "lua"}}};
    for (const auto &[name, interp] : shebangInterpreters) {
        if (shebang.contains(QLatin1String(name))) {
            QString chosen = QString::fromLatin1(interp);
            if (chosen == QLatin1String("bash") && QStandardPaths::findExecutable(QStringLiteral("bash")).isEmpty()) {
                chosen = QStringLiteral("sh");
            }
            return QStringLiteral("%1 \"%2\"").arg(chosen, escapeForDoubleQuotes(filePath));
        }
    }
    return {};
}
}  // namespace

bool ExternalToolManager::runCurrentFileWithInterpreter(ScintillaNext *editor, QString *errorOut) {
    if (!editor) {
        if (errorOut) {
            *errorOut = tr("No active editor.");
        }
        return false;
    }

    if (!editor->isFile()) {
        if (errorOut) {
            *errorOut = tr("Current file must be saved to disk before running.");
        }
        return false;
    }

    if (!editor->isSavedToDisk()) {
        editor->save();
    }

    const QFileInfo fi = editor->getFileInfo();
    const QString filePath = fi.canonicalFilePath().isEmpty() ? fi.absoluteFilePath() : fi.canonicalFilePath();
    const QString ext = fi.suffix().toLower();
    const QString workDir = fi.dir().canonicalPath().isEmpty() ? fi.dir().absolutePath() : fi.dir().canonicalPath();

    if (ext == QStringLiteral("html") || ext == QStringLiteral("htm")) {
        openInBrowser(filePath);
        return true;
    }

    QString cmd = resolveInterpreterCommand(ext, filePath, editor);
    if (cmd.isEmpty()) {
        // Fallback: execute file directly if executable, or open in terminal
        cmd = QStringLiteral("\"%1\"").arg(escapeForDoubleQuotes(filePath));
    }

    openTerminal(workDir, cmd);
    return true;
}

QList<ExternalTool> ExternalToolManager::loadCustomTools() {
    QList<ExternalTool> tools;
    QSettings settings(QStringLiteral("SparkNotePad"), QStringLiteral("SparkNotePad"));
    int const size = settings.beginReadArray(QStringLiteral("ExternalTools"));

    if (size == 0) {
        settings.endArray();
        // Return default preset tools
        ExternalTool t1;
        t1.id = QStringLiteral("preset-python");
        t1.name = QStringLiteral("Run with Python");
        t1.command = QStringLiteral("python3 \"$(FULL_CURRENT_PATH)\"");
        t1.runInTerminal = true;
        t1.saveBeforeRun = true;
        tools.append(t1);

        ExternalTool t2;
        t2.id = QStringLiteral("preset-node");
        t2.name = QStringLiteral("Run with Node.js");
        t2.command = QStringLiteral("node \"$(FULL_CURRENT_PATH)\"");
        t2.runInTerminal = true;
        t2.saveBeforeRun = true;
        tools.append(t2);

        ExternalTool t3;
        t3.id = QStringLiteral("preset-bash");
        t3.name = QStringLiteral("Run in Shell");
        t3.command = QStandardPaths::findExecutable(QStringLiteral("bash")).isEmpty()
                         ? QStringLiteral("sh \"$(FULL_CURRENT_PATH)\"")
                         : QStringLiteral("bash \"$(FULL_CURRENT_PATH)\"");
        t3.runInTerminal = true;
        t3.saveBeforeRun = true;
        tools.append(t3);

        ExternalTool t4;
        t4.id = QStringLiteral("preset-browser");
        t4.name = QStringLiteral("Preview in Browser");
        t4.command = QStringLiteral("$(FULL_CURRENT_PATH)");
        t4.runInTerminal = false;
        t4.saveBeforeRun = true;
        tools.append(t4);

        saveCustomTools(tools);
        return tools;
    }

    for (int i = 0; i < size; ++i) {
        settings.setArrayIndex(i);
        ExternalTool t;
        t.id = settings.value(QStringLiteral("id")).toString();
        t.name = settings.value(QStringLiteral("name")).toString();
        t.command = settings.value(QStringLiteral("command")).toString();
        t.workingDirectory = settings.value(QStringLiteral("workingDirectory")).toString();
        t.shortcut = settings.value(QStringLiteral("shortcut")).toString();
        t.runInTerminal = settings.value(QStringLiteral("runInTerminal"), true).toBool();
        t.saveBeforeRun = settings.value(QStringLiteral("saveBeforeRun"), true).toBool();
        if (!t.name.isEmpty() && !t.command.isEmpty()) {
            tools.append(t);
        }
    }
    settings.endArray();
    return tools;
}

void ExternalToolManager::saveCustomTools(const QList<ExternalTool> &tools) {
    QSettings settings(QStringLiteral("SparkNotePad"), QStringLiteral("SparkNotePad"));
    settings.beginWriteArray(QStringLiteral("ExternalTools"));
    for (int i = 0; i < tools.size(); ++i) {
        settings.setArrayIndex(i);
        const auto &t = tools.at(i);
        settings.setValue(QStringLiteral("id"),
                          t.id.isEmpty() ? QUuid::createUuid().toString(QUuid::WithoutBraces) : t.id);
        settings.setValue(QStringLiteral("name"), t.name);
        settings.setValue(QStringLiteral("command"), t.command);
        settings.setValue(QStringLiteral("workingDirectory"), t.workingDirectory);
        settings.setValue(QStringLiteral("shortcut"), t.shortcut);
        settings.setValue(QStringLiteral("runInTerminal"), t.runInTerminal);
        settings.setValue(QStringLiteral("saveBeforeRun"), t.saveBeforeRun);
    }
    settings.endArray();
}

void ExternalToolManager::addCustomTool(const ExternalTool &tool) {
    auto tools = loadCustomTools();
    ExternalTool t = tool;
    if (t.id.isEmpty()) {
        t.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    }
    tools.append(t);
    saveCustomTools(tools);
}

void ExternalToolManager::deleteCustomTool(const QString &id) {
    auto tools = loadCustomTools();
    tools.removeIf([&id](const ExternalTool &tool) { return tool.id == id; });
    saveCustomTools(tools);
}

QStringList ExternalToolManager::loadCommandHistory() {
    QSettings const settings(QStringLiteral("SparkNotePad"), QStringLiteral("SparkNotePad"));
    return settings.value(QStringLiteral("RunDialog/History")).toStringList();
}

void ExternalToolManager::addCommandToHistory(const QString &cmd) {
    if (cmd.trimmed().isEmpty()) {
        return;
    }

    QStringList history = loadCommandHistory();
    history.removeAll(cmd);
    history.prepend(cmd);
    while (history.size() > 25) {
        history.removeLast();
    }
    QSettings settings(QStringLiteral("SparkNotePad"), QStringLiteral("SparkNotePad"));
    settings.setValue(QStringLiteral("RunDialog/History"), history);
}
