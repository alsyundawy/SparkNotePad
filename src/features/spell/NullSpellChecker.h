#pragma once
/*
 * This file is part of SparkNotePad.
 * Zero-overhead null fallback spell checker when no native backend/dictionary is active.
 */

#include "ISpellChecker.h"

class NullSpellChecker final : public ISpellChecker {
public:
    NullSpellChecker() = default;
    ~NullSpellChecker() override = default;

    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] QString backendName() const override;
    [[nodiscard]] bool isCorrect(const QString &word) const override;
    [[nodiscard]] QStringList suggestions(const QString &word, int maxSuggestions = 6) const override;
    bool addToPersonalDictionary(const QString &word) override;
    bool ignoreWord(const QString &word) override;
};
