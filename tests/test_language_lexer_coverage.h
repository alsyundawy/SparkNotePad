#pragma once
/*
 * This file is part of SparkNotePad.
 *
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 */

#include <QDir>
#include <QFile>
#include <QObject>
#include <QSet>
#include <QTest>
#include "ILexer.h"
#include "Lexilla.h"
#include "LuaState.h"

class TestLanguageLexerCoverage : public QObject {
    Q_OBJECT

private slots:
    void testLexerFilesCountAtLeast125() const {
        const QDir dir(QStringLiteral(":/languages"));
        QStringList entries;
        if (dir.exists()) {
            entries = dir.entryList({QStringLiteral("*.lua")}, QDir::Files);
        }
        QVERIFY2(entries.size() >= 125,
                 qPrintable(QStringLiteral("Found %1 languages in QRC, expected >= 125").arg(entries.size())));
    }

    void testModernLanguagesPresent() const {
        const QDir qrcDir(QStringLiteral(":/languages"));
        const QStringList required = {
            QStringLiteral("zig.lua"),      QStringLiteral("rust.lua"),       QStringLiteral("go.lua"),
            QStringLiteral("swift.lua"),    QStringLiteral("typescript.lua"), QStringLiteral("crystal.lua"),
            QStringLiteral("cangjie.lua"),  QStringLiteral("llvm.lua"),       QStringLiteral("json5.lua"),
            QStringLiteral("markdown.lua"), QStringLiteral("toml.lua"),       QStringLiteral("yaml.lua")};

        for (const auto &req : required) {
            QVERIFY2(qrcDir.exists(req),
                     qPrintable(QStringLiteral("Missing required language definition in QRC: %1").arg(req)));
        }
    }

    void testLuaStateLoadsLanguagesAndValidatesCreateLexer() const {
        const LuaState state;
        state.executeFile(QStringLiteral(":/scripts/init.lua"));

        lua_State *const L = state.L;
        QVERIFY(L != nullptr);

        lua_getglobal(L, "languages");
        QVERIFY(lua_istable(L, -1));

        int totalCount = 0;
        QSet<QString> distinctLexers;
        lua_pushnil(L);
        while (lua_next(L, -2) != 0) {
            totalCount++;
            if (lua_istable(L, -1)) {
                lua_getfield(L, -1, "lexer");
                if (lua_isstring(L, -1)) {
                    const QString lexerName = QString::fromUtf8(lua_tostring(L, -1));
                    auto *lx = CreateLexer(lexerName.toLatin1().constData());
                    QVERIFY2(lx != nullptr, qPrintable(QStringLiteral("CreateLexer failed for '%1'").arg(lexerName)));
                    lx->Release();
                    distinctLexers.insert(lexerName);
                }
                lua_pop(L, 1);
            }
            lua_pop(L, 1);
        }
        lua_pop(L, 1);

        QVERIFY2(totalCount >= 125,
                 qPrintable(QStringLiteral("Loaded %1 languages in Lua table, expected >= 125").arg(totalCount)));
        QVERIFY2(
            distinctLexers.size() >= 125,
            qPrintable(
                QStringLiteral("Distinct non-null Lexilla lexers=%1, expected >= 125").arg(distinctLexers.size())));
    }
};
