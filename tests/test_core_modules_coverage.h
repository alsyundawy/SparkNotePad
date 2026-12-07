#pragma once
/*
 * SparkNotePad Core Modules Coverage Suite (SNP-160-06)
 * Covers RecentFilesListManager, RangeAllocator, ByteArrayUtils, HashIntegrityManager,
 * NetworkSecurityPolicy, UrlUtils + URLFinder, Sorter + ScintillaSorter, and ScintillaCommenter.
 */

#include <QCryptographicHash>
#include <QFile>
#include <QNetworkRequest>
#include <QObject>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTest>
#include <QUrl>
#include <memory>

#include "ByteArrayUtils.h"
#include "RangeAllocator.h"
#include "RecentFilesListManager.h"
#include "ScintillaCommenter.h"
#include "ScintillaNext.h"
#include "ScintillaSorter.h"
#include "Sorter.h"
#include "decorators/URLFinder.h"
#include "features/UrlUtils.h"
#include "utils/HashIntegrityManager.h"
#include "utils/NetworkSecurityPolicy.h"

class TestCoreModulesCoverage : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testRecentFilesListManagerMruDeduplicationAndCap() {
        RecentFilesListManager mgr;
        QCOMPARE(mgr.count(), static_cast<qsizetype>(0));

        for (int i = 1; i <= 12; ++i) {
            mgr.addFile(QStringLiteral("/tmp/doc_%1.txt").arg(i));
        }
        // Enforces max 10 items and newest-first MRU ordering
        QCOMPARE(mgr.count(), static_cast<qsizetype>(10));
        QCOMPARE(mgr.mostRecentFile(), QStringLiteral("/tmp/doc_12.txt"));
        QVERIFY(!mgr.fileList().contains(QStringLiteral("/tmp/doc_1.txt")));
        QVERIFY(!mgr.fileList().contains(QStringLiteral("/tmp/doc_2.txt")));

        // Re-adding existing entry promotes to front without duplicate
        mgr.addFile(QStringLiteral("/tmp/doc_5.txt"));
        QCOMPARE(mgr.count(), static_cast<qsizetype>(10));
        QCOMPARE(mgr.mostRecentFile(), QStringLiteral("/tmp/doc_5.txt"));

        mgr.removeFile(QStringLiteral("/tmp/doc_5.txt"));
        QCOMPARE(mgr.count(), static_cast<qsizetype>(9));

        mgr.setFileList({QStringLiteral("/a.txt"), QStringLiteral("/b.txt")});
        QCOMPARE(mgr.count(), static_cast<qsizetype>(2));
        QCOMPARE(mgr.mostRecentFile(), QStringLiteral("/a.txt"));

