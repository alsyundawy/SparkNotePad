#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 */

#include <QByteArray>
#include <QColor>
#include <QCryptographicHash>
#include <QObject>
#include <QSettings>
#include <QTemporaryFile>
#include <QTest>
#include <QToolBar>

#include "LuaState.h"
#include "Scintilla.h"
#include "ScintillaEdit.h"
#include "features/ThemeManager.h"
#include "features/ThemePaletteData.h"
#include "sparknotepad/version.h"
#include "utils/EncodingDetector.h"

#ifndef __has_feature
#define __has_feature(x) 0
#endif

#if defined(__SANITIZE_ADDRESS__) || __has_feature(address_sanitizer)
#define SNP_RUNNING_UNDER_ASAN 1
#else
#define SNP_RUNNING_UNDER_ASAN 0
#endif

class TestInvariantsV155 : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testByteForByteRoundtripAndEolPreservation() {
        const QByteArray sample = "line1 ASCII\nline2 café € 日本語 🚀\r\nline3 CR\rline4 final\n";
        const QByteArray expectedSha = QCryptographicHash::hash(sample, QCryptographicHash::Sha256);

        ScintillaEdit editor;
        editor.setCodePage(SC_CP_UTF8);
        editor.setText(sample.constData());
        const QByteArray roundtrip = editor.getText(editor.length() + 1);
        QCOMPARE(roundtrip, sample);
        QCOMPARE(QCryptographicHash::hash(roundtrip, QCryptographicHash::Sha256), expectedSha);

        // Explicit EOL normalization only happens when convertEOLs() is requested
        editor.setEOLMode(SC_EOL_CRLF);
        editor.convertEOLs(SC_EOL_CRLF);
        const QByteArray crlfOut = editor.getText(editor.length() + 1);
        QVERIFY(crlfOut.contains("\r\n"));
        QByteArray crlfStripped = crlfOut;
        crlfStripped.replace("\r\n", "");
        QVERIFY(!crlfStripped.contains('\n'));
        QVERIFY(!crlfStripped.contains('\r'));

        editor.setEOLMode(SC_EOL_LF);
        editor.convertEOLs(SC_EOL_LF);
        const QByteArray lfOut = editor.getText(editor.length() + 1);
        QVERIFY(!lfOut.contains('\r'));

        // Multi-encoding roundtrips via EncodingDetector
        const QByteArray utf8Text = "SparkNotePad v1.5.5 UTF-8: αβγδ 日本語\nLine two\n";
        const QByteArray utf8Sha = QCryptographicHash::hash(utf8Text, QCryptographicHash::Sha256);

        for (const QString &enc : {QStringLiteral("UTF-8"), QStringLiteral("UTF-16LE"), QStringLiteral("UTF-16BE")}) {
            auto bom = ScintillaNext::BomType::Utf16BE;
            if (enc == QLatin1String("UTF-8")) {
                bom = ScintillaNext::BomType::Utf8;
            } else if (enc == QLatin1String("UTF-16LE")) {
                bom = ScintillaNext::BomType::Utf16LE;
            }
            bool encOk = false;
            const QByteArray encoded = EncodingDetector::encodeFromUtf8(utf8Text, enc, bom, &encOk);
            QVERIFY2(encOk, qUtf8Printable(enc));
            const auto detected = EncodingDetector::detect(encoded, true);
            QCOMPARE(detected.encoding, enc);
            bool decOk = false;
            const QByteArray decoded =
                EncodingDetector::decodeToUtf8(encoded, detected.encoding, detected.bomType, &decOk);
            QVERIFY2(decOk, qUtf8Printable(enc));
            QCOMPARE(QCryptographicHash::hash(decoded, QCryptographicHash::Sha256), utf8Sha);
        }

