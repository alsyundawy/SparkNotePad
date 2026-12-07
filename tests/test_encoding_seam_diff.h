#pragma once
/*
 * SparkNotePad Data Integrity, 4 MiB Encoding Seam & Diff/ReDoS Tests (ADD-155-05, ADD-155-07)
 */

#include <QByteArray>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QObject>
#include <QTemporaryDir>
#include <QTest>
#include <memory>
#ifdef Q_OS_UNIX
#include <unistd.h>
#endif

#include "ScintillaNext.h"
#include "utils/EncodingDetector.h"
#include "utils/MyersDiffEngine.h"
#include "utils/RegexSafetyEngine.h"

class TestEncodingSeamDiff : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testUtf8AndUtf16FourMiBSeamNoReplacementChar() {
        const QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());

        // 1. UTF-8 4-byte emoji spanning byte 4,194,304 (chunk seam = 4 MiB)
        constexpr qsizetype kChunk = 4LL * 1024LL * 1024LL;
        QByteArray utf8Payload(kChunk - 2, 'A');
        const QByteArray emojiUtf8 = "\xF0\x9F\x9A\x80";  // 🚀
        utf8Payload.append(emojiUtf8);
        utf8Payload.append("TAIL_OK\n");

        const QString utf8Path = tempDir.filePath(QStringLiteral("seam_utf8.txt"));
        {
            QFile f(utf8Path);
            QVERIFY(f.open(QIODevice::WriteOnly));
            QCOMPARE(f.write(utf8Payload), utf8Payload.size());
        }

        std::unique_ptr<ScintillaNext> utf8Editor(ScintillaNext::fromFile(utf8Path));
        QVERIFY(utf8Editor != nullptr);
        const QByteArray loadedUtf8 = utf8Editor->getText();
        QVERIFY2(!loadedUtf8.contains("\xEF\xBF\xBD"), "UTF-8 4 MiB seam produced U+FFFD replacement character");
        QCOMPARE(loadedUtf8, utf8Payload);

        // 2. UTF-16LE with surrogate pair (U+1F680 🚀 = 3D D8 80 DE) straddling byte 4,194,304
        QByteArray utf16LePayload;
        utf16LePayload.reserve(kChunk + 64);
        utf16LePayload.append("\xFF\xFE", 2);  // BOM (+2 bytes in first chunk, so payload starts at offset 2)
        // Put (kChunk - 4) bytes of ASCII UTF-16LE ('B', '\0') so high surrogate lands at chunk offset (kChunk - 2)
        for (qsizetype i = 0; i < (kChunk - 4) / 2; ++i) {
            utf16LePayload.append('B');
            utf16LePayload.append('\0');
        }
        // High surrogate (0xD83D) -> ends right at raw byte 4,194,304; low surrogate (0xDE80) starts chunk 2!
        utf16LePayload.append("\x3D\xD8\x80\xDE", 4);
        utf16LePayload.append("T\0\n\0", 4);

        const QString utf16Path = tempDir.filePath(QStringLiteral("seam_utf16le.txt"));
        {
            QFile f(utf16Path);
            QVERIFY(f.open(QIODevice::WriteOnly));
            QCOMPARE(f.write(utf16LePayload), utf16LePayload.size());
        }

        std::unique_ptr<ScintillaNext> utf16Editor(ScintillaNext::fromFile(utf16Path));
        QVERIFY(utf16Editor != nullptr);
        const QByteArray loadedUtf16AsUtf8 = utf16Editor->getText();
        QVERIFY2(!loadedUtf16AsUtf8.contains("\xEF\xBF\xBD"),
                 "UTF-16LE surrogate pair across 4 MiB seam produced U+FFFD replacement character");
        QVERIFY2(loadedUtf16AsUtf8.endsWith(emojiUtf8 + "T\n"), "UTF-16LE seam did not preserve surrogate emoji");
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testMyersDiffFastAndBoundedWithoutOom() {
        QStringList manyLinesA;
        QStringList manyLinesB;
        manyLinesA.reserve(50000);
        manyLinesB.reserve(50000);
        for (int i = 0; i < 50000; ++i) {
            manyLinesA.append(QStringLiteral("line_%1_common_content").arg(i));
            manyLinesB.append(QStringLiteral("line_%1_common_content").arg(i));
        }
        manyLinesB[25000] = QStringLiteral("line_25000_modified_content");

        QElapsedTimer timer;
        timer.start();
        const auto res =
            MyersDiffEngine::compare(manyLinesA.join(QLatin1Char('\n')), manyLinesB.join(QLatin1Char('\n')));
        QVERIFY(res.hasDifferences);
        QCOMPARE(res.modifications, 1);
        QCOMPARE(res.additions, 0);
        QCOMPARE(res.deletions, 0);
        QVERIFY2(timer.elapsed() < 2000, "50k-line diff with 1 modification must not use O(N*M) DP matrix");
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testRegexSafetyBlocksAlternationRedos() {
        QString desc;
        QVERIFY(!RegexSafetyEngine::isSafeRegex(QStringLiteral("(a+)+"), &desc));
        QVERIFY(!RegexSafetyEngine::isSafeRegex(QStringLiteral("(a|a)+"), &desc));
        QVERIFY(!RegexSafetyEngine::isSafeRegex(QStringLiteral("(ab|a)+"), &desc));
        QVERIFY(!RegexSafetyEngine::isSafeRegex(QStringLiteral("((x)*)*"), &desc));
        QVERIFY(!RegexSafetyEngine::isSafeRegex(QStringLiteral("(.*a)+"), &desc));

        // Disjoint safe alternations must continue working
        QVERIFY(RegexSafetyEngine::isSafeRegex(QStringLiteral("(foo|bar)+"), &desc));
        QVERIFY(RegexSafetyEngine::isSafeRegex(QStringLiteral("\\b[A-Za-z0-9_]+\\b"), &desc));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testMassiveDistinctDiffBoundsCleanlyWithTruncationWarning() {
        QStringList aLines;
        QStringList bLines;
        aLines.reserve(10000);
        bLines.reserve(10000);
        for (int i = 0; i < 10000; ++i) {
            aLines.append(QStringLiteral("left_unique_%1").arg(i));
            bLines.append(QStringLiteral("right_unique_%1").arg(i));
        }

        QElapsedTimer timer;
        timer.start();
        const auto res = MyersDiffEngine::compare(aLines.join(QLatin1Char('\n')), bLines.join(QLatin1Char('\n')));
        QVERIFY(res.hasDifferences);
        QVERIFY(res.isTruncated);
        QVERIFY(!res.warningMessage.isEmpty());
        QVERIFY2(timer.elapsed() < 1000, "Pathological diff must truncate within bounded budget");
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testAtomicSavePreservesTargetOnWriteError() {
        const QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());
        const QString filePath = tempDir.filePath(QStringLiteral("important.txt"));
        {
            QFile f(filePath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("original-sacred-content\n");
        }

        std::unique_ptr<ScintillaNext> editor(ScintillaNext::fromFile(filePath));
        QVERIFY(editor != nullptr);

        // Saving unmodified/modified works cleanly first
        editor->appendText(7, "updated");
        QCOMPARE(editor->save(), QFileDevice::NoError);

        QFile verifyFile(filePath);
        QVERIFY(verifyFile.open(QIODevice::ReadOnly));
        QCOMPARE(verifyFile.readAll(), QByteArray("original-sacred-content\nupdated"));
        verifyFile.close();

#ifdef Q_OS_UNIX
        if (::geteuid() != 0) {
            // Make parent dir read-only so atomic temp creation fails; existing target MUST stay intact
            const QString dirPath = tempDir.path();
            QVERIFY(QFile::setPermissions(dirPath, QFileDevice::ReadOwner | QFileDevice::ExeOwner |
                                                       QFileDevice::ReadGroup | QFileDevice::ExeGroup |
                                                       QFileDevice::ReadOther | QFileDevice::ExeOther));
            editor->appendText(6, "_more!");
            const QFileDevice::FileError err = editor->save();
            (void)QFile::setPermissions(dirPath,
                                        QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
            QVERIFY(err != QFileDevice::NoError);

            QFile preserveCheck(filePath);
            QVERIFY(preserveCheck.open(QIODevice::ReadOnly));
            QCOMPARE(preserveCheck.readAll(), QByteArray("original-sacred-content\nupdated"));
        }
#endif
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testEncodingDetectorStrictUtf8AndBoundaryCases() {
        const auto asciiRes = EncodingDetector::detect(QByteArray("Hello SparkNotePad ASCII line 1\nline 2\n"));
        QCOMPARE(asciiRes.encoding, QStringLiteral("UTF-8"));
        QCOMPARE(asciiRes.confidence, 90);
        QCOMPARE(asciiRes.detectionMethod, QStringLiteral("ASCII (UTF-8 Compatible)"));

        const auto utf8Res = EncodingDetector::detect(QByteArray("Halo Café 🚀 日本語 €\n"));
        QCOMPARE(utf8Res.encoding, QStringLiteral("UTF-8"));
        QCOMPARE(utf8Res.confidence, 95);
        QCOMPARE(utf8Res.detectionMethod, QStringLiteral("Strict UTF-8 Validator"));

        // Overlong, lone continuation, UTF-16 surrogate in UTF-8, and > U+10FFFF must NOT be detected as strict UTF-8
        const QByteArray invalidSamples[] = {
            QByteArray("bad\xC0\xAFoverlong"), QByteArray("bad\x80\x81"),      QByteArray("bad\xED\xA0\x80"),
            QByteArray("bad\xF4\x90\x80\x80"), QByteArray("Caf\xE9 cr\xE8me"),
        };
        for (const QByteArray &bad : invalidSamples) {
            const auto res = EncodingDetector::detect(bad);
            QVERIFY(res.detectionMethod != QStringLiteral("Strict UTF-8 Validator"));
            QVERIFY(res.detectionMethod != QStringLiteral("ASCII (UTF-8 Compatible)"));
        }

        // Valid >65536-byte UTF-8 where a multi-byte sequence straddles the 65536-byte detector sample edge
        QByteArray splitSample(65534, 'x');
        splitSample.append("\xF0\x9F\x9A\x80");  // bytes at 65534..65537
        splitSample.append("_\xC3\xA9_tail");
        const auto splitRes = EncodingDetector::detect(splitSample);
        QCOMPARE(splitRes.encoding, QStringLiteral("UTF-8"));
        QVERIFY(splitRes.detectionMethod == QStringLiteral("ASCII (UTF-8 Compatible)") ||
                splitRes.detectionMethod == QStringLiteral("Strict UTF-8 Validator"));
    }
};
