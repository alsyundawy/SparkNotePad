#pragma once
/*
 * SparkNotePad Hybrid Native Spell Checker Unit Tests (SNP-160-02)
 */

#include <QDir>
#include <QFile>
#include <QObject>
#include <QRegularExpression>
#include <QSet>
#include <QTemporaryDir>
#include <QTest>
#include <memory>

#include "ScintillaNext.h"
#include "features/spell/HunspellRuntimeChecker.h"
#include "features/spell/ISpellChecker.h"
#include "features/spell/NullSpellChecker.h"
#include "features/spell/SpellCheckDecorator.h"
#include "features/spell/SpellCheckerFactory.h"

namespace {
class FakeSpellChecker final : public ISpellChecker {
public:
    bool isAvailable() const override { return true; }
    QString backendName() const override { return QStringLiteral("FakeTestSpellChecker"); }

    bool isCorrect(const QString &word) const override {
        if (m_personalWords.contains(word) || m_ignoredWords.contains(word)) {
            return true;
        }
        return word != QStringLiteral("wroong") && word != QStringLiteral("speling");
    }

    QStringList suggestions(const QString &word, int maxSuggestions = 6) const override {
        Q_UNUSED(maxSuggestions);
        if (word == QStringLiteral("wroong")) {
            return {QStringLiteral("wrong"), QStringLiteral("wrung")};
        }
        if (word == QStringLiteral("speling")) {
            return {QStringLiteral("spelling")};
        }
        return {};
    }

    bool addToPersonalDictionary(const QString &word) override {
        m_personalWords.insert(word);
        return true;
    }

    bool ignoreWord(const QString &word) override {
        m_ignoredWords.insert(word);
        return true;
    }

private:
    QSet<QString> m_personalWords;
    QSet<QString> m_ignoredWords;
};
}  // namespace

class TestSpellChecker : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testNullSpellCheckerFallbackAndMissingHunspell() {
        NullSpellChecker nullChecker;
        QVERIFY(!nullChecker.isAvailable());
        QVERIFY(nullChecker.isCorrect(QStringLiteral("totallymisspelledxyz")));
        QVERIFY(nullChecker.suggestions(QStringLiteral("totallymisspelledxyz")).isEmpty());
        QVERIFY(!nullChecker.addToPersonalDictionary(QStringLiteral("custom")));
        QVERIFY(!nullChecker.ignoreWord(QStringLiteral("ignored")));

        const QTemporaryDir emptyDir;
        QVERIFY(emptyDir.isValid());
        const auto missingPair =
            HunspellRuntimeChecker::resolveDictionaryPair({QStringLiteral("en_US")}, {emptyDir.path()});
        QVERIFY(missingPair.first.isEmpty());
        QVERIFY(missingPair.second.isEmpty());

