#pragma once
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

#ifndef FINDINFILESENGINE_H
#define FINDINFILESENGINE_H

#include <QMetaType>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QThread>
#include <QVector>

#include <atomic>
#include <functional>
#include <memory>

struct FindInFilesRequest {
    QString directory;
    QString pattern;
    QString includeFilters;
    QString excludeFilters = QStringLiteral(".git; build; dist; node_modules; .cpm-cache");
    bool matchCase = false;
    bool wholeWord = false;
    bool extendedMode = false;
    bool regexMode = false;
    bool regexMatchesNewline = false;
    bool includeSubfolders = true;
    bool skipHidden = true;
    bool followSymlinks = false;
    bool preferRipgrep = true;
    qint64 maxFileSizeBytes = 16LL * 1024LL * 1024LL;
    int maxResults = 50000;
};

struct FindInFilesMatch {
    int lineNumber = 0;  // 0-based Scintilla line index
    int startColumnByte = 0;
    int endColumnByte = 0;
    QString lineText;
    int hitCount = 1;
};

struct FindInFilesFileResult {
    QString filePath;
    QVector<FindInFilesMatch> matches;
};

struct FindInFilesSummary {
    int filesSearched = 0;
    int filesMatched = 0;
    int totalMatches = 0;
    bool cancelled = false;
    bool truncated = false;
    bool usedRipgrep = false;
    QString errorMessage;
};

Q_DECLARE_METATYPE(FindInFilesMatch)
Q_DECLARE_METATYPE(FindInFilesFileResult)
Q_DECLARE_METATYPE(FindInFilesSummary)

class FindInFilesEngine : public QObject {
    Q_OBJECT

public:
    static constexpr int kMaxLinePreviewChars = 512;

    explicit FindInFilesEngine(QObject *parent = nullptr);
    ~FindInFilesEngine() override;

    void startSearch(const FindInFilesRequest &request);
    void cancel();
    [[nodiscard]] bool isRunning() const;

    static FindInFilesSummary executeBlocking(const FindInFilesRequest &request,
                                              const std::function<void(const FindInFilesFileResult &)> &onFile = {},
                                              std::atomic_bool *externalCancelFlag = nullptr,
                                              const std::function<void(int, int)> &onProgress = {});

    static QString findRipgrepExecutable();
    static QStringList buildRipgrepArguments(const FindInFilesRequest &request);
    static bool parseRipgrepJsonLine(const QByteArray &jsonLine, QString &outFilePath, FindInFilesMatch &outMatch);
    static QStringList parseGlobFilterList(const QString &filterString);
    static QString clipLinePreview(const QString &line);

signals:
    void fileMatchesReady(const FindInFilesFileResult &fileResult);
    void progressUpdated(int filesSearched, int totalMatches);
    void searchFinished(const FindInFilesSummary &summary);

private:
    void cleanupWorker();

    std::shared_ptr<std::atomic_bool> cancelFlag;
    QPointer<QThread> workerThread;
};

#endif  // FINDINFILESENGINE_H
