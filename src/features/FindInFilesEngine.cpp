/*
 * This file is part of SparkNotePad.
 *
 * Cross-platform streaming Find in Files engine (macOS / Linux / FreeBSD).
 * Features canonical symlink-loop protection, binary-file skipping,
 * ReDoS validation, responsive cancellation, and optional runtime `rg` backend.
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "FindInFilesEngine.h"

#include "utils/ExtendedSearchParser.h"
#include "utils/RegexSafetyEngine.h"

#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>
#include <QStringView>

#include <algorithm>
#include <array>
#include <set>
#include <utility>

#ifdef Q_OS_UNIX
#include <sys/stat.h>
#endif

namespace {

constexpr qsizetype kBinaryProbeBytes = 4096;
constexpr int kCancelCheckLineStride = 128;

using DevInode = std::pair<quint64, quint64>;

bool registerDirIfUnvisited(const QString &canonDir, QSet<QString> &visitedCanonDirs,
                            std::set<DevInode> &visitedDirInodes) {
    if (canonDir.isEmpty() || visitedCanonDirs.contains(canonDir)) {
        return false;
    }
#ifdef Q_OS_UNIX
    struct stat st{};
    const QByteArray nativePath = QFile::encodeName(canonDir);
    if (::stat(nativePath.constData(), &st) == 0) {
        const DevInode devIno{static_cast<quint64>(st.st_dev), static_cast<quint64>(st.st_ino)};
        if (!visitedDirInodes.insert(devIno).second) {
            return false;
        }
    }
#else
    Q_UNUSED(visitedDirInodes);
#endif
    visitedCanonDirs.insert(canonDir);
    return true;
}

QList<QRegularExpression> compileGlobRegexes(const QStringList &globs) {
    QList<QRegularExpression> regexes;
    regexes.reserve(globs.size());
    for (const QString &g : globs) {
        const QString wc = QRegularExpression::wildcardToRegularExpression(g);
        QRegularExpression re(wc, QRegularExpression::CaseInsensitiveOption);
        if (re.isValid()) {
            regexes.append(std::move(re));
        }
    }
    return regexes;
}

bool matchesAnyGlob(const QString &name, const QList<QRegularExpression> &globs) {
    return std::ranges::any_of(globs, [&name](const QRegularExpression &re) { return re.match(name).hasMatch(); });
}

bool looksBinaryFile(QFile &file) {
    std::array<char, kBinaryProbeBytes> probe{};
    const qint64 n = file.read(probe.data(), static_cast<qint64>(probe.size()));
    file.seek(0);
    if (n <= 0) {
        return false;
    }
    return std::any_of(probe.begin(), probe.begin() + static_cast<std::ptrdiff_t>(n), [](char c) { return c == '\0'; });
}

bool canUseRipgrepBackend(const FindInFilesRequest &request, QString &outRgExe) {
    if (!request.preferRipgrep || request.extendedMode || request.regexMatchesNewline) {
        return false;
    }
    outRgExe = FindInFilesEngine::findRipgrepExecutable();
    return !outRgExe.isEmpty();
}

void computeLineAndColumns(const QByteArray &data, qsizetype matchStart, qsizetype matchLen, qsizetype &ioCursorOffset,
                           int &ioCursorLine, int &outLineNumber, int &outStartCol, int &outEndCol,
                           QString &outPreview) {
    qsizetype lineStart = (matchStart > 0) ? data.lastIndexOf('\n', matchStart - 1) : -1;
    lineStart = (lineStart < 0) ? 0 : (lineStart + 1);
    qsizetype lineEnd = data.indexOf('\n', matchStart);
    if (lineEnd < 0) {
        lineEnd = data.size();
    }
    if (lineEnd > lineStart && data.at(lineEnd - 1) == '\r') {
        --lineEnd;
    }

    // Advance incrementally from last counted offset to stay O(N) across many matches.
    if (lineStart < ioCursorOffset) {
        ioCursorOffset = 0;
        ioCursorLine = 0;
    }
    for (qsizetype i = ioCursorOffset; i < lineStart; ++i) {
        if (data.at(i) == '\n') {
            ++ioCursorLine;
        }
    }
    ioCursorOffset = lineStart;

    outLineNumber = ioCursorLine;
    outStartCol = static_cast<int>(std::max<qsizetype>(0, matchStart - lineStart));
    outEndCol = static_cast<int>(std::max<qsizetype>(outStartCol, matchStart + matchLen - lineStart));
    outPreview = FindInFilesEngine::clipLinePreview(
        QString::fromUtf8(data.constData() + lineStart, static_cast<int>(lineEnd - lineStart)));
}

void emitFileResult(const std::function<void(const FindInFilesFileResult &)> &onFile,
                    FindInFilesFileResult &&fileResult) {
    if (onFile && !fileResult.matches.isEmpty()) {
        onFile(fileResult);
    }
}

bool prepareSearchRegex(const FindInFilesRequest &request, QRegularExpression &outRegex, QString &outError) {
    QString effectivePattern = request.pattern;
    if (request.extendedMode) {
        effectivePattern = ExtendedSearchParser::parse(effectivePattern);
    }

    if (request.regexMode) {
        QString redosDesc;
        if (!RegexSafetyEngine::isSafeRegex(effectivePattern, &redosDesc)) {
            outError = redosDesc;
            return false;
        }
    } else {
        effectivePattern = QRegularExpression::escape(effectivePattern);
        if (request.wholeWord) {
            effectivePattern = QStringLiteral("\\b") + effectivePattern + QStringLiteral("\\b");
        }
    }

    if (request.regexMode && request.wholeWord) {
        effectivePattern = QStringLiteral("\\b(?:") + effectivePattern + QStringLiteral(")\\b");
    }

    QRegularExpression::PatternOptions opts = QRegularExpression::NoPatternOption;
    if (!request.matchCase) {
        opts |= QRegularExpression::CaseInsensitiveOption;
    }
    if (request.regexMatchesNewline) {
        opts |= QRegularExpression::DotMatchesEverythingOption;
        opts |= QRegularExpression::MultilineOption;
    }

    outRegex = QRegularExpression(effectivePattern, opts);
    if (!outRegex.isValid()) {
        outError = outRegex.errorString();
        return false;
    }
    return true;
}

void searchSingleFileLines(const QString &filePath, const QRegularExpression &regex, qint64 maxFileBytes,
                           int maxRemaining, const std::atomic_bool *cancelFlag, FindInFilesFileResult &outResult,
                           bool &outTruncated) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    if (file.size() > maxFileBytes || looksBinaryFile(file)) {
        return;
    }

    constexpr qsizetype kMaxLineBytes = 1024 * 1024;
    outResult.filePath = filePath;
    int lineNum = 0;
    while (!file.atEnd()) {
        if (cancelFlag != nullptr && (lineNum % kCancelCheckLineStride == 0) &&
            cancelFlag->load(std::memory_order_acquire)) {
            return;
        }
        QByteArray rawLine = file.readLine(kMaxLineBytes + 2);
        if (rawLine.size() > kMaxLineBytes) {
            QByteArray tail = rawLine;
            while (!file.atEnd() && !tail.endsWith('\n')) {
                if (cancelFlag != nullptr && cancelFlag->load(std::memory_order_acquire)) {
                    return;
                }
                tail = file.readLine(65536);
                if (tail.isEmpty()) {
                    break;
                }
            }
            ++lineNum;
            continue;
        }
        if (rawLine.endsWith('\n')) {
            rawLine.chop(1);
        }
        if (rawLine.endsWith('\r')) {
            rawLine.chop(1);
        }

        const QString lineText = QString::fromUtf8(rawLine);
        QRegularExpressionMatchIterator it = regex.globalMatch(lineText);
        int lineHits = 0;
        int firstStartByte = 0;
        int firstEndByte = 0;
        while (it.hasNext()) {
            const QRegularExpressionMatch m = it.next();
            if (m.capturedLength() <= 0) {
                continue;
            }
            if (lineHits == 0) {
                firstStartByte = static_cast<int>(QStringView(lineText).left(m.capturedStart()).toUtf8().size());
                firstEndByte =
                    firstStartByte +
                    static_cast<int>(QStringView(lineText).mid(m.capturedStart(), m.capturedLength()).toUtf8().size());
            }
            ++lineHits;
        }

        if (lineHits > 0) {
            FindInFilesMatch match;
            match.lineNumber = lineNum;
            match.startColumnByte = firstStartByte;
            match.endColumnByte = firstEndByte;
            match.lineText = FindInFilesEngine::clipLinePreview(lineText);
            match.hitCount = lineHits;
            outResult.matches.push_back(std::move(match));
            if (static_cast<int>(outResult.matches.size()) >= maxRemaining) {
                outTruncated = true;
                return;
            }
        }
        ++lineNum;
    }
}

void searchSingleFileMultiline(const QString &filePath, const QRegularExpression &regex, qint64 maxFileBytes,
                               int maxRemaining, FindInFilesFileResult &outResult, bool &outTruncated) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    if (file.size() > maxFileBytes || looksBinaryFile(file)) {
        return;
    }

    const QByteArray rawData = file.readAll();
    const QString fullText = QString::fromUtf8(rawData);
    outResult.filePath = filePath;

    QRegularExpressionMatchIterator it = regex.globalMatch(fullText);
    qsizetype cursorOffset = 0;
    int cursorLine = 0;
    qsizetype prevCharPos = 0;
    qsizetype prevBytePos = 0;
    while (it.hasNext()) {
        const QRegularExpressionMatch m = it.next();
        if (m.capturedLength() <= 0) {
            continue;
        }
        const qsizetype charStart = m.capturedStart();
        if (charStart >= prevCharPos) {
            prevBytePos += QStringView(fullText).mid(prevCharPos, charStart - prevCharPos).toUtf8().size();
            prevCharPos = charStart;
        } else {
            prevBytePos = QStringView(fullText).left(charStart).toUtf8().size();
            prevCharPos = charStart;
        }
        const qsizetype byteLen = QStringView(fullText).mid(charStart, m.capturedLength()).toUtf8().size();
        FindInFilesMatch match;
        computeLineAndColumns(rawData, prevBytePos, byteLen, cursorOffset, cursorLine, match.lineNumber,
                              match.startColumnByte, match.endColumnByte, match.lineText);
        match.hitCount = 1;
        outResult.matches.push_back(std::move(match));
        if (static_cast<int>(outResult.matches.size()) >= maxRemaining) {
            outTruncated = true;
            return;
        }
    }
}

bool executeWithRipgrep(const QString &rgExe, const FindInFilesRequest &request,
                        const std::function<void(const FindInFilesFileResult &)> &onFile,
                        const std::atomic_bool *cancelFlag, FindInFilesSummary &summary) {
    QProcess proc;
    proc.start(rgExe, FindInFilesEngine::buildRipgrepArguments(request));
    if (!proc.waitForStarted(3000)) {
        return false;
    }

    QByteArray leftover;
    QString activeFile;
    FindInFilesFileResult batch;
    QSet<QString> matchedFiles;

    const auto flushBatch = [&] {
        if (!batch.matches.isEmpty()) {
            matchedFiles.insert(batch.filePath);
            emitFileResult(onFile, std::move(batch));
            batch = FindInFilesFileResult{};
        }
    };

    const auto consumeLine = [&](const QByteArray &line) {
        if (summary.truncated) {
            return;
        }
        QString path;
        FindInFilesMatch match;
        if (!FindInFilesEngine::parseRipgrepJsonLine(line, path, match)) {
            return;
        }
        if (path != activeFile) {
            flushBatch();
            activeFile = path;
            batch.filePath = path;
        }
        batch.matches.push_back(match);
        summary.totalMatches += std::max(1, match.hitCount);
        if (summary.totalMatches >= request.maxResults) {
            summary.truncated = true;
            proc.kill();
        }
    };

    while (proc.state() == QProcess::Running || proc.bytesAvailable() > 0) {
        if (cancelFlag != nullptr && cancelFlag->load(std::memory_order_relaxed)) {
            proc.kill();
            proc.waitForFinished(500);
            summary.cancelled = true;
            flushBatch();
            summary.filesMatched = static_cast<int>(matchedFiles.size());
            summary.usedRipgrep = true;
            return true;
        }

        proc.waitForReadyRead(40);
        leftover.append(proc.readAllStandardOutput());
        while (true) {
            const qsizetype nl = leftover.indexOf('\n');
            if (nl < 0) {
                break;
            }
            const QByteArray line = leftover.left(nl).trimmed();
            leftover.remove(0, nl + 1);
            if (!line.isEmpty()) {
                consumeLine(line);
            }
        }
    }

    leftover.append(proc.readAllStandardOutput());
    if (!leftover.trimmed().isEmpty()) {
        consumeLine(leftover.trimmed());
    }
    flushBatch();

    if (proc.exitCode() >= 2 && !summary.truncated && !summary.cancelled) {
        return false;
    }

    summary.filesMatched = static_cast<int>(matchedFiles.size());
    summary.filesSearched = std::max(summary.filesSearched, summary.filesMatched);
    summary.usedRipgrep = true;
    return true;
}

}  // namespace

FindInFilesEngine::FindInFilesEngine(QObject *parent) : QObject(parent) {
    qRegisterMetaType<FindInFilesMatch>("FindInFilesMatch");
    qRegisterMetaType<FindInFilesFileResult>("FindInFilesFileResult");
    qRegisterMetaType<FindInFilesSummary>("FindInFilesSummary");
}

FindInFilesEngine::~FindInFilesEngine() {
    cancel();
    cleanupWorker();
}

void FindInFilesEngine::cleanupWorker() {
    if (workerThread) {
        workerThread->quit();
        workerThread->wait();
        workerThread.clear();
    }
}

void FindInFilesEngine::cancel() {
    if (cancelFlag) {
        cancelFlag->store(true, std::memory_order_release);
    }
}

bool FindInFilesEngine::isRunning() const {
    return workerThread && workerThread->isRunning();
}

void FindInFilesEngine::startSearch(const FindInFilesRequest &request) {
    cancel();
    cleanupWorker();

    auto localCancel = std::make_shared<std::atomic_bool>(false);
    cancelFlag = localCancel;

    QThread *thread = QThread::create([this, request, localCancel]() {
        const FindInFilesSummary summary = executeBlocking(
            request,
            [this, localCancel](const FindInFilesFileResult &fr) {
                if (!localCancel->load(std::memory_order_acquire)) {
                    QMetaObject::invokeMethod(this, [this, fr]() { emit fileMatchesReady(fr); }, Qt::QueuedConnection);
                }
            },
            localCancel.get(),
            [this, localCancel](int searched, int matched) {
                if (!localCancel->load(std::memory_order_acquire)) {
                    QMetaObject::invokeMethod(
                        this, [this, searched, matched]() { emit progressUpdated(searched, matched); },
                        Qt::QueuedConnection);
                }
            });
        QMetaObject::invokeMethod(this, [this, summary]() { emit searchFinished(summary); }, Qt::QueuedConnection);
    });

    workerThread = thread;
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    thread->start();
}

FindInFilesSummary FindInFilesEngine::executeBlocking(const FindInFilesRequest &request,
                                                      const std::function<void(const FindInFilesFileResult &)> &onFile,
                                                      std::atomic_bool *externalCancelFlag,
                                                      const std::function<void(int, int)> &onProgress) {
    FindInFilesSummary summary;

    if (externalCancelFlag != nullptr && externalCancelFlag->load(std::memory_order_relaxed)) {
        summary.cancelled = true;
        return summary;
    }

    if (request.pattern.isEmpty()) {
        summary.errorMessage = QStringLiteral("Search text cannot be empty.");
        return summary;
    }

    const QFileInfo rootInfo(request.directory);
    if (!rootInfo.exists() || !rootInfo.isDir()) {
        summary.errorMessage = QStringLiteral("Directory does not exist: %1").arg(request.directory);
        return summary;
    }

    QRegularExpression compiledRegex;
    if (!prepareSearchRegex(request, compiledRegex, summary.errorMessage)) {
        return summary;
    }

    QString rgExe;
    if (canUseRipgrepBackend(request, rgExe)) {
        if (executeWithRipgrep(rgExe, request, onFile, externalCancelFlag, summary)) {
            return summary;
        }
    }

    const QList<QRegularExpression> includeGlobs = compileGlobRegexes(parseGlobFilterList(request.includeFilters));
    const QList<QRegularExpression> excludeGlobs = compileGlobRegexes(parseGlobFilterList(request.excludeFilters));

    QSet<QString> visitedCanonDirs;
    std::set<DevInode> visitedDirInodes;
    QSet<QString> visitedFiles;

    QStringList dirQueue;
    const QString rootCanon = rootInfo.canonicalFilePath();
    const QString initialDir = rootCanon.isEmpty() ? rootInfo.absoluteFilePath() : rootCanon;
    if (registerDirIfUnvisited(initialDir, visitedCanonDirs, visitedDirInodes)) {
        dirQueue.push_back(initialDir);
    }

    QDir::Filters entryFilters = QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot | QDir::Readable;
    if (!request.skipHidden) {
        entryFilters |= QDir::Hidden;
    }
    if (!request.followSymlinks) {
        entryFilters |= QDir::NoSymLinks;
    }

    while (!dirQueue.isEmpty()) {
        if (externalCancelFlag != nullptr && externalCancelFlag->load(std::memory_order_relaxed)) {
            summary.cancelled = true;
            break;
        }
        if (summary.truncated) {
            break;
        }

        const QString currentDirPath = dirQueue.takeFirst();
        const QDir dir(currentDirPath);
        const QFileInfoList entries = dir.entryInfoList(entryFilters, QDir::Name);

        for (const QFileInfo &entry : entries) {
            if (externalCancelFlag != nullptr && externalCancelFlag->load(std::memory_order_relaxed)) {
                summary.cancelled = true;
                break;
            }
            if (summary.truncated) {
                break;
            }

            if (!request.followSymlinks && entry.isSymbolicLink()) {
                continue;
            }

            const QString fileName = entry.fileName();
            if (!excludeGlobs.isEmpty() && matchesAnyGlob(fileName, excludeGlobs)) {
                continue;
            }

            if (entry.isDir()) {
                if (!request.includeSubfolders) {
                    continue;
                }
                const QString canonDir = entry.canonicalFilePath();
                if (registerDirIfUnvisited(canonDir, visitedCanonDirs, visitedDirInodes)) {
                    dirQueue.push_back(canonDir);
                }
                continue;
            }

            if (!entry.isFile()) {
                continue;
            }

            if (!includeGlobs.isEmpty() && !matchesAnyGlob(fileName, includeGlobs)) {
                continue;
            }

            const QString canonFile = entry.canonicalFilePath();
            const QString effectivePath = canonFile.isEmpty() ? entry.absoluteFilePath() : canonFile;
            if (visitedFiles.contains(effectivePath)) {
                continue;
            }
            visitedFiles.insert(effectivePath);

            ++summary.filesSearched;
            const int remainingBudget = std::max(1, request.maxResults - summary.totalMatches);
            FindInFilesFileResult fr;
            bool truncated = false;

            if (request.regexMatchesNewline) {
                searchSingleFileMultiline(effectivePath, compiledRegex, request.maxFileSizeBytes, remainingBudget, fr,
                                          truncated);
            } else {
                searchSingleFileLines(effectivePath, compiledRegex, request.maxFileSizeBytes, remainingBudget,
                                      externalCancelFlag, fr, truncated);
            }

            if (!fr.matches.isEmpty()) {
                ++summary.filesMatched;
                for (const auto &m : fr.matches) {
                    summary.totalMatches += std::max(1, m.hitCount);
                }
                emitFileResult(onFile, std::move(fr));
            }
            if (truncated || summary.totalMatches >= request.maxResults) {
                summary.truncated = true;
                break;
            }

            if (onProgress && (summary.filesSearched % 25 == 0)) {
                onProgress(summary.filesSearched, summary.totalMatches);
            }
        }
    }

    return summary;
}

QString FindInFilesEngine::findRipgrepExecutable() {
    QString found = QStandardPaths::findExecutable(QStringLiteral("rg"));
    if (!found.isEmpty()) {
        return found;
    }
    for (const QString &candidate :
         {QStringLiteral("/opt/homebrew/bin/rg"), QStringLiteral("/usr/local/bin/rg"), QStringLiteral("/usr/bin/rg")}) {
        const QFileInfo info(candidate);
        if (info.exists() && info.isExecutable()) {
            return candidate;
        }
    }
    return {};
}

QStringList FindInFilesEngine::buildRipgrepArguments(const FindInFilesRequest &request) {
    QStringList args;
    args << QStringLiteral("--json") << QStringLiteral("--line-number") << QStringLiteral("--with-filename")
         << QStringLiteral("--no-heading") << QStringLiteral("--max-filesize") << QStringLiteral("16M");

    if (!request.matchCase) {
        args << QStringLiteral("-i");
    }
    if (request.wholeWord) {
        args << QStringLiteral("-w");
    }
    if (!request.regexMode) {
        args << QStringLiteral("-F");
    }
    if (!request.includeSubfolders) {
        args << QStringLiteral("--max-depth") << QStringLiteral("1");
    }
    if (!request.skipHidden) {
        args << QStringLiteral("--hidden");
    }
    if (request.followSymlinks) {
        args << QStringLiteral("-L");
    }

    for (const QString &inc : parseGlobFilterList(request.includeFilters)) {
        args << QStringLiteral("--glob") << inc;
    }
    for (const QString &exc : parseGlobFilterList(request.excludeFilters)) {
        args << QStringLiteral("--glob") << (QStringLiteral("!") + exc);
    }

    args << QStringLiteral("-e") << request.pattern << QStringLiteral("--") << request.directory;
    return args;
}

bool FindInFilesEngine::parseRipgrepJsonLine(const QByteArray &jsonLine, QString &outFilePath,
                                             FindInFilesMatch &outMatch) {
    QJsonParseError err;
    const QJsonDocument doc = QJsonDocument::fromJson(jsonLine, &err);
    if (err.error != QJsonParseError::NoError || !doc.isObject()) {
        return false;
    }
    const QJsonObject root = doc.object();
    if (root.value(QStringLiteral("type")).toString() != QLatin1String("match")) {
        return false;
    }
    const QJsonObject data = root.value(QStringLiteral("data")).toObject();
    outFilePath = data.value(QStringLiteral("path")).toObject().value(QStringLiteral("text")).toString();
    if (outFilePath.isEmpty()) {
        return false;
    }

    const int oneBasedLine = data.value(QStringLiteral("line_number")).toInt(1);
    outMatch.lineNumber = std::max(0, oneBasedLine - 1);

    QString lineText = data.value(QStringLiteral("lines")).toObject().value(QStringLiteral("text")).toString();
    if (lineText.endsWith(QLatin1Char('\n'))) {
        lineText.chop(1);
    }
    if (lineText.endsWith(QLatin1Char('\r'))) {
        lineText.chop(1);
    }
    outMatch.lineText = clipLinePreview(lineText);

    const QJsonArray submatches = data.value(QStringLiteral("submatches")).toArray();
    outMatch.hitCount = std::max(1, static_cast<int>(submatches.size()));
    if (!submatches.isEmpty()) {
        const QJsonObject firstSub = submatches.first().toObject();
        outMatch.startColumnByte = std::max(0, firstSub.value(QStringLiteral("start")).toInt(0));
        outMatch.endColumnByte = std::max(outMatch.startColumnByte, firstSub.value(QStringLiteral("end")).toInt(0));
    } else {
        outMatch.startColumnByte = 0;
        outMatch.endColumnByte = 0;
    }
    return true;
}

QStringList FindInFilesEngine::parseGlobFilterList(const QString &filterString) {
    QStringList out;
    static const QRegularExpression splitter(QStringLiteral("[;,\\s]+"));
    for (const QString &tok : filterString.split(splitter, Qt::SkipEmptyParts)) {
        const QString trimmed = tok.trimmed();
        if (!trimmed.isEmpty()) {
            out.append(trimmed);
        }
    }
    return out;
}

QString FindInFilesEngine::clipLinePreview(const QString &line) {
    if (line.size() <= kMaxLinePreviewChars) {
        return line;
    }
    return line.left(kMaxLinePreviewChars - 3) + QStringLiteral("...");
}