        HunspellRuntimeChecker runtimeChecker({QStringLiteral("nonexistent_hunspell_lib_xyz")}, {emptyDir.path()},
                                              emptyDir.filePath(QStringLiteral("personal.dic")));
        QVERIFY(!runtimeChecker.isAvailable());
        QVERIFY(runtimeChecker.isCorrect(QStringLiteral("wroong")));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testHunspellDictionaryDiscoveryAndPersonalDict() {
        const QTemporaryDir rootDir;
        QVERIFY(rootDir.isValid());
        const QString dirA = rootDir.filePath(QStringLiteral("dirA"));
        const QString dirB = rootDir.filePath(QStringLiteral("dirB"));
        QVERIFY(QDir().mkpath(dirA));
        QVERIFY(QDir().mkpath(dirB));

        // Unpaired .dic without .aff must be skipped
        {
            QFile orphanDic(dirA + QStringLiteral("/en_US.dic"));
            QVERIFY(orphanDic.open(QIODevice::WriteOnly));
            orphanDic.write("1\nhello\n");
        }
        // Valid pair in second dir (FreeBSD-like /usr/local/share/hunspell)
        {
            QFile aff(dirB + QStringLiteral("/en_US.aff"));
            QFile dic(dirB + QStringLiteral("/en_US.dic"));
            QVERIFY(aff.open(QIODevice::WriteOnly));
            QVERIFY(dic.open(QIODevice::WriteOnly));
            aff.write("SET UTF-8\n");
            dic.write("1\nhello\n");
        }

        const auto resolved = HunspellRuntimeChecker::resolveDictionaryPair({QStringLiteral("en_US")}, {dirA, dirB});
        QCOMPARE(resolved.first, dirB + QStringLiteral("/en_US.aff"));
        QCOMPARE(resolved.second, dirB + QStringLiteral("/en_US.dic"));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testViewportRangeBoundsAndDistinctIndicatorSlot() {
        const auto topRange = SpellCheckDecorator::computeViewportLineRange(10, 40, 2000, 150);
        QCOMPARE(topRange.first, static_cast<sptr_t>(0));
        QCOMPARE(topRange.second, static_cast<sptr_t>(200));

        const auto midRange = SpellCheckDecorator::computeViewportLineRange(500, 40, 2000, 150);
        QCOMPARE(midRange.first, static_cast<sptr_t>(350));
        QCOMPARE(midRange.second, static_cast<sptr_t>(690));

        const auto tailRange = SpellCheckDecorator::computeViewportLineRange(1980, 40, 2000, 150);
        QCOMPARE(tailRange.first, static_cast<sptr_t>(1830));
        QCOMPARE(tailRange.second, static_cast<sptr_t>(1999));

        auto editor = std::make_unique<ScintillaNext>(QStringLiteral("spell_test.txt"));
        const int findMarkInd = editor->allocateIndicator(QStringLiteral("find_mark_highlight"));
        const int urlInd = editor->allocateIndicator(QStringLiteral("url_finder"));
        const int smartInd = editor->allocateIndicator(QStringLiteral("smart_highlighter"));
        const int spellInd = editor->allocateIndicator(QStringLiteral("spell_checker"));
        QVERIFY(spellInd != findMarkInd);
        QVERIFY(spellInd != urlInd);
        QVERIFY(spellInd != smartInd);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testDecoratorMarksMisspelledWordAndContextFixUpdatesEditor() {
        auto editor = std::make_unique<ScintillaNext>(QStringLiteral("prose.txt"));
        editor->setText("hello wroong world\n");

        FakeSpellChecker fake;
        auto *decorator = new SpellCheckDecorator(editor.get(), &fake, false);
        decorator->setEnabled(true);
        decorator->recheckVisibleRegionNow();

        const int wroongPos = 7;
        const int helloPos = 1;
        QString detectedWord;
        sptr_t wordStart = -1;
        sptr_t wordEnd = -1;
        QVERIFY(decorator->misspelledWordAt(wroongPos, &detectedWord, &wordStart, &wordEnd));
        QCOMPARE(detectedWord, QStringLiteral("wroong"));
        QCOMPARE(wordStart, static_cast<sptr_t>(6));
        QCOMPARE(wordEnd, static_cast<sptr_t>(12));
        QVERIFY(!decorator->misspelledWordAt(helloPos, nullptr, nullptr, nullptr));

        // Applying suggestion updates buffer and removes squiggle
        decorator->replaceWordRange(wordStart, wordEnd, QStringLiteral("wrong"));
        decorator->recheckVisibleRegionNow();
        QCOMPARE(editor->getText(), QByteArray("hello wrong world\n"));
        QVERIFY(!decorator->misspelledWordAt(wroongPos, nullptr, nullptr, nullptr));

        // Disabling decorator clears indicators cleanly
        editor->setText("hello speling\n");
        decorator->recheckVisibleRegionNow();
        QVERIFY(decorator->misspelledWordAt(7, nullptr, nullptr, nullptr));
        decorator->setEnabled(false);
        QVERIFY(!decorator->misspelledWordAt(7, nullptr, nullptr, nullptr));

        // Verify exact UTF-8 byte-offset squiggle placement past multibyte characters
        decorator->setEnabled(true);
        editor->setText("Halo \xE2\x82\xAC wroong!\n");
        decorator->recheckVisibleRegionNow();
        sptr_t mbStart = -1;
        sptr_t mbEnd = -1;
        QString mbWord;
        // "Halo "(5) + "€"(3) + " "(1) = byte offset 9
        QVERIFY(decorator->misspelledWordAt(10, &mbWord, &mbStart, &mbEnd));
        QCOMPARE(mbWord, QStringLiteral("wroong"));
        QCOMPARE(mbStart, static_cast<sptr_t>(9));
        QCOMPARE(mbEnd, static_cast<sptr_t>(15));

        // Invalid UTF-8 bytes on one line must not shift squiggles; subsequent valid UTF-8 line remains accurate
        editor->setText("Halo \xFF\xFE wroong!\nSecond wroong\n");
        decorator->recheckVisibleRegionNow();
        QVERIFY(!decorator->misspelledWordAt(9, nullptr, nullptr, nullptr));
        const QByteArray line0 = QByteArrayLiteral("Halo \xFF\xFE wroong!\n");
        sptr_t nextLineStart = -1;
        sptr_t nextLineEnd = -1;
        QString nextLineWord;
        QVERIFY(decorator->misspelledWordAt(line0.size() + 8, &nextLineWord, &nextLineStart, &nextLineEnd));
        QCOMPARE(nextLineWord, QStringLiteral("wroong"));
        QCOMPARE(nextLineStart, static_cast<sptr_t>(line0.size() + 7));
        QCOMPARE(nextLineEnd, static_cast<sptr_t>(line0.size() + 13));
    }

#ifdef Q_OS_MACOS
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testMacNativeSpellCheckerSmoke() {
        auto checker = createPlatformSpellChecker();
        QVERIFY(checker != nullptr);
        QVERIFY(checker->isAvailable());
        QVERIFY(checker->isCorrect(QStringLiteral("documentation")));
        QVERIFY(!checker->isCorrect(QStringLiteral("spelingerrorxyz")));
    }
#endif
};
