#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 *
 * Symbolic style-ID resolution, legacy migration, keyword-set bounds safety,
 * and strictly opt-in Scintilla substyle lifecycle helpers.
 */

#ifndef LEXERSTYLEHELPER_H
#define LEXERSTYLEHELPER_H

#include "Scintilla.h"

#include <QHash>
#include <QString>
#include <QStringList>
#include <optional>

class ScintillaEdit;

namespace sparknotepad::lexer {

inline constexpr int kMaxKeywordSetIndex = KEYWORDSET_MAX;

struct SubstyleResult {
    bool active = false;
    int startStyle = 0;
    int allocatedCount = 0;
};

std::optional<int> resolveSymbolicStyleId(const QString &symbol);

int translateLegacyStyleId(const QString &symbol, int legacyNumericId, const QHash<int, QString> &legacyIdToSymbol,
                           QString *diagnosticOut = nullptr);

constexpr bool isValidKeywordSetIndex(int index) noexcept {
    return index >= 0 && index <= kMaxKeywordSetIndex;
}

QStringList normalizeAndSortKeywords(const QString &rawKeywords, bool *hadDuplicates = nullptr);

bool applyKeywordSetSafely(ScintillaEdit *editor, int index, const QString &keywords, QString *diagnosticOut = nullptr);

SubstyleResult applyOptInSubstyles(ScintillaEdit *editor, int styleBase, const QStringList &identifierGroups,
                                   bool optInEnabled, QString *diagnosticOut = nullptr);

void releaseSubstylesSafely(ScintillaEdit *editor);

}  // namespace sparknotepad::lexer

#endif  // LEXERSTYLEHELPER_H
