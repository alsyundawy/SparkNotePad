#include "NullSpellChecker.h"

bool NullSpellChecker::isAvailable() const {
    return false;
}

QString NullSpellChecker::backendName() const {
    return QStringLiteral("Unavailable");
}

bool NullSpellChecker::isCorrect(const QString &word) const {
    Q_UNUSED(word);
    return true;
}

QStringList NullSpellChecker::suggestions(const QString &word, int maxSuggestions) const {
    Q_UNUSED(word);
    Q_UNUSED(maxSuggestions);
    return {};
}

bool NullSpellChecker::addToPersonalDictionary(const QString &word) {
    Q_UNUSED(word);
    return false;
}

bool NullSpellChecker::ignoreWord(const QString &word) {
    Q_UNUSED(word);
    return false;
}
