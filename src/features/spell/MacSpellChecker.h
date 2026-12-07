#pragma once
/*
 * This file is part of SparkNotePad.
 * Native macOS AppKit NSSpellChecker backend (+0 KB bundled dependencies).
 */

#include "ISpellChecker.h"

#include <cstdint>

class MacSpellChecker final : public ISpellChecker {
public:
    MacSpellChecker();
    ~MacSpellChecker() override;

    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] QString backendName() const override;
    [[nodiscard]] bool isCorrect(const QString &word) const override;
    [[nodiscard]] QStringList suggestions(const QString &word, int maxSuggestions = 6) const override;
    bool addToPersonalDictionary(const QString &word) override;
    bool ignoreWord(const QString &word) override;

private:
    std::intptr_t m_spellTag = 0;
    bool m_hasTag = false;
};
