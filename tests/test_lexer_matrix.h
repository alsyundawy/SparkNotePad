#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 */

#include <QByteArray>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QObject>
#include <QSet>
#include <QStringList>
#include <QTest>

#include <array>

#include "ILexer.h"
#include "Lexilla.h"
#include "LuaState.h"
#include "ScintillaEdit.h"

class TestLexerMatrix : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testAll139LexillaLexersColouriseWithoutCrash() {
        const int count = GetLexerCount();
        QVERIFY2(count >= 135, qUtf8Printable(QStringLiteral("Unexpected lexer count: %1").arg(count)));

        const QByteArray genericStress =
            "// line comment /* block comment\n"
            "#define TEST 42\n"
            "function demo(x) { return \"str \\\"escaped\\\"\" + 'c' + 0xFF; }\n"
            "<tag attr=\"val\"><!-- comment --></tag>\n"
            "/* unclosed comment\n"
            "\"unclosed string\n" +
            QByteArray(2048, 'x') + "\n";

        ScintillaEdit editor;
        int exercised = 0;
        for (int i = 0; i < count; ++i) {
            std::array<char, 128> nameBuf{};
            GetLexerName(static_cast<unsigned int>(i), nameBuf.data(), static_cast<int>(nameBuf.size()));
            QVERIFY(nameBuf[0] != '\0');

            const Scintilla::ILexer5 *const lexer = CreateLexer(nameBuf.data());
            QVERIFY2(lexer != nullptr, nameBuf.data());

            editor.setILexer(reinterpret_cast<sptr_t>(lexer));
            editor.setText("");
            editor.colourise(0, -1);

            editor.setText(genericStress.constData());
            editor.colourise(0, -1);
            QVERIFY(editor.styleAt(0) >= 0);

            editor.setILexer(0);
            ++exercised;
        }
        QCOMPARE(exercised, count);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testUpstreamLexillaExamplesCorpus() {
#ifdef SNP_SOURCE_DIR
        const QString examplesRoot =
            QStringLiteral(SNP_SOURCE_DIR) + QStringLiteral("/thirdparty/lexilla/test/examples");
#else
        const QString examplesRoot = QStringLiteral("thirdparty/lexilla/test/examples");
#endif
        const QDir rootDir(examplesRoot);
        if (!rootDir.exists()) {
            QSKIP("Upstream Lexilla test/examples directory not present in this checkout.");
        }

        const int count = GetLexerCount();
        QSet<QString> availableLexers;
        for (int i = 0; i < count; ++i) {
            std::array<char, 128> nameBuf{};
            GetLexerName(static_cast<unsigned int>(i), nameBuf.data(), static_cast<int>(nameBuf.size()));
            availableLexers.insert(QString::fromLatin1(nameBuf.data()));
        }

        ScintillaEdit editor;
        int filesTested = 0;
        const QStringList subDirs = rootDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
        for (const QString &dirName : subDirs) {
            QString lexerName = dirName;
            if (dirName == QLatin1String("html")) {
                lexerName = QStringLiteral("hypertext");
            } else if (!availableLexers.contains(lexerName)) {
                continue;
            }

            QDirIterator it(rootDir.filePath(dirName), QDir::Files, QDirIterator::Subdirectories);
            while (it.hasNext()) {
                const QString filePath = it.next();
                if (filePath.endsWith(QLatin1String(".styled")) || filePath.endsWith(QLatin1String(".folded"))) {
                    continue;
                }
                QFile f(filePath);
                if (!f.open(QIODevice::ReadOnly) || f.size() > 262144) {
                    continue;
                }
                const QByteArray content = f.readAll();
                const Scintilla::ILexer5 *const lexer = CreateLexer(lexerName.toLatin1().constData());
                QVERIFY2(lexer != nullptr, qUtf8Printable(lexerName));
                editor.setILexer(reinterpret_cast<sptr_t>(lexer));
                editor.setText(content.constData());
                editor.colourise(0, -1);
                editor.setILexer(0);
                ++filesTested;
            }
        }
        QVERIFY2(filesTested >= 40,
                 qUtf8Printable(QStringLiteral("Only %1 example fixtures exercised").arg(filesTested)));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testAll181LuaProfilesInstantiateCleanly() {
        LuaState state;
        state.executeFile(QStringLiteral(":/scripts/init.lua"));
        const QStringList profileNames = state.executeAndReturn<QStringList>(
            "local list = {}; for k, _ in pairs(languages) do list[#list + 1] = k end; table.sort(list); return list");
        QVERIFY(profileNames.size() >= 180);

        ScintillaEdit editor;
        for (const QString &name : profileNames) {
            state.setVariable("targetLangName", name);
            const QString lexerName = state.executeAndReturn<QString>(
                "return tostring((languages[targetLangName] and languages[targetLangName].lexer) or '')");
            QVERIFY2(!lexerName.isEmpty(), qUtf8Printable(name));
            const Scintilla::ILexer5 *const lexer = CreateLexer(lexerName.toLatin1().constData());
            QVERIFY2(lexer != nullptr, qUtf8Printable(name + QStringLiteral(" -> ") + lexerName));
            editor.setILexer(reinterpret_cast<sptr_t>(lexer));
            editor.setText("int x = 1; /* edge \xff bytes */");
            editor.colourise(0, -1);
            editor.setILexer(0);
        }
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testLexModulaMalformedUtf8NoInfiniteLoop() {
        const Scintilla::ILexer5 *const lexer = CreateLexer("modula");
        QVERIFY(lexer != nullptr);

        ScintillaEdit editor;
        editor.setCodePage(SC_CP_UTF8);
        editor.setILexer(reinterpret_cast<sptr_t>(lexer));
        editor.clearAll();
        const QByteArray fuzzRepro("\x01\x36\x00\xe0\x01\x41", 6);
        editor.appendText(fuzzRepro.size(), fuzzRepro.constData());
        editor.colourise(0, -1);
        QVERIFY(editor.styleAt(0) >= 0);

        editor.setILexer(0);
    }
};
