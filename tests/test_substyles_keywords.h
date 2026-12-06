#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 */

#include <QObject>
#include <QTest>

#include "ILexer.h"
#include "Lexilla.h"
#include "LuaState.h"
#include "SciLexer.h"
#include "ScintillaEdit.h"
#include "features/LexerStyleHelper.h"

class TestSubstylesKeywords : public QObject {
    Q_OBJECT

private slots:
    void testKeywordSetBounds() const {
        QCOMPARE(sparknotepad::lexer::kMaxKeywordSetIndex, 8);
        QVERIFY(sparknotepad::lexer::isValidKeywordSetIndex(0));
        QVERIFY(sparknotepad::lexer::isValidKeywordSetIndex(8));
        QVERIFY(!sparknotepad::lexer::isValidKeywordSetIndex(-1));
        QVERIFY(!sparknotepad::lexer::isValidKeywordSetIndex(9));

        ScintillaEdit editor;
        editor.setILexer(reinterpret_cast<sptr_t>(CreateLexer("cpp")));

        QString diag;
        QVERIFY(sparknotepad::lexer::applyKeywordSetSafely(&editor, 0, QStringLiteral("if else return"), &diag));
        QVERIFY(diag.isEmpty());

        // Maximum valid index (8)
        QVERIFY(sparknotepad::lexer::applyKeywordSetSafely(&editor, 8, QStringLiteral("custom_kw"), &diag));
        QVERIFY(diag.isEmpty());

        // Empty keyword set must succeed safely
        QVERIFY(sparknotepad::lexer::applyKeywordSetSafely(&editor, 1, QString(), &diag));

        // First invalid index (9) and negative (-1) must fail with clear diagnostic
        QVERIFY(!sparknotepad::lexer::applyKeywordSetSafely(&editor, 9, QStringLiteral("bad"), &diag));
        QVERIFY(diag.contains(QStringLiteral("out of valid range")));

        diag.clear();
        QVERIFY(!sparknotepad::lexer::applyKeywordSetSafely(&editor, -1, QStringLiteral("bad"), &diag));
        QVERIFY(diag.contains(QStringLiteral("out of valid range")));

        // Null editor check
        diag.clear();
        QVERIFY(!sparknotepad::lexer::applyKeywordSetSafely(nullptr, 0, QStringLiteral("x"), &diag));
        QVERIFY(!diag.isEmpty());
    }

    void testKeywordDeduplicationAndUnicodeSort() const {
        bool hadDup = false;
        const QStringList emptyRes = sparknotepad::lexer::normalizeAndSortKeywords(QString(), &hadDup);
        QVERIFY(emptyRes.isEmpty());
        QVERIFY(!hadDup);

        const QString raw = QStringLiteral("zeta  alpha café\talpha 日本語\nβeta");
        const QStringList sorted = sparknotepad::lexer::normalizeAndSortKeywords(raw, &hadDup);
        QVERIFY(hadDup);
        QCOMPARE(sorted.size(), 5);
        QVERIFY(sorted.contains(QStringLiteral("café")));
        QVERIFY(sorted.contains(QStringLiteral("日本語")));
        QVERIFY(sorted.contains(QStringLiteral("βeta")));
    }

    void testOptInSubstylesAndLifecycleCleanup() const {
        ScintillaEdit editor;
        editor.setILexer(reinterpret_cast<sptr_t>(CreateLexer("cpp")));

        // Opt-out by default: must remain inactive even if cpp supports SCE_C_IDENTIFIER substyles
        QString diag;
        const auto offRes = sparknotepad::lexer::applyOptInSubstyles(
            &editor, SCE_C_IDENTIFIER, {QStringLiteral("MyType"), QStringLiteral("kConst")}, false, &diag);
        QVERIFY(!offRes.active);
        QCOMPARE(editor.subStylesLength(SCE_C_IDENTIFIER), static_cast<sptr_t>(0));

        // Opt-in enabled on valid base style (SCE_C_IDENTIFIER)
        const auto onRes = sparknotepad::lexer::applyOptInSubstyles(
            &editor, SCE_C_IDENTIFIER, {QStringLiteral("MyType"), QStringLiteral("kConst")}, true, &diag);
        QVERIFY(onRes.active);
        QCOMPARE(onRes.allocatedCount, 2);
        QCOMPARE(editor.subStylesLength(SCE_C_IDENTIFIER), static_cast<sptr_t>(2));
        QCOMPARE(editor.styleFromSubStyle(onRes.startStyle), static_cast<sptr_t>(SCE_C_IDENTIFIER));

        // Cleanup restores zero substyle length
        sparknotepad::lexer::releaseSubstylesSafely(&editor);
        QCOMPARE(editor.subStylesLength(SCE_C_IDENTIFIER), static_cast<sptr_t>(0));

        // Lexilla 5.6.0 R lexer substyle support check (SCE_R_IDENTIFIER)
        editor.setILexer(reinterpret_cast<sptr_t>(CreateLexer("r")));
        const auto rRes =
            sparknotepad::lexer::applyOptInSubstyles(&editor, SCE_R_IDENTIFIER, {QStringLiteral("pi e")}, true, &diag);
        QVERIFY(rRes.active);
        sparknotepad::lexer::releaseSubstylesSafely(&editor);

        // Exhaustion / unsupported base falls back cleanly without crashing
        diag.clear();
        const auto badBase =
            sparknotepad::lexer::applyOptInSubstyles(&editor, SCE_R_DEFAULT, {QStringLiteral("foo")}, true, &diag);
        QVERIFY(!badBase.active);
        QVERIFY(!diag.isEmpty());

        QStringList hugeGroups;
        for (int i = 0; i < 300; ++i) {
            hugeGroups.push_back(QStringLiteral("id%1").arg(i));
        }
        diag.clear();
        const auto exhausted =
            sparknotepad::lexer::applyOptInSubstyles(&editor, SCE_R_IDENTIFIER, hugeGroups, true, &diag);
        QVERIFY(!exhausted.active);
        QVERIFY(!diag.isEmpty());
    }

    void testLuaKeywordBoundsWarningDoesNotCrash() const {
        LuaState state;
        state.executeFile(QStringLiteral(":/scripts/init.lua"));
        // Exercise SetStyle guard with an out-of-range keyword index when editor is nil-safe
        state.execute(
            "editor = { StyleBold = {}, StyleItalic = {}, StyleUnderline = {}, StyleEOLFilled = {}, "
            "KeyWords = {}, Property = {} }; "
            "SetStyle({ keywords = { [0] = 'if', [9] = 'overflow', [-1] = 'neg' } })");
        const bool validSet = state.executeAndReturn<bool>("return editor.KeyWords[0] == 'if'");
        QVERIFY(validSet);
        const bool rejectedSet = state.executeAndReturn<bool>("return editor.KeyWords[9] == nil");
        QVERIFY(rejectedSet);
    }
};