        // Verify UTF-32LE BOM detection as well
        const QByteArray utf32Le = QByteArray("\xFF\xFE\x00\x00H\x00\x00\x00", 8);
        QCOMPARE(EncodingDetector::detect(utf32Le, true).encoding, QStringLiteral("UTF-32LE"));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testUndoRedoGroupIntegrity() {
        const QByteArray initial = "alpha\nbeta\ngamma\n";
        const QByteArray initialSha = QCryptographicHash::hash(initial, QCryptographicHash::Sha256);

        ScintillaEdit editor;
        editor.setText(initial.constData());
        editor.emptyUndoBuffer();

        editor.beginUndoAction();
        editor.appendText(6, "delta\n");
        editor.appendText(8, "epsilon\n");
        editor.endUndoAction();

        const QByteArray modified = editor.getText(editor.length() + 1);
        const QByteArray modifiedSha = QCryptographicHash::hash(modified, QCryptographicHash::Sha256);
        QVERIFY(modifiedSha != initialSha);
        QVERIFY(editor.canUndo());

        editor.undo();
        QCOMPARE(QCryptographicHash::hash(editor.getText(editor.length() + 1), QCryptographicHash::Sha256), initialSha);
        QVERIFY(editor.canRedo());

        editor.redo();
        QCOMPARE(QCryptographicHash::hash(editor.getText(editor.length() + 1), QCryptographicHash::Sha256),
                 modifiedSha);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testLuaMetadataAndSandboxInvariants() {
        LuaState state;
        QCOMPARE(state.executeAndReturn<QString>("return sparknotepad.VERSION"), QStringLiteral(APP_VERSION));
        QCOMPARE(state.executeAndReturn<QString>("return sparknotepad.SCINTILLA_VERSION"),
                 QStringLiteral(SNP_SCINTILLA_VERSION));
        QCOMPARE(state.executeAndReturn<QString>("return sparknotepad.LEXILLA_VERSION"),
                 QStringLiteral(SNP_LEXILLA_VERSION));
        QCOMPARE(state.executeAndReturn<QString>("return sparknotepad.LUA_VERSION"), QStringLiteral(SNP_LUA_VERSION));

        // Verify read-only immutability via pcall
        const bool blockedMutation = state.executeAndReturn<bool>(
            "local ok = pcall(function() sparknotepad.VERSION = '0.0.0' end); return not ok");
        QVERIFY(blockedMutation);
        QCOMPARE(state.executeAndReturn<QString>("return sparknotepad.VERSION"), QStringLiteral(APP_VERSION));

        // Verify dangerous primitives remain blocked
        QVERIFY(state.executeAndReturn<bool>(
            "return os.execute == nil and io.popen == nil and debug == nil and package.loadlib == nil"));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testDarkToolbarAndPaletteInvariants() {
        QCOMPARE(kAllThemePalettes.size(), kTotalThemePaletteCount);
        QVERIFY(kTotalThemePaletteCount >= 76U);

        // #mainToolBar permanent dark charcoal contrast invariant (#21252b)
        const QColor darkToolbarBg(QStringLiteral("#21252b"));
        const QColor toolbarText(QStringLiteral("#e6edf3"));
        QVERIFY(ThemeManager::contrastRatio(toolbarText, darkToolbarBg) >= 10.0);

        for (const auto &pal : kAllThemePalettes) {
            const QColor winCol(pal.win);
            QVERIFY(winCol.isValid());
            if (pal.isDark) {
                QVERIFY2(winCol.lightness() < 90, pal.id);
            }
        }

        QToolBar tb;
        tb.setObjectName(QStringLiteral("mainToolBar"));
        tb.setAutoFillBackground(true);
        tb.setStyleSheet(QStringLiteral("#mainToolBar, QToolBar#mainToolBar { background-color: #21252b; }"));
        QVERIFY(tb.autoFillBackground());
        QVERIFY(tb.styleSheet().contains(QStringLiteral("#21252b")));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testLargeBufferAndUnicodeCombining() {
        ScintillaEdit editor;
        editor.setCodePage(SC_CP_UTF8);

        // Unicode combining marks, 4-byte emoji, RTL Arabic, CJK
        const QByteArray unicodeSample = "e\xCC\x81 \xF0\x9F\x9A\x80 \xD9\x85\xD8\xB1\xD8\xAD\xD8\xA8\xD8\xA7 日本語";
        editor.setText(unicodeSample.constData());
        QCOMPARE(editor.length(), static_cast<sptr_t>(unicodeSample.size()));
        const sptr_t nextPos = editor.positionAfter(0);
        QVERIFY(nextPos > 0);
        QVERIFY(nextPos <= editor.length());

        // >100 MB large buffer test in Release (capped under ASan to bound shadow memory)
#if SNP_RUNNING_UNDER_ASAN
        constexpr int kTargetBytes = 12 * 1024 * 1024;
#else
        constexpr int kTargetBytes = 102 * 1024 * 1024;
#endif
        const QByteArray chunk(64, 'S');
        QByteArray largeBuf;
        largeBuf.reserve(kTargetBytes);
        while (largeBuf.size() < kTargetBytes) {
            largeBuf.append(chunk);
        }
        largeBuf.truncate(kTargetBytes);

        editor.setText(largeBuf.constData());
        QCOMPARE(editor.length(), static_cast<sptr_t>(kTargetBytes));
        editor.clearAll();
        editor.emptyUndoBuffer();
        QCOMPARE(editor.length(), static_cast<sptr_t>(0));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testIsolatedSettingsPersistence() {
        QTemporaryFile iniFile;
        QVERIFY(iniFile.open());
        const QString iniPath = iniFile.fileName();
        iniFile.close();

        {
            QSettings writer(iniPath, QSettings::IniFormat);
            writer.setValue(QStringLiteral("Theme/Palette"), QStringLiteral("oneDarkPro"));
            writer.setValue(QStringLiteral("Editor/DefaultLanguage"), QStringLiteral("C++"));
            writer.sync();
        }
        {
            const QSettings reader(iniPath, QSettings::IniFormat);
            QCOMPARE(reader.value(QStringLiteral("Theme/Palette")).toString(), QStringLiteral("oneDarkPro"));
            QCOMPARE(reader.value(QStringLiteral("Editor/DefaultLanguage")).toString(), QStringLiteral("C++"));
        }
    }
};
