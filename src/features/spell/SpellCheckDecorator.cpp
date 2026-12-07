#include "SpellCheckDecorator.h"

#include "SpellCheckerFactory.h"

#include <QRegularExpression>
#include <QStringDecoder>
#include <QStringView>
#include <QTimer>
#include <algorithm>
#include <limits>

using namespace Scintilla;

namespace {
constexpr int kDebounceDelayMs = 180;
constexpr sptr_t kSquiggleRedBgr = 0x3030E8;  // #E83030 in Scintilla 0x00BBGGRR format

bool isWordConnector(QChar ch) {
    return ch == QLatin1Char('_') || ch == QLatin1Char('/') || ch == QLatin1Char('\\');
}

bool isCamelOrMixedCase(const QString &word) {
    if (word.size() < 2) {
        return false;
    }
    bool sawLower = false;
    for (qsizetype i = 0; i < word.size(); ++i) {
        const QChar ch = word.at(i);
        if (ch.isLower()) {
            sawLower = true;
        } else if (sawLower && ch.isUpper()) {
            return true;
        }
    }
    return false;
}
}  // namespace

SpellCheckDecorator::SpellCheckDecorator(ScintillaNext *editor, ISpellChecker *checker, bool takeOwnership)
    : EditorDecorator(editor),
      m_checker(checker != nullptr ? checker : sharedPlatformSpellChecker()),
      m_timer(new QTimer(this)),
      m_indicator(editor->allocateIndicator(QStringLiteral("spell_checker"))) {
    if (takeOwnership && checker != nullptr) {
        m_ownedChecker.reset(checker);
    }

    editor->indicSetStyle(m_indicator, INDIC_SQUIGGLELOW);
    editor->indicSetFore(m_indicator, kSquiggleRedBgr);

    m_timer->setSingleShot(true);
    m_timer->setInterval(kDebounceDelayMs);
    connect(m_timer, &QTimer::timeout, this, &SpellCheckDecorator::recheckVisibleRegionNow);

    connect(this, &EditorDecorator::stateChanged, this, [this](bool isOn) {
        if (isOn) {
            m_timer->start();
        } else {
            m_timer->stop();
            clearIndicators();
        }
    });
}

QPair<sptr_t, sptr_t> SpellCheckDecorator::computeViewportLineRange(sptr_t firstVisibleDocLine, sptr_t linesOnScreen,
                                                                    sptr_t totalDocLines, sptr_t paddingLines) {
    if (totalDocLines <= 0) {
        return {0, -1};
    }
    const sptr_t pad = qMax<sptr_t>(paddingLines, 0);
    const sptr_t visible = qMax<sptr_t>(linesOnScreen, 1);
    const sptr_t first = std::clamp<sptr_t>(firstVisibleDocLine, 0, totalDocLines - 1);
    const sptr_t startLine = qMax<sptr_t>(0, first - pad);
    const sptr_t endLine = qMin<sptr_t>(totalDocLines - 1, first + visible + pad);
    return {startLine, endLine};
}

bool SpellCheckDecorator::shouldSkipToken(const QString &lineText, qsizetype startIdx, qsizetype endIdx,
                                          const QString &word) {
    if (word.size() < 2) {
        return true;
    }
    if (startIdx > 0) {
        const QChar prev = lineText.at(startIdx - 1);
        if (isWordConnector(prev) || prev.isDigit()) {
            return true;
        }
        // Skip scheme prefixes / URLs
        const qsizetype lookback = qMax<qsizetype>(0, startIdx - 8);
        const QString prefix = lineText.mid(lookback, startIdx - lookback);
        if (prefix.contains(QStringLiteral("://")) || prefix.endsWith(QLatin1Char('@'))) {
            return true;
        }
    }
    if (endIdx < lineText.size()) {
        const QChar next = lineText.at(endIdx);
        if (isWordConnector(next) || next.isDigit() || next == QLatin1String(":")) {
            return true;
        }
        if (endIdx + 3 <= lineText.size() && lineText.mid(endIdx, 3) == QStringLiteral("://")) {
            return true;
        }
    }
    // Skip short acronyms (e.g. HTTP, UTF, JSON) and camelCase code identifiers
    if (word.size() <= 6 && word == word.toUpper()) {
        return true;
    }
    if (isCamelOrMixedCase(word)) {
        return true;
    }
    return false;
}

void SpellCheckDecorator::clearIndicators() {
    if (editor == nullptr || m_indicator < 0) {
        return;
    }
    const sptr_t docLen = editor->length();
    if (docLen <= 0) {
        return;
    }
    editor->setIndicatorCurrent(m_indicator);
    editor->indicatorClearRange(0, docLen);
}

