#pragma once
/*
 * SparkNotePad Find in Files Engine & Dock Integration Tests (SNP-160-01)
 */

#include <QDir>
#include <QFile>
#include <QObject>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTreeWidget>
#include <atomic>

#include "docks/SearchResultsDock.h"
#include "features/FindInFilesEngine.h"

class TestFindInFiles : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testLiteralGlobBinarySkipAndPreviewCap() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        QVERIFY(QDir(dir.path()).mkpath(QStringLiteral("src")));
        QVERIFY(QDir(dir.path()).mkpath(QStringLiteral("build")));

        {
            QFile f(dir.filePath(QStringLiteral("src/app.cpp")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("int alpha = 1;\nint needle_hit = 42;\n");
        }
        {
            QFile f(dir.filePath(QStringLiteral("src/util.h")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            const QByteArray longPrefix(1500, 'x');
            f.write(longPrefix + " needle inside long line\n");
        }
        {
            QFile f(dir.filePath(QStringLiteral("build/generated.cpp")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("needle in excluded build dir\n");
        }
        {
            QFile f(dir.filePath(QStringLiteral("src/notes.txt")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("needle in unmatched ext\n");
        }
        {
            QFile f(dir.filePath(QStringLiteral("src/binary.cpp")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(QByteArray("bin\0\0\0needle\0blob", 17));
        }

        FindInFilesRequest req;
        req.directory = dir.path();
        req.pattern = QStringLiteral("needle");
        req.includeFilters = QStringLiteral("*.cpp; *.h");
        req.excludeFilters = QStringLiteral("build");
        req.preferRipgrep = false;  // Exercise built-in C++ streaming walker directly

        QVector<FindInFilesFileResult> collected;
        const FindInFilesSummary summary = FindInFilesEngine::executeBlocking(
            req, [&collected](const FindInFilesFileResult &fr) { collected.push_back(fr); });

        QVERIFY2(summary.errorMessage.isEmpty(), qUtf8Printable(summary.errorMessage));
        QCOMPARE(summary.filesMatched, 2);
        QCOMPARE(summary.totalMatches, 2);
        QCOMPARE(collected.size(), 2);

        for (const auto &fr : collected) {
            QVERIFY(!fr.filePath.endsWith(QStringLiteral("generated.cpp")));
            QVERIFY(!fr.filePath.endsWith(QStringLiteral("binary.cpp")));
            QVERIFY(!fr.filePath.endsWith(QStringLiteral("notes.txt")));
            for (const auto &m : fr.matches) {
                QVERIFY(m.lineText.size() <= FindInFilesEngine::kMaxLinePreviewChars);
            }
        }
    }

#ifdef Q_OS_UNIX
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testSymlinkCycleTerminatesCleanly() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QVERIFY(QDir(dir.path()).mkpath(QStringLiteral("sub")));

        {
            QFile f(dir.filePath(QStringLiteral("sub/target.txt")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("cycle_marker_value\n");
        }

        // Create cyclic symlink sub/loop -> dir
        QVERIFY(QFile::link(dir.path(), dir.filePath(QStringLiteral("sub/loop"))));

        FindInFilesRequest req;
        req.directory = dir.path();
        req.pattern = QStringLiteral("cycle_marker_value");
        req.preferRipgrep = false;
        req.followSymlinks = true;

        const FindInFilesSummary followSummary = FindInFilesEngine::executeBlocking(req);
        QVERIFY(followSummary.errorMessage.isEmpty());
        QCOMPARE(followSummary.filesMatched, 1);
        QCOMPARE(followSummary.totalMatches, 1);

        req.followSymlinks = false;
        const FindInFilesSummary noFollowSummary = FindInFilesEngine::executeBlocking(req);
        QVERIFY(noFollowSummary.errorMessage.isEmpty());
        QCOMPARE(noFollowSummary.filesMatched, 1);
    }
#endif

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testReDoSRejectedCleanly() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        FindInFilesRequest req;
        req.directory = dir.path();
        req.pattern = QStringLiteral("(a+)+$");
        req.regexMode = true;

        const FindInFilesSummary summary = FindInFilesEngine::executeBlocking(req);
        QVERIFY(!summary.errorMessage.isEmpty());
        QVERIFY(!summary.errorMessage.contains(QStringLiteral("Not implemented")));
        QCOMPARE(summary.totalMatches, 0);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testRipgrepArgSanitizationAndJsonParsing() {
        FindInFilesRequest req;
        req.directory = QStringLiteral("-weirdDir");
        req.pattern = QStringLiteral("--exec=evil");
        req.regexMode = false;
        req.includeFilters = QStringLiteral("*.cpp,*.h");
        req.excludeFilters = QStringLiteral("build");

        const QStringList args = FindInFilesEngine::buildRipgrepArguments(req);
        QVERIFY(args.contains(QStringLiteral("--json")));
        QVERIFY(args.contains(QStringLiteral("-F")));
        const qsizetype eIdx = args.indexOf(QStringLiteral("-e"));
        QVERIFY(eIdx >= 0 && eIdx + 1 < args.size());
        QCOMPARE(args.at(eIdx + 1), req.pattern);

        const qsizetype dashDashIdx = args.indexOf(QStringLiteral("--"));
        QVERIFY(dashDashIdx > eIdx + 1 && dashDashIdx + 1 < args.size());
        QCOMPARE(args.at(dashDashIdx + 1), req.directory);

        const QByteArray sampleMatch =
            R"({"type":"match","data":{"path":{"text":"/tmp/demo/file.cpp"},"lines":{"text":"  int x = 1;\n"},"line_number":12,"absolute_offset":100,"submatches":[{"match":{"text":"int"},"start":2,"end":5}]}})";
        QString parsedPath;
        FindInFilesMatch parsedMatch;
        QVERIFY(FindInFilesEngine::parseRipgrepJsonLine(sampleMatch, parsedPath, parsedMatch));
        QCOMPARE(parsedPath, QStringLiteral("/tmp/demo/file.cpp"));
        QCOMPARE(parsedMatch.lineNumber, 11);  // Converted from 1-based to 0-based
        QCOMPARE(parsedMatch.startColumnByte, 2);
        QCOMPARE(parsedMatch.endColumnByte, 5);
        QCOMPARE(parsedMatch.lineText, QStringLiteral("  int x = 1;"));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testAsyncWorkerAndCancellation() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        for (int i = 0; i < 40; ++i) {
            QFile f(dir.filePath(QStringLiteral("file_%1.txt").arg(i)));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("needle line\n");
        }

        FindInFilesEngine engine;
        QSignalSpy finishedSpy(&engine, &FindInFilesEngine::searchFinished);
        FindInFilesRequest req;
        req.directory = dir.path();
        req.pattern = QStringLiteral("needle");
        req.preferRipgrep = false;

        engine.startSearch(req);
        QVERIFY(finishedSpy.wait(5000));
        QCOMPARE(finishedSpy.count(), 1);
        const auto summary = finishedSpy.at(0).at(0).value<FindInFilesSummary>();
        QVERIFY(summary.errorMessage.isEmpty());
        QCOMPARE(summary.filesMatched, 40);
        QCOMPARE(summary.totalMatches, 40);

        // Also test immediate cancellation via blocking flag
        std::atomic_bool preCancelled{true};
        const FindInFilesSummary cancelSummary = FindInFilesEngine::executeBlocking(req, {}, &preCancelled);
        QVERIFY(cancelSummary.cancelled);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testSearchResultsDockDiskEntryActivation() {
        SearchResultsDock dock;
        QSignalSpy diskSpy(&dock, &SearchResultsDock::diskSearchResultActivated);
        QVERIFY(diskSpy.isValid());

        dock.newSearch(QStringLiteral("needle"));
        dock.newDiskFileEntry(QStringLiteral("/tmp/sample_disk_file.cpp"));
        dock.newResultsEntry(QStringLiteral("int needle = 1;"), 4, 4, 10, 1);
        dock.completeSearch();

        auto *tree = dock.findChild<QTreeWidget *>();
        QVERIFY(tree != nullptr);
        QVERIFY(tree->topLevelItemCount() == 1);
        QTreeWidgetItem *searchRoot = tree->topLevelItem(0);
        QVERIFY(searchRoot->childCount() == 1);
        QTreeWidgetItem *fileItem = searchRoot->child(0);
        QVERIFY(fileItem->childCount() == 1);
        QTreeWidgetItem *hitItem = fileItem->child(0);

        emit tree->itemActivated(hitItem, 0);
        QCOMPARE(diskSpy.count(), 1);
        QCOMPARE(diskSpy.at(0).at(0).toString(), QStringLiteral("/tmp/sample_disk_file.cpp"));
        QCOMPARE(diskSpy.at(0).at(1).toInt(), 4);
        QCOMPARE(diskSpy.at(0).at(2).toInt(), 4);
        QCOMPARE(diskSpy.at(0).at(3).toInt(), 10);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testOversizedLineSkippedAndDeleteAllMidSearchSafe() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());

        const QString filePath = dir.filePath(QStringLiteral("oversized.txt"));
        {
            QFile f(filePath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(QByteArray((1024 * 1024) + 128, 'a'));
            f.write("needle_on_giant_line\n");
            f.write("second_line needle_ok\n");
        }

        FindInFilesRequest req;
        req.directory = dir.path();
        req.pattern = QStringLiteral("needle");
        req.preferRipgrep = false;

        QVector<FindInFilesFileResult> collected;
        const FindInFilesSummary summary = FindInFilesEngine::executeBlocking(
            req, [&collected](const FindInFilesFileResult &fr) { collected.push_back(fr); });
        QCOMPARE(summary.filesMatched, 1);
        QCOMPARE(summary.totalMatches, 1);
        QCOMPARE(collected.size(), 1);
        QCOMPARE(collected.first().matches.size(), 1);
        QCOMPARE(collected.first().matches.first().lineNumber, 1);
        QVERIFY(collected.first().matches.first().lineText.contains(QStringLiteral("needle_ok")));

        // Verify deleteAll() and deleteEntry() clear currentSearch/currentFile safely mid-search
        SearchResultsDock dock;
        dock.newSearch(QStringLiteral("needle"));
        dock.newDiskFileEntry(filePath);
        dock.newResultsEntry(QStringLiteral("needle_ok"), 1, 12, 21, 1);
        dock.deleteAll();
        dock.newDiskFileEntry(filePath);
        dock.newResultsEntry(QStringLiteral("ignored_without_root"), 1, 0, 5, 1);
        dock.completeSearch();

        dock.newSearch(QStringLiteral("needle2"));
        auto *tree = dock.findChild<QTreeWidget *>();
        QVERIFY(tree != nullptr);
        QCOMPARE(tree->topLevelItemCount(), 1);
        dock.deleteEntry(tree->topLevelItem(0));
        dock.newDiskFileEntry(filePath);
        dock.completeSearch();
        QCOMPARE(tree->topLevelItemCount(), 0);
    }
};
