#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 */

#include <QColor>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QTest>

#include "SciLexer.h"
#include "StyleNames.h"
#include "features/LexerStyleHelper.h"
#include "features/ThemeManager.h"
#include "features/ThemePaletteData.h"

class TestStyleMigration : public QObject {
    Q_OBJECT

private slots:
    void testSymbolicStyleResolution() const {
        QVERIFY(sparknotepad::styles::symbolicNamesCount() >= 2200U);
        const auto cComment = sparknotepad::lexer::resolveSymbolicStyleId(QStringLiteral("SCE_C_COMMENT"));
        QVERIFY(cComment.has_value());
        QCOMPARE(cComment.value_or(-1), SCE_C_COMMENT);

        const auto cWord = sparknotepad::lexer::resolveSymbolicStyleId(QStringLiteral("SCE_C_WORD"));
        QVERIFY(cWord.has_value());
        QCOMPARE(cWord.value_or(-1), SCE_C_WORD);

        const auto rIdent = sparknotepad::lexer::resolveSymbolicStyleId(QStringLiteral("SCE_R_IDENTIFIER"));
        QVERIFY(rIdent.has_value());
        QCOMPARE(rIdent.value_or(-1), SCE_R_IDENTIFIER);

        QVERIFY(!sparknotepad::lexer::resolveSymbolicStyleId(QStringLiteral("SCE_NONEXISTENT_SYMBOL")).has_value());
        QVERIFY(!sparknotepad::lexer::resolveSymbolicStyleId(QString()).has_value());
    }

    void testLegacyMigrationDeterminismAndFallback() const {
        QHash<int, QString> legacyMap;
        legacyMap.insert(99, QStringLiteral("SCE_C_COMMENTLINE"));

        // Direct symbolic migration
        QString diag;
        const int direct =
            sparknotepad::lexer::translateLegacyStyleId(QStringLiteral("SCE_C_STRING"), 999, legacyMap, &diag);
        QCOMPARE(direct, SCE_C_STRING);
        QVERIFY(diag.isEmpty());

        // Legacy numeric -> symbolic -> current ID
        const int translated = sparknotepad::lexer::translateLegacyStyleId(QString(), 99, legacyMap, &diag);
        QCOMPARE(translated, SCE_C_COMMENTLINE);
        QVERIFY(diag.isEmpty());

        // Idempotent re-translation
        const int secondPass = sparknotepad::lexer::translateLegacyStyleId(QStringLiteral("SCE_C_COMMENTLINE"),
                                                                           translated, legacyMap, &diag);
        QCOMPARE(secondPass, SCE_C_COMMENTLINE);

        // Unmapped numeric fallback preserves color ID without silent discard
        const int fallback = sparknotepad::lexer::translateLegacyStyleId(QString(), 245, legacyMap, &diag);
        QCOMPARE(fallback, 245);
        QVERIFY(!diag.isEmpty());
    }

    void testThemePalettesAndDarkToolbarInvariant() const {
        QCOMPARE(kAllThemePalettes.size(), kTotalThemePaletteCount);
        QVERIFY(kAllThemePalettes.size() >= static_cast<std::size_t>(76));
        QSet<QString> families;
        for (const auto &pal : kAllThemePalettes) {
            families.insert(QString::fromLatin1(pal.family));
            QVERIFY(QColor(pal.win).isValid());
            QVERIFY(QColor(pal.card).isValid());
            QVERIFY(QColor(pal.txtPri).isValid());
            QVERIFY(ThemeManager::contrastRatio(QColor(pal.txtPri), QColor(pal.card)) >= 3.0);
        }
        QVERIFY(families.size() >= 25);
    }
};
