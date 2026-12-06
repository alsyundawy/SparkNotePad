#pragma once
/*
 *
 * This file is part of SparkNotepad.
 *
 * Copyright 2018-2026 Justin Dailey
 * Copyright 2025-2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 * ALSYUNDAWY IT SOLUTION <https://alsyundawy.com>
 *
 * SparkNotepad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Notepad Next is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Notepad Next.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef LUASTATE_H
#define LUASTATE_H

#include <QString>
#include <QStringList>
#include <QtGlobal>
#include <cstddef>
#include <memory>
#include "lua.hpp"

struct lua_State;

class LuaState {
public:
    struct LuaSandboxContext;

    LuaState();
    ~LuaState();

    // Security: CVE-2026-42214 / GHSA-m5fq-c9x5-w54g mitigation:
    // ALWAYS use setVariable() to pass user-controlled data (filenames, extensions,
    // clipboard content, document text) to Lua. NEVER concatenate user data into
    // execute()/executeAndReturn() string arguments. The template overloads below
    // enforce compile-time literal strings to prevent accidental dynamic string injection.
    void setVariable(const char *name, const QString &value) const;
    void setVariable(const char *name, const char *value) const;
    void setVariable(const char *name, bool value) const;

    void executeFile(const QString &fileName) const;
    void clearStack() const;

    // Security sandbox: strips dangerous OS/IO/debug primitives and dynamic loaders
    // to defend against arbitrary code execution (CVE-2026-42214 / GHSA-m5fq-c9x5-w54g).
    // Neutralizes: os.execute, os.exit, os.tmpname, os.remove, os.rename, os.getenv, os.setlocale,
    //              io.popen, io.open, io.lines, io.input, io.output, io.tmpfile,
    //              debug library (debug = nil), package.loadlib, package.loadclib, package.cpath = "".
    // Safe standard libraries (math, string, table, utf8) remain intact for syntax definitions.
    void restrictDangerousApis() const;
    static void restrictDangerousApis(lua_State *state);
    static void resetExecutionBudget(lua_State *state, size_t maxInstructions = 10000000ULL);

    void raiseError(const char *errorMessage = Q_NULLPTR) const;

    lua_State *L = Q_NULLPTR;

    // Require literal char pointers — prevents runtime dynamic string injection at compile time.
    template <size_t N>
    void execute(const char (&statement)[N], bool clear = true) {
        internal_execute(statement, clear);
    }

    // Require literal char pointers — prevents runtime dynamic string injection at compile time.
    template <typename T, size_t N>
    T executeAndReturn(const char (&statement)[N]) {
        return internal_executeAndReturn<T>(statement);
    }

private:
    void internal_execute(const char *statement, bool clear) const;

    template <typename T>
    T internal_executeAndReturn(const char *statement);

    std::unique_ptr<LuaSandboxContext> sandboxCtx;
};

template <>
inline bool LuaState::internal_executeAndReturn<bool>(const char *statement) {
    if (!L) {
        return false;
    }
    internal_execute(statement, false);
    if (lua_gettop(L) < 1 || !lua_isboolean(L, 1)) {
        clearStack();
        return false;
    }

    bool const b = lua_toboolean(L, 1) != 0;
    lua_pop(L, 1);

    return b;
}

template <>
inline QString LuaState::internal_executeAndReturn<QString>(const char *statement) {
    if (!L) {
        return {};
    }
    internal_execute(statement, false);
    if (lua_gettop(L) < 1 || !lua_isstring(L, 1)) {
        clearStack();
        return {};
    }

    QString s = QString::fromUtf8(lua_tostring(L, 1));
    lua_pop(L, 1);

    return s;
}

template <>
inline QStringList LuaState::internal_executeAndReturn<QStringList>(const char *statement) {
    if (!L) {
        return {};
    }
    internal_execute(statement, false);
    if (lua_gettop(L) < 1 || !lua_istable(L, 1)) {
        clearStack();
        return {};
    }

    QStringList list;

    /* table is in the stack at index 't' */
    lua_pushnil(L); /* first key */
    while (lua_next(L, 1) != 0) {
        if (lua_isstring(L, -1)) {
            list << QString::fromUtf8(lua_tostring(L, -1));
        }
        lua_pop(L, 1);
    }
    lua_pop(L, 1);

    return list;
}

#endif  // LUASTATE_H
