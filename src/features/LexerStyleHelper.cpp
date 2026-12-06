/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 *
 * Symbolic style-ID resolution, legacy migration, keyword-set bounds safety,
 * and strictly opt-in Scintilla substyle lifecycle helpers.
 */

#include "LexerStyleHelper.h"
#include "ScintillaEdit.h"
#include "StyleNames.h"

#include <QCollator>
#include <QRegularExpression>
#include <QSet>
#include <algorithm>

namespace sparknotepad::lexer {

std::optional<int> resolveSymbolicStyleId(const QString &symbol) {
    if (symbol.isEmpty()) {
        return std::nullopt;
    }
    const QByteArray utf8 = symbol.toUtf8();
    return sparknotepad::styles::resolveStyleId(
        std::string_view(utf8.constData(), static_cast<std::size_t>(utf8.size())));
}

int translateLegacyStyleId(const QString &symbol, int legacyNumericId, const QHash<int, QString> &legacyIdToSymbol,
                           QString *diagnosticOut) {
    if (const auto direct = resolveSymbolicStyleId(symbol); direct.has_value()) {
        return *direct;
    }
    if (const auto it = legacyIdToSymbol.constFind(legacyNumericId); it != legacyIdToSymbol.constEnd()) {
        if (const auto mapped = resolveSymbolicStyleId(it.value()); mapped.has_value()) {
            return *mapped;
        }
    }
    if (diagnosticOut != nullptr) {
        *diagnosticOut = QStringLiteral("Ambiguous or unmapped legacy style id=%1 (symbol='%2'); preserving fallback.")
                             .arg(legacyNumericId)
                             .arg(symbol);
    }
    return legacyNumericId;
}

QStringList normalizeAndSortKeywords(const QString &rawKeywords, bool *hadDuplicates) {
    static const QRegularExpression wsRe(QStringLiteral("\\s+"));
    const QStringList tokens = rawKeywords.split(wsRe, Qt::SkipEmptyParts);
    QSet<QString> seen;
    QStringList uniqueTokens;
    uniqueTokens.reserve(tokens.size());
    bool duplicateFound = false;

    for (const QString &tok : tokens) {
        if (seen.contains(tok)) {
            duplicateFound = true;
            continue;
        }
        seen.insert(tok);
        uniqueTokens.push_back(tok);
    }

    QCollator collator;
    collator.setCaseSensitivity(Qt::CaseSensitive);
    std::ranges::sort(uniqueTokens,
                      [&collator](const QString &a, const QString &b) { return collator.compare(a, b) < 0; });

    if (hadDuplicates != nullptr) {
        *hadDuplicates = duplicateFound;
    }
    return uniqueTokens;
}

bool applyKeywordSetSafely(ScintillaEdit *editor, int index, const QString &keywords, QString *diagnosticOut) {
    if (editor == nullptr) {
        if (diagnosticOut != nullptr) {
            *diagnosticOut = QStringLiteral("Cannot apply keywords: editor pointer is null.");
        }
        return false;
    }
    if (!isValidKeywordSetIndex(index)) {
        if (diagnosticOut != nullptr) {
            *diagnosticOut =
                QStringLiteral("Keyword set index %1 out of valid range [0..%2].").arg(index).arg(kMaxKeywordSetIndex);
        }
        return false;
    }
    const QByteArray utf8 = keywords.toUtf8();
    editor->setKeyWords(static_cast<sptr_t>(index), utf8.constData());
    return true;
}

SubstyleResult applyOptInSubstyles(ScintillaEdit *editor, int styleBase, const QStringList &identifierGroups,
                                   bool optInEnabled, QString *diagnosticOut) {
    if (!optInEnabled || editor == nullptr || identifierGroups.isEmpty()) {
        return SubstyleResult{};
    }

    const QByteArray supportedBases = editor->subStyleBases();
    if (styleBase < 0 || styleBase > 255 || !supportedBases.contains(static_cast<char>(styleBase))) {
        if (diagnosticOut != nullptr) {
            *diagnosticOut =
                QStringLiteral("Lexer does not support substyles on base style %1; falling back to primary styles.")
                    .arg(styleBase);
        }
        return SubstyleResult{};
    }

    const sptr_t requested = identifierGroups.size();
    const sptr_t startStyle = editor->allocateSubStyles(static_cast<sptr_t>(styleBase), requested);
    const sptr_t allocatedLen = editor->subStylesLength(static_cast<sptr_t>(styleBase));
    if (startStyle < 0 || allocatedLen < requested) {
        editor->freeSubStyles();
        if (diagnosticOut != nullptr) {
            *diagnosticOut =
                QStringLiteral(
                    "Substyle allocation failed or style range exhausted for base %1 (requested=%2, got=%3); "
                    "falling back cleanly.")
                    .arg(styleBase)
                    .arg(requested)
                    .arg(allocatedLen);
        }
        return SubstyleResult{};
    }

    for (sptr_t i = 0; i < requested; ++i) {
        const QByteArray idents = identifierGroups[static_cast<int>(i)].toUtf8();
        editor->setIdentifiers(startStyle + i, idents.constData());
    }

    return SubstyleResult{true, static_cast<int>(startStyle), static_cast<int>(requested)};
}

void releaseSubstylesSafely(ScintillaEdit *editor) {
    if (editor != nullptr) {
        editor->freeSubStyles();
    }
}

}  // namespace sparknotepad::lexer