void SpellCheckDecorator::recheckVisibleRegionNow() {
    if (!isEnabled() || editor == nullptr || m_indicator < 0 || m_checker == nullptr || !m_checker->isAvailable()) {
        return;
    }

    const sptr_t totalLines = editor->lineCount();
    if (totalLines <= 0) {
        return;
    }

    const sptr_t firstVisibleDoc = editor->docLineFromVisible(editor->firstVisibleLine());
    const sptr_t visibleLines = qMax<sptr_t>(editor->linesOnScreen(), 1);
    const auto range = computeViewportLineRange(firstVisibleDoc, visibleLines, totalLines, kViewportPaddingLines);
    if (range.second < range.first) {
        return;
    }

    const sptr_t regionStart = editor->positionFromLine(range.first);
    const sptr_t regionEnd = editor->lineEndPosition(range.second);
    editor->setIndicatorCurrent(m_indicator);
    if (regionEnd > regionStart) {
        editor->indicatorClearRange(regionStart, regionEnd - regionStart);
    }

    static const QRegularExpression wordRegex(QStringLiteral(R"(\b(\p{L}{2,}(?:['’]\p{L}{1,4})?)\b)"),
                                              QRegularExpression::UseUnicodePropertiesOption);

    for (sptr_t line = range.first; line <= range.second; ++line) {
        const sptr_t lineStart = editor->positionFromLine(line);
        const sptr_t lineEnd = editor->lineEndPosition(line);
        if (lineEnd <= lineStart || (lineEnd - lineStart) > kMaxLineBytes ||
            lineEnd > static_cast<sptr_t>(std::numeric_limits<int>::max())) {
            continue;
        }

        const QByteArray utf8Line = editor->get_text_range(static_cast<int>(lineStart), static_cast<int>(lineEnd));
        QStringDecoder utf8Decoder(QStringDecoder::Utf8);
        const QString lineText = utf8Decoder(utf8Line);
        if (utf8Decoder.hasError()) {
            continue;
        }

        qsizetype prevCharIdx = 0;
        qsizetype prevByteOffset = 0;
        auto it = wordRegex.globalMatch(lineText);
        while (it.hasNext()) {
            const QRegularExpressionMatch match = it.next();
            const qsizetype charStart = match.capturedStart(1);
            const qsizetype charEnd = match.capturedEnd(1);
            const QString word = match.captured(1);

            if (shouldSkipToken(lineText, charStart, charEnd, word)) {
                continue;
            }
            if (m_checker->isCorrect(word)) {
                continue;
            }

            prevByteOffset += QStringView(lineText).sliced(prevCharIdx, charStart - prevCharIdx).toUtf8().size();
            prevCharIdx = charStart;

            const qsizetype wordByteLen = QStringView(lineText).sliced(charStart, charEnd - charStart).toUtf8().size();
            if (wordByteLen > 0) {
                editor->indicatorFillRange(lineStart + prevByteOffset, wordByteLen);
            }
        }
    }
}

void SpellCheckDecorator::notify(const NotificationData *pscn) {
    if (!isEnabled() || pscn == nullptr || m_checker == nullptr || !m_checker->isAvailable()) {
        return;
    }

    if (pscn->nmhdr.code == Notification::Modified) {
        if (FlagSet(pscn->modificationType, ModificationFlags::InsertText) ||
            FlagSet(pscn->modificationType, ModificationFlags::DeleteText)) {
            m_timer->start();
        }
    } else if (pscn->nmhdr.code == Notification::UpdateUI) {
        if (FlagSet(pscn->updated, Update::VScroll) || FlagSet(pscn->updated, Update::HScroll)) {
            m_timer->start();
        }
    } else if (pscn->nmhdr.code == Notification::Zoom) {
        m_timer->start();
    }
}

bool SpellCheckDecorator::misspelledWordAt(sptr_t pos, QString *outWord, sptr_t *outStart, sptr_t *outEnd) const {
    if (!isEnabled() || editor == nullptr || m_indicator < 0 || m_indicator >= 32 || pos < 0 ||
        pos >= editor->length()) {
        return false;
    }

    const quint64 mask = static_cast<quint64>(editor->indicatorAllOnFor(pos));
    if ((mask & (1ULL << m_indicator)) == 0ULL) {
        return false;
    }

    const sptr_t start = editor->indicatorStart(m_indicator, pos);
    const sptr_t end = editor->indicatorEnd(m_indicator, pos);
    if (end <= start || end > static_cast<sptr_t>(std::numeric_limits<int>::max())) {
        return false;
    }

    if (outStart != nullptr) {
        *outStart = start;
    }
    if (outEnd != nullptr) {
        *outEnd = end;
    }
    if (outWord != nullptr) {
        *outWord = QString::fromUtf8(editor->get_text_range(static_cast<int>(start), static_cast<int>(end)));
    }
    return true;
}

QStringList SpellCheckDecorator::suggestionsForWord(const QString &word, int maxCount) const {
    if (m_checker == nullptr || !m_checker->isAvailable()) {
        return {};
    }
    return m_checker->suggestions(word, maxCount);
}

void SpellCheckDecorator::replaceWordRange(sptr_t startPos, sptr_t endPos, const QString &replacement) {
    if (editor == nullptr || startPos < 0 || endPos < startPos || endPos > editor->length()) {
        return;
    }
    editor->beginUndoAction();
    editor->setTargetRange(startPos, endPos);
    const QByteArray utf8 = replacement.toUtf8();
    editor->replaceTarget(utf8.size(), utf8.constData());
    editor->endUndoAction();
    m_timer->start();
}

void SpellCheckDecorator::addWordToDictionary(const QString &word) {
    if (m_checker == nullptr) {
        return;
    }
    if (m_checker->addToPersonalDictionary(word)) {
        recheckVisibleRegionNow();
    }
}

void SpellCheckDecorator::ignoreWord(const QString &word) {
    if (m_checker == nullptr) {
        return;
    }
    if (m_checker->ignoreWord(word)) {
        recheckVisibleRegionNow();
    }
}
