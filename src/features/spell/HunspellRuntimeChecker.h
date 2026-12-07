#pragma once
/*
 * This file is part of SparkNotePad.
 * Zero-bloat runtime Hunspell spell checker for Linux and FreeBSD via QLibrary.
 * Uses only system-installed libhunspell and dictionaries when present; degrades silently if absent.
 */

#include "ISpellChecker.h"

#include <QLibrary>
#include <QPair>
#include <QSet>
#include <QStringList>

class QTextCodec;

class HunspellRuntimeChecker final : public ISpellChecker {
public:
    explicit HunspellRuntimeChecker(const QStringList &libraryCandidates = defaultLibraryNames(),
                                    const QStringList &dictSearchDirs = defaultDictionaryDirs(),
                                    const QString &personalDictPath = defaultPersonalDictionaryPath());
    ~HunspellRuntimeChecker() override;

    [[nodiscard]] bool isAvailable() const override;
    [[nodiscard]] QString backendName() const override;
    [[nodiscard]] bool isCorrect(const QString &word) const override;
    [[nodiscard]] QStringList suggestions(const QString &word, int maxSuggestions = 6) const override;
    bool addToPersonalDictionary(const QString &word) override;
    bool ignoreWord(const QString &word) override;

    [[nodiscard]] static QStringList defaultLibraryNames();
    [[nodiscard]] static QStringList defaultDictionaryDirs();
    [[nodiscard]] static QString defaultPersonalDictionaryPath();
    [[nodiscard]] static QPair<QString, QString> resolveDictionaryPair(const QStringList &preferredLocales,
                                                                       const QStringList &searchDirs);

private:
    using HunspellCreateFn = void *(*)(const char *affpath, const char *dpath);
    using HunspellDestroyFn = void (*)(void *handle);
    using HunspellSpellFn = int (*)(void *handle, const char *word);
    using HunspellSuggestFn = int (*)(void *handle, char ***slst, const char *word);
    using HunspellFreeListFn = void (*)(void *handle, char ***slst, int n);
    using HunspellAddFn = int (*)(void *handle, const char *word);

    QByteArray encodeWord(const QString &word) const;
    QString decodeWord(const char *raw) const;
    void loadPersonalDictionary();

    QLibrary m_library;
    void *m_handle = nullptr;
    HunspellCreateFn m_createFn = nullptr;
    HunspellDestroyFn m_destroyFn = nullptr;
    HunspellSpellFn m_spellFn = nullptr;
    HunspellSuggestFn m_suggestFn = nullptr;
    HunspellFreeListFn m_freeListFn = nullptr;
    HunspellAddFn m_addFn = nullptr;
    const QTextCodec *m_codec = nullptr;
    QString m_dictionaryName;
    QString m_personalDictPath;
    QSet<QString> m_personalWords;
    QSet<QString> m_ignoredWords;
};
