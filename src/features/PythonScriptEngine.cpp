/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry DS Alsyundawy (SparkNotePad Maintainer)
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "PythonScriptEngine.h"
#include "ScintillaNext.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QPointer>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTimer>
#include <QVersionNumber>

namespace {
QString formatCombinedOutput(const QString &stdOut, const QString &stdErr) {
    if (!stdOut.isEmpty() && !stdErr.isEmpty()) {
        return stdOut + QStringLiteral("\n[STDERR]\n") + stdErr;
    }
    if (!stdOut.isEmpty()) {
        return stdOut;
    }
    return stdErr;
}

QString extractEditorPythonCode(ScintillaNext *editor, bool &hasSelection) {
    hasSelection = (editor->selectionStart() != editor->selectionEnd());
    if (hasSelection) {
        return QString::fromUtf8(editor->get_text_range(static_cast<int>(editor->selectionStart()),
                                                        static_cast<int>(editor->selectionEnd())));
    }
    return QString::fromUtf8(editor->get_text_range(0, static_cast<int>(editor->length())));
}

void applyEditorPythonOutput(ScintillaNext *editor, bool replaceSelection, bool hasSelection,
                             const QString &combinedOutput) {
    const QByteArray utf8 = combinedOutput.toUtf8();
    if (replaceSelection && hasSelection) {
        editor->replaceSel(utf8.constData());
    } else {
        const sptr_t docEnd = editor->length();
        const QByteArray payload = QByteArray("\n") + utf8;
        editor->insertText(docEnd, payload.constData());
        editor->gotoPos(docEnd + utf8.length() + 1);
    }
}
}  // namespace

PythonScriptTask::PythonScriptTask(const QString &interpreter, const QStringList &args, const QByteArray &stdinPayload,
                                   int timeoutMs, QObject *parent)
    : QObject(parent),
      m_interpreter(interpreter),
      m_args(args),
      m_stdinPayload(stdinPayload),
      m_timeoutMs(timeoutMs),
      m_process(new QProcess(this)),
      m_timeoutTimer(new QTimer(this)) {
    m_timeoutTimer->setSingleShot(true);

    connect(m_timeoutTimer, &QTimer::timeout, this, [this]() {
        if (m_finished) {
            return;
        }
        if (m_process && m_process->state() != QProcess::NotRunning) {
            m_process->kill();
            m_process->waitForFinished(1000);
        }
        PythonExecutionResult res;
        res.success = false;
        res.errorMessage = QStringLiteral("Python script execution timed out (limit: %1ms).").arg(m_timeoutMs);
        res.standardError = res.errorMessage;
        res.combinedOutput = res.standardError;
        completeWithResult(res);
    });

    connect(m_process, &QProcess::finished, this, [this](int exitCode, QProcess::ExitStatus status) {
        if (m_finished) {
            return;
        }
        m_timeoutTimer->stop();
        PythonExecutionResult res;
        res.exitCode = exitCode;
        res.standardOutput = QString::fromUtf8(m_process->readAllStandardOutput());
        res.standardError = QString::fromUtf8(m_process->readAllStandardError());
        if (m_canceled) {
            res.success = false;
            res.errorMessage = QStringLiteral("Python script execution canceled.");
            if (res.standardError.isEmpty()) {
                res.standardError = res.errorMessage;
            }
        } else {
            res.success = (status == QProcess::NormalExit && exitCode == 0);
        }
        res.combinedOutput = formatCombinedOutput(res.standardOutput, res.standardError);
        completeWithResult(res);
    });

    connect(m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError err) {
        if (m_finished || err != QProcess::FailedToStart) {
            return;
        }
        m_timeoutTimer->stop();
        PythonExecutionResult res;
        res.success = false;
        res.errorMessage = QStringLiteral("Failed to launch Python interpreter: ") + m_interpreter;
        res.standardError = res.errorMessage;
        res.combinedOutput = res.standardError;
        completeWithResult(res);
    });
}

PythonScriptTask::~PythonScriptTask() {
    if (m_timeoutTimer) {
        m_timeoutTimer->stop();
    }
    if (m_process) {
        m_process->disconnect(this);
        if (m_process->state() != QProcess::NotRunning) {
            m_process->kill();
            m_process->waitForFinished(500);
        }
    }
}

bool PythonScriptTask::isRunning() const {
    return !m_finished && m_process && m_process->state() != QProcess::NotRunning;
}

void PythonScriptTask::cancel() {
    if (m_finished) {
        return;
    }
    m_canceled = true;
    m_timeoutTimer->stop();
    if (m_process && m_process->state() != QProcess::NotRunning) {
        m_process->kill();
    } else {
        PythonExecutionResult res;
        res.success = false;
        res.errorMessage = QStringLiteral("Python script execution canceled.");
        res.standardError = res.errorMessage;
        res.combinedOutput = res.standardError;
        completeWithResult(res);
    }
}

