#pragma once
/*
 * SparkNotePad Tail Monitoring & SearchResultsDock Regression Tests (ADD-155-09)
 * Verifies:
 *   - SearchResultsDock safe construction under plain QApplication (no SparkNotePadApplication cast crash)
 *   - SearchResultsDock dark-palette row contrast (no light-on-light pastel hardcoding)
 *   - TailMonitoringManager refcounted file + parent-dir watches & QSaveFile atomic replacement tracking
 */

#include <QFile>
#include <QObject>
#include <QPalette>
#include <QSaveFile>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTreeWidget>
#include <memory>

#include "ScintillaNext.h"
#include "docks/SearchResultsDock.h"
#include "features/TailMonitoringManager.h"

class TestTailAndSearchDock : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testSearchResultsDockSafeWithoutCustomAppAndDarkPaletteContrast() {
        SearchResultsDock dock;
        QPalette darkPal = dock.palette();
        darkPal.setColor(QPalette::Base, QColor(QStringLiteral("#1e222a")));
        darkPal.setColor(QPalette::Text, QColor(QStringLiteral("#e6edf3")));
        dock.setPalette(darkPal);

        auto *tree = dock.findChild<QTreeWidget *>();
        QVERIFY(tree != nullptr);
        tree->setPalette(darkPal);

        dock.newSearch(QStringLiteral("needle"));
        ScintillaNext ed(QStringLiteral("sample.cpp"));
        dock.newFileEntry(&ed);
        dock.newResultsEntry(QStringLiteral("int needle = 1;"), 0, 4, 10, 1);
        dock.completeSearch();

        QCOMPARE(tree->topLevelItemCount(), 1);
        const QTreeWidgetItem *searchItem = tree->topLevelItem(0);
        QVERIFY(searchItem != nullptr);
        QVERIFY2(searchItem->background(0).color().lightness() < 128,
                 "Search header background must adapt to dark palette");
        QVERIFY2(searchItem->foreground(0).color().lightness() > 128,
                 "Search header foreground must remain legible on dark palette");

        const QTreeWidgetItem *fileItem = searchItem->child(0);
        QVERIFY(fileItem != nullptr);
        QVERIFY2(fileItem->background(0).color().lightness() < 128,
                 "File header background must adapt to dark palette");

        const QTreeWidgetItem *resultItem = fileItem->child(0);
        QVERIFY(resultItem != nullptr);
        QVERIFY2(resultItem->background(0).color().lightness() < 128,
                 "Line number badge background must adapt to dark palette");
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testTailMonitoringRefcountsParentDirAndHandlesAtomicSave() {
        const QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        const QString fileA = tempDir.filePath(QStringLiteral("alpha.log"));
        const QString fileB = tempDir.filePath(QStringLiteral("beta.log"));
        {
            QFile fa(fileA);
            QVERIFY(fa.open(QIODevice::WriteOnly));
            fa.write("alpha initial\n");
            QFile fb(fileB);
            QVERIFY(fb.open(QIODevice::WriteOnly));
            fb.write("beta initial\n");
        }

        const std::unique_ptr<ScintillaNext> edA(ScintillaNext::fromFile(fileA));
        std::unique_ptr<ScintillaNext> edB(ScintillaNext::fromFile(fileB));
        QVERIFY(edA != nullptr);
        QVERIFY(edB != nullptr);

        TailMonitoringManager *mgr = TailMonitoringManager::instance();
        mgr->stopAll();
        QCOMPARE(mgr->monitoredFileWatchCount(), 0);
        QCOMPARE(mgr->monitoredDirectoryWatchCount(), 0);

        QVERIFY(mgr->startMonitoring(edA.get()));
        QCOMPARE(mgr->monitoredFileWatchCount(), 1);
        QCOMPARE(mgr->monitoredDirectoryWatchCount(), 1);

        QVERIFY(mgr->startMonitoring(edB.get()));
        QCOMPARE(mgr->monitoredFileWatchCount(), 2);
        QCOMPARE(mgr->monitoredDirectoryWatchCount(), 1);  // Shared parent directory refcounted once

        // Stop A: file A released, shared parent dir STILL watched for B!
        mgr->stopMonitoring(edA.get());
        QCOMPARE(mgr->monitoredFileWatchCount(), 1);
        QCOMPARE(mgr->monitoredDirectoryWatchCount(), 1);

        // Atomic QSaveFile replacement (inode swap) on B must trigger reload + re-arm cleanly
        QSignalSpy rotatedSpy(mgr, &TailMonitoringManager::fileRotatedOrTruncated);
        {
            QSaveFile saveB(fileB);
            QVERIFY(saveB.open(QIODevice::WriteOnly));
            saveB.write("rotated\n");  // shorter -> triggers rotate/reload path cleanly
            QVERIFY(saveB.commit());
        }
        QVERIFY(QTest::qWaitFor(
            [&rotatedSpy, mgr, edBPtr = edB.get()]() {
                mgr->forceCheck(edBPtr);
                return rotatedSpy.count() >= 1 || edBPtr->getText() == "rotated\n";
            },
            1200));
        QCOMPARE(edB->getText(), QByteArray("rotated\n"));

        mgr->stopAll();
        QCOMPARE(mgr->monitoredFileWatchCount(), 0);
        QCOMPARE(mgr->monitoredDirectoryWatchCount(), 0);
    }
};