        mgr.clear();
        QCOMPARE(mgr.count(), static_cast<qsizetype>(0));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testRangeAllocatorIdempotencyAndDisabledRanges() {
        RangeAllocator alloc(16);
        alloc.disableRange(0, 7);

        const int s1 = alloc.requestResource(QStringLiteral("url_finder"));
        const int s2 = alloc.requestResource(QStringLiteral("spell_checker"));
        const int s1Again = alloc.requestResource(QStringLiteral("url_finder"));

        QCOMPARE(s1, 8);
        QCOMPARE(s2, 9);
        QCOMPARE(s1Again, s1);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testByteArrayUtilsZeroCopySplitAndDedup() {
        const QByteArray payload = "alpha\nbeta\nalpha\ngamma\nbeta";
        QList<QByteArrayView> parts = ByteArrayUtils::split(payload, "\n");
        QCOMPARE(parts.size(), static_cast<qsizetype>(5));

        ByteArrayUtils::removeDuplicates(parts);
        QCOMPARE(parts.size(), static_cast<qsizetype>(3));
        QCOMPARE(parts.at(0), QByteArrayView("alpha"));
        QCOMPARE(parts.at(1), QByteArrayView("beta"));
        QCOMPARE(parts.at(2), QByteArrayView("gamma"));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testHashIntegrityManagerStreamingAndVerification() {
        const QString textHash =
            HashIntegrityManager::computeTextHash(QStringLiteral("SparkNotePad"), QCryptographicHash::Sha256);
        QCOMPARE(textHash.size(), static_cast<qsizetype>(64));
        QVERIFY(HashIntegrityManager::verifyHashMatch(textHash.toUpper() + QStringLiteral(" \n"), textHash));
        QVERIFY(!HashIntegrityManager::verifyHashMatch(textHash, QString(64, QLatin1Char('0'))));

        const QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());
        const QString filePath = tempDir.filePath(QStringLiteral("hash_blob.bin"));
        {
            QFile f(filePath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(QByteArray(131072, 'Z'));
        }

        bool ok = false;
        qint64 lastTotal = 0;
        const QString fileHash = HashIntegrityManager::computeFileHash(
            filePath, QCryptographicHash::Sha256, &ok, [&lastTotal](qint64, qint64 total) { lastTotal = total; });
        QVERIFY(ok);
        QCOMPARE(lastTotal, static_cast<qint64>(131072));
        QCOMPARE(fileHash,
                 HashIntegrityManager::computeTextHash(QString(131072, QLatin1Char('Z')), QCryptographicHash::Sha256));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testNetworkSecurityPolicyUriSchemesAndOfflineToggle() {
        const bool origOffline = NetworkSecurityPolicy::isOfflineModeEnabled();
        NetworkSecurityPolicy::setOfflineModeEnabled(true);
        QVERIFY(NetworkSecurityPolicy::isOfflineModeEnabled());
        NetworkSecurityPolicy::setOfflineModeEnabled(origOffline);

        QString reason;
        QVERIFY(NetworkSecurityPolicy::isSafeUriScheme(QUrl(QStringLiteral("https://example.com")), &reason));
        QVERIFY(NetworkSecurityPolicy::isSafeUriScheme(QUrl(QStringLiteral("mailto:user@example.com")), &reason));
        QVERIFY(!NetworkSecurityPolicy::isSafeUriScheme(QUrl(QStringLiteral("powershell://calc")), &reason));
        QVERIFY(!reason.isEmpty());
        QVERIFY(!NetworkSecurityPolicy::isSafeUriScheme(QUrl(QStringLiteral("ms-office:evil")), &reason));
        QVERIFY(!NetworkSecurityPolicy::isSafeUriScheme(QUrl(QStringLiteral("javascript:alert(1)")), &reason));

        QNetworkRequest req(QUrl(QStringLiteral("https://example.com")));
        NetworkSecurityPolicy::applySecureTlsConfiguration(req);
        QCOMPARE(req.attribute(QNetworkRequest::Http2AllowedAttribute).toBool(), false);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testUrlUtilsAndSorterAndCommenterOnEditor() {
        auto editor = std::make_unique<ScintillaNext>(QStringLiteral("core_cov.py"));
        editor->setEOLMode(SC_EOL_LF);
        editor->setText("zeta\nAlpha\nmiddle_word\nbeta");

        QVERIFY(!UrlUtils::exceedsUrlThreshold(editor.get(), 1));
        QVERIFY(UrlUtils::exceedsUrlThreshold(editor.get(), 0));
        QVERIFY(UrlUtils::exceedsUrlThreshold(nullptr, 5));

        const QRegularExpression urlRe(QString::fromLatin1(UrlUtils::urlRegexPattern()));
        QVERIFY(urlRe.match(QStringLiteral("https://github.com/alsyundawy/SparkNotePad")).hasMatch());
        QVERIFY(urlRe.match(QStringLiteral("mailto:dev@example.org")).hasMatch());

        ScintillaSorter sorter(editor.get());
        sorter.sort(CaseSensitiveSorter(Sorter::Direction::Ascending));
        QCOMPARE(editor->getText(), QByteArray("Alpha\nbeta\nmiddle_word\nzeta"));

        sorter.sort(ReverseSorter(Sorter::Direction::Ascending));
        QCOMPARE(editor->getText(), QByteArray("zeta\nmiddle_word\nbeta\nAlpha"));

        sorter.sort(LineLengthSorter(Sorter::Direction::Ascending));
        QCOMPARE(editor->getText(), QByteArray("zeta\nbeta\nAlpha\nmiddle_word"));

        // Test ScintillaCommenter comment & uncomment on multi-line selection
        editor->languageSingleLineComment = "# ";
        editor->setText("line_one\nline_two\n");
        editor->setSelection(0, editor->length() - 1);
        {
            ScintillaCommenter commenter(editor.get());
            commenter.commentSelection();
        }
        QCOMPARE(editor->getText(), QByteArray("# line_one\n# line_two\n"));

        editor->setSelection(0, editor->length() - 1);
        {
            ScintillaCommenter commenter(editor.get());
            commenter.toggleSelection();
        }
        QCOMPARE(editor->getText(), QByteArray("line_one\nline_two\n"));

        // Verify URLFinder decorator binds cleanly on editor without collision
        auto *uf = new URLFinder(editor.get());
        uf->setEnabled(true);
        QVERIFY(!uf->isURL(0));
    }
};