void PythonScriptTask::start() {
    if (m_finished) {
        return;
    }
    if (m_interpreter.isEmpty()) {
        PythonExecutionResult res;
        res.success = false;
        res.errorMessage = QStringLiteral("No Python 3 interpreter found.");
        res.standardError = res.errorMessage;
        res.combinedOutput = res.standardError;
        completeWithResult(res);
        return;
    }
    if (m_timeoutMs > 0) {
        m_timeoutTimer->start(m_timeoutMs);
    }
    m_process->start(m_interpreter, m_args);
    if (!m_stdinPayload.isEmpty()) {
        m_process->write(m_stdinPayload);
    }
    m_process->closeWriteChannel();
}

void PythonScriptTask::completeWithResult(const PythonExecutionResult &result) {
    if (m_finished) {
        return;
    }
    m_finished = true;
    m_timeoutTimer->stop();
    emit finished(result);
}

QString PythonScriptEngine::getPythonInterpreterPath() {
    // Search candidates prioritizing Python 3.15, 3.14, 3.13, then standard python3
    const QStringList candidateNames = {"python3.15", "python3.14", "python3.13", "python3", "python"};

    const QStringList standardPrefixes = {"/usr/local/bin",
                                          "/opt/homebrew/bin",
                                          "/usr/bin",
                                          "C:/Program Files/Python313",
                                          "C:/Program Files/Python314",
                                          "C:/Program Files/Python315"};

    for (const QString &candidate : candidateNames) {
        QString found = QStandardPaths::findExecutable(candidate);
        if (!found.isEmpty()) {
            return found;
        }

        for (const QString &prefix : standardPrefixes) {
            QString fullPath = QDir(prefix).filePath(candidate);
#ifdef Q_OS_WIN
            if (!fullPath.endsWith(".exe", Qt::CaseInsensitive)) {
                fullPath += ".exe";
            }
#endif
            if (QFileInfo::exists(fullPath) && QFileInfo(fullPath).isExecutable()) {
                return fullPath;
            }
        }
    }

    return QStringLiteral("python3");
}

QString PythonScriptEngine::getPythonVersion() {
    QString const interpreter = getPythonInterpreterPath();
    QProcess process;
    process.start(interpreter, QStringList() << "--version");
    if (process.waitForFinished(3000)) {
        QString ver = QString::fromUtf8(process.readAllStandardOutput()).trimmed();
        if (ver.isEmpty()) {
            ver = QString::fromUtf8(process.readAllStandardError()).trimmed();
        }
        return ver;
    }
    return QStringLiteral("Python 3.13+ (detected)");
}

bool PythonScriptEngine::isPython313OrNewer() {
    const QString ver = getPythonVersion();
    static const QRegularExpression kVerRegex(QStringLiteral(R"((\d+)\.(\d+))"));
    const QRegularExpressionMatch match = kVerRegex.match(ver);
    if (!match.hasMatch()) {
        return false;
    }
    const QVersionNumber version(match.captured(1).toInt(), match.captured(2).toInt());
    return version >= QVersionNumber(3, 13);
}

PythonExecutionResult PythonScriptEngine::executeCode(const QString &pythonCode, const QStringList &arguments) {
    PythonExecutionResult result;
    QString const interpreter = getPythonInterpreterPath();

    QProcess process;
    QStringList args;
    args << "-u" << "-c" << pythonCode;
    args.append(arguments);

    process.start(interpreter, args);
    if (!process.waitForStarted(3000)) {
        result.success = false;
        result.errorMessage = QStringLiteral("Failed to launch Python interpreter: ") + interpreter;
        result.standardError = result.errorMessage;
        return result;
    }

    // Safety timeout: 10 seconds max to prevent CPU hanging
    if (!process.waitForFinished(10000)) {
        process.kill();
        process.waitForFinished(1000);
        result.success = false;
        result.errorMessage = QStringLiteral("Python script execution timed out (limit: 10s).");
        result.standardError = result.errorMessage;
        return result;
    }

    result.exitCode = process.exitCode();
    result.success = (result.exitCode == 0);
    result.standardOutput = QString::fromUtf8(process.readAllStandardOutput());
    result.standardError = QString::fromUtf8(process.readAllStandardError());

    if (!result.standardOutput.isEmpty() && !result.standardError.isEmpty()) {
        result.combinedOutput = result.standardOutput + "\n[STDERR]\n" + result.standardError;
    } else if (!result.standardOutput.isEmpty()) {
        result.combinedOutput = result.standardOutput;
    } else {
        result.combinedOutput = result.standardError;
    }

    return result;
}

