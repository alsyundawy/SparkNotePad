#pragma once
/*
 * This file is part of SparkNotePad.
 * Viewport-bounded spell check decorator using Scintilla indicators.
 */

#include "../../decorators/EditorDecorator.h"
#include "ISpellChecker.h"

#include <QPair>
#include <QStringList>
#include <memory>

class QTimer;

class SpellCheckDecorator final : public EditorDecorator {
    Q_OBJECT

public:
    static constexpr sptr_t kViewportPaddingLines = 150;
    static constexpr sptr_t kMaxLineBytes = 2048;

    explicit SpellCheckDecorator(ScintillaNext *editor, ISpellChecker *checker = nullptr, bool takeOwnership = false);
    ~SpellCheckDecorator() override = default;

    [[nodiscard]] int indicatorId() const { return m_indicator; }
    [[nodiscard]] const ISpellChecker *checker() const { return m_checker; }

    bool misspelledWordAt(sptr_t pos, QString *outWord, sptr_t *outStart, sptr_t *outEnd) const;
    [[nodiscard]] QStringList suggestionsForWord(const QString &word, int maxCount = 6) const;
    void replaceWordRange(sptr_t startPos, sptr_t endPos, const QString &replacement);
    void addWordToDictionary(const QString &word);
    void ignoreWord(const QString &word);

    [[nodiscard]] static QPair<sptr_t, sptr_t> computeViewportLineRange(sptr_t firstVisibleDocLine,
                                                                        sptr_t linesOnScreen, sptr_t totalDocLines,
                                                                        sptr_t paddingLines = kViewportPaddingLines);

public slots:
    void recheckVisibleRegionNow();
    void clearIndicators();
    void notify(const Scintilla::NotificationData *pscn) override;

private:
    static bool shouldSkipToken(const QString &lineText, qsizetype startIdx, qsizetype endIdx, const QString &word);

    ISpellChecker *m_checker = nullptr;
    std::unique_ptr<ISpellChecker> m_ownedChecker;
    QTimer *m_timer = nullptr;
    int m_indicator = -1;
};
