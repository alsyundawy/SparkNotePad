#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 *
 * Cross-platform spell checking backend interface.
 */

#include <QString>
#include <QStringList>

class ISpellChecker {
public:
    ISpellChecker() = default;
    ISpellChecker(const ISpellChecker &) = delete;
    ISpellChecker &operator=(const ISpellChecker &) = delete;
    ISpellChecker(ISpellChecker &&) = delete;
    ISpellChecker &operator=(ISpellChecker &&) = delete;
    virtual ~ISpellChecker() = default;

    [[nodiscard]] virtual bool isAvailable() const = 0;
    [[nodiscard]] virtual QString backendName() const = 0;
    [[nodiscard]] virtual bool isCorrect(const QString &word) const = 0;
    [[nodiscard]] virtual QStringList suggestions(const QString &word, int maxSuggestions = 6) const = 0;
    virtual bool addToPersonalDictionary(const QString &word) = 0;
    virtual bool ignoreWord(const QString &word) = 0;
};