PythonExecutionResult PythonScriptEngine::executeFile(const QString &scriptFilePath, const QStringList &arguments) {
    PythonExecutionResult result;
    if (!QFileInfo::exists(scriptFilePath)) {
        result.success = false;
        result.errorMessage = QStringLiteral("Script file not found: ") + scriptFilePath;
        result.standardError = result.errorMessage;
        result.combinedOutput = result.errorMessage;
        return result;
    }

    QString const interpreter = getPythonInterpreterPath();
    QProcess process;
    QStringList args;
    args << "-u" << scriptFilePath;
    args.append(arguments);

    process.start(interpreter, args);
    if (!process.waitForStarted(3000)) {
        result.success = false;
        result.errorMessage = QStringLiteral("Failed to launch Python interpreter: ") + interpreter;
        result.standardError = result.errorMessage;
        result.combinedOutput = result.errorMessage;
        return result;
    }

    if (!process.waitForFinished(15000)) {
        process.kill();
        process.waitForFinished(1000);
        result.success = false;
        result.errorMessage = QStringLiteral("Python script execution timed out (limit: 15s).");
        result.standardError = result.errorMessage;
        result.combinedOutput = result.errorMessage;
        return result;
    }

    result.exitCode = process.exitCode();
    result.success = (result.exitCode == 0);
    result.standardOutput = QString::fromUtf8(process.readAllStandardOutput());
    result.standardError = QString::fromUtf8(process.readAllStandardError());
    result.combinedOutput = formatCombinedOutput(result.standardOutput, result.standardError);

    return result;
}

bool PythonScriptEngine::executeInEditor(ScintillaNext *editor, bool replaceSelection, QString *outMessage) {
    if (!editor) {
        if (outMessage) {
            *outMessage = QStringLiteral("No active editor.");
        }
        return false;
    }

    bool hasSelection = false;
    const QString codeToRun = extractEditorPythonCode(editor, hasSelection);

    if (codeToRun.trimmed().isEmpty()) {
        if (outMessage) {
            *outMessage = QStringLiteral("No code to execute.");
        }
        return false;
    }

    PythonExecutionResult const execRes = executeCode(codeToRun);
    if (!execRes.success && execRes.combinedOutput.isEmpty()) {
        if (outMessage) {
            *outMessage = QStringLiteral("Execution error: exit code ") + QString::number(execRes.exitCode);
        }
        return false;
    }

    applyEditorPythonOutput(editor, replaceSelection, hasSelection, execRes.combinedOutput);

    if (outMessage) {
        *outMessage = execRes.success ? QStringLiteral("Script executed successfully.")
                                      : QStringLiteral("Execution returned warnings/errors.");
    }

    return execRes.success;
}

PythonScriptTask *PythonScriptEngine::startExecuteCodeAsync(const QString &pythonCode, const QStringList &arguments,
                                                            QObject *parent, int timeoutMs) {
    const QString interpreter = getPythonInterpreterPath();
    QStringList args;
    args << QStringLiteral("-u") << QStringLiteral("-");
    args.append(arguments);

    auto *task = new PythonScriptTask(interpreter, args, pythonCode.toUtf8(), timeoutMs, parent);
    task->start();
    return task;
}

PythonScriptTask *PythonScriptEngine::startExecuteFileAsync(const QString &scriptFilePath, const QStringList &arguments,
                                                            QObject *parent, int timeoutMs) {
    if (!QFileInfo::exists(scriptFilePath)) {
        auto *task = new PythonScriptTask(QString(), {}, QByteArray(), timeoutMs, parent);
        PythonExecutionResult res;
        res.success = false;
        res.errorMessage = QStringLiteral("Script file not found: ") + scriptFilePath;
        res.standardError = res.errorMessage;
        res.combinedOutput = res.standardError;
        QTimer::singleShot(0, task, [task, res]() { task->completeWithResult(res); });
        return task;
    }

    const QString interpreter = getPythonInterpreterPath();
    QStringList args;
    args << QStringLiteral("-u") << scriptFilePath;
    args.append(arguments);

    auto *task = new PythonScriptTask(interpreter, args, QByteArray(), timeoutMs, parent);
    task->start();
    return task;
}

PythonScriptTask *PythonScriptEngine::startExecuteInEditorAsync(
    ScintillaNext *editor, bool replaceSelection, std::function<void(bool ok, const QString &message)> onComplete,
    int timeoutMs, QObject *parent) {
    if (!editor) {
        if (onComplete) {
            onComplete(false, QStringLiteral("No active editor."));
        }
        return nullptr;
    }

    bool hasSelection = false;
    const QString codeToRun = extractEditorPythonCode(editor, hasSelection);

    if (codeToRun.trimmed().isEmpty()) {
        if (onComplete) {
            onComplete(false, QStringLiteral("No code to execute."));
        }
        return nullptr;
    }

    const QPointer<ScintillaNext> guardedEditor(editor);
    auto *task = startExecuteCodeAsync(codeToRun, {}, parent, timeoutMs);
    QObject::connect(
        task, &PythonScriptTask::finished, task,
        [guardedEditor, replaceSelection, hasSelection,
         onComplete = std::move(onComplete)](const PythonExecutionResult &execRes) {
            if (!execRes.success && execRes.combinedOutput.isEmpty()) {
                if (onComplete) {
                    onComplete(false,
                               QStringLiteral("Execution error: exit code ") + QString::number(execRes.exitCode));
                }
                return;
            }

            if (guardedEditor) {
                applyEditorPythonOutput(guardedEditor, replaceSelection, hasSelection, execRes.combinedOutput);
            }

            if (onComplete) {
                onComplete(execRes.success, execRes.success ? QStringLiteral("Script executed successfully.")
                                                            : QStringLiteral("Execution returned warnings/errors."));
            }
        });
    return task;
}
