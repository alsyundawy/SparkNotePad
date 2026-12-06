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

#include "LuaState.h"
#include "lua.hpp"
#include "sparknotepad/version.h"

#include <QFile>

#include <cstdlib>
#include <sstream>
#include <string>

struct LuaState::LuaSandboxContext {
    size_t usedBytes = 0;
    size_t maxBytes = 32ULL * 1024ULL * 1024ULL;
    size_t instructionCount = 0;
    size_t maxInstructions = 10000000ULL;
};

namespace {
constexpr int kHookInstructionStep = 10000;
constexpr size_t kDefaultScriptInstructions = 10000000ULL;

void *sandboxAlloc(void *ud, void *ptr, size_t osize, size_t nsize) {
    auto *ctx = static_cast<LuaState::LuaSandboxContext *>(ud);
    const size_t oldBytes = (ptr == nullptr) ? 0U : osize;

    if (nsize == 0) {
        if (ctx) {
            ctx->usedBytes = (ctx->usedBytes >= oldBytes) ? (ctx->usedBytes - oldBytes) : 0U;
        }
        std::free(ptr);
        return nullptr;
    }

    if (ctx && nsize > oldBytes) {
        const size_t delta = nsize - oldBytes;
        if (ctx->usedBytes > ctx->maxBytes || delta > ctx->maxBytes - ctx->usedBytes) {
            return nullptr;
        }
    }

    void *newPtr = ptr ? std::realloc(ptr, nsize) : std::malloc(nsize);
    if (newPtr && ctx) {
        if (nsize >= oldBytes) {
            ctx->usedBytes += (nsize - oldBytes);
        } else {
            const size_t shrink = oldBytes - nsize;
            ctx->usedBytes = (ctx->usedBytes >= shrink) ? (ctx->usedBytes - shrink) : 0U;
        }
    }
    return newPtr;
}

void executionLimitHook(lua_State *state, lua_Debug * /*ar*/) {
    void *ud = nullptr;
    if (lua_getallocf(state, &ud) != sandboxAlloc || !ud) {
        return;
    }
    auto *ctx = static_cast<LuaState::LuaSandboxContext *>(ud);
    if (ctx->maxInstructions == 0) {
        return;
    }
    ctx->instructionCount += kHookInstructionStep;
    if (ctx->instructionCount > ctx->maxInstructions) {
        luaL_error(state, "Lua execution instruction limit exceeded (%zu)", ctx->maxInstructions);
    }
}

int sandboxPanic(lua_State *state) {
    const char *msg = (state && lua_isstring(state, -1)) ? lua_tostring(state, -1) : "unknown Lua panic";
    qWarning("Lua PANIC intercepted safely: %s", msg ? msg : "unknown");
    return 0;
}

int require_resource(lua_State *L) {
    const char *modName = luaL_checkstring(L, 1);

    QString const module_file = QStringLiteral(":/languages/%1.lua").arg(QString::fromUtf8(modName));
    QFile f(module_file);

    lua_pop(L, 1);

    if (f.exists() && f.open(QFile::ReadOnly)) {
        const QByteArray bytes = f.readAll();
        luaL_loadbuffer(L, bytes.constData(), static_cast<size_t>(bytes.size()), module_file.toUtf8().constData());
        f.close();
    } else {
        lua_pushfstring(L, "\n\tno resource module '%s'", module_file.toUtf8().constData());
    }

    return 1;
}

void executeLiteralScript(lua_State *state, const char *statement, bool clear) {
    if (!state || !statement) {
        return;
    }

    LuaState::resetExecutionBudget(state, kDefaultScriptInstructions);
    const int stacktop = lua_gettop(state);
    int status = luaL_loadstring(state, statement);

    if (status == LUA_OK) {
        status = lua_pcall(state, 0, LUA_MULTRET, 0);
    }

    if (status == LUA_ERRSYNTAX) {
        qWarning("LUA_ERRSYNTAX: %s", lua_isstring(state, -1) ? lua_tostring(state, -1) : statement);
    } else if (status == LUA_ERRMEM) {
        qWarning("LUA_ERRMEM: Lua sandbox memory budget exceeded");
    } else if (status != LUA_OK) {
        qWarning("Lua execution error: %s", lua_isstring(state, -1) ? lua_tostring(state, -1) : "unknown error");
    }

    if (clear) {
        lua_settop(state, stacktop);
    }
}
}  // namespace

std::string dumpLuaState(lua_State *L) {
    if (!L) {
        return {};
    }
    std::stringstream ostr;
    const int top = lua_gettop(L);
    ostr << "top=" << top << ":\n";
    for (int i = 1; i <= top; ++i) {
        int const t = lua_type(L, i);
        switch (t) {
            case LUA_TSTRING:
                ostr << "  " << i << ": '" << lua_tostring(L, i) << "'\n";
                break;
            case LUA_TBOOLEAN:
                ostr << "  " << i << ": " << (lua_toboolean(L, i) ? "true" : "false") << "\n";
                break;
            case LUA_TNUMBER:
                ostr << "  " << i << ": " << lua_tonumber(L, i) << "\n";
                break;
            default:
                ostr << "  " << i << ": TYPE=" << lua_typename(L, t) << "\n";
                break;
        }
    }
    return ostr.str();
}

LuaState::LuaState() : sandboxCtx(std::make_unique<LuaSandboxContext>()) {
    qInfo(Q_FUNC_INFO);

    L = lua_newstate(sandboxAlloc, sandboxCtx.get(), luaL_makeseed(nullptr));
    if (!L) {
        qWarning("Failed to allocate sandboxed Lua 5.5.1 state");
        return;
    }

    lua_atpanic(L, sandboxPanic);
    lua_sethook(L, executionLimitHook, LUA_MASKCOUNT, kHookInstructionStep);
    luaL_openlibs(L);

    // Replace package.searchers cleanly so require() can ONLY resolve built-in :/languages/*.lua QRC modules
    lua_getglobal(L, "package");
    if (lua_istable(L, -1)) {
        lua_newtable(L);
        lua_pushcfunction(L, require_resource);
        lua_rawseti(L, -2, 1);
        lua_setfield(L, -2, "searchers");
    }
    lua_pop(L, 1);

    // Enforce strict sandbox baseline immediately upon initialization
    restrictDangerousApis();

    // Expose read-only SparkNotePad runtime & engine version table to Lua profiles/macros.
    lua_newtable(L);  // backing table
    lua_pushliteral(L, APP_VERSION);
    lua_setfield(L, -2, "VERSION");
    lua_pushliteral(L, SNP_SCINTILLA_VERSION);
    lua_setfield(L, -2, "SCINTILLA_VERSION");
    lua_pushliteral(L, SNP_LEXILLA_VERSION);
    lua_setfield(L, -2, "LEXILLA_VERSION");
    lua_pushliteral(L, SNP_LUA_VERSION);
    lua_setfield(L, -2, "LUA_VERSION");
    lua_pushliteral(L, SNP_GIT_COMMIT);
    lua_setfield(L, -2, "GIT_COMMIT");
    lua_pushliteral(L, SNP_BUILD_NUMBER);
    lua_setfield(L, -2, "BUILD_NUMBER");

    lua_newtable(L);  // proxy table visible as global `sparknotepad`
    lua_newtable(L);  // metatable
    lua_pushvalue(L, -3);
    lua_setfield(L, -2, "__index");
    lua_pushcfunction(L, [](lua_State *state) -> int {
        return luaL_error(state, "attempt to modify read-only sparknotepad metadata");
    });
    lua_setfield(L, -2, "__newindex");
    lua_pushboolean(L, 0);
    lua_setfield(L, -2, "__metatable");
    lua_setmetatable(L, -2);
    lua_setglobal(L, "sparknotepad");
    lua_pop(L, 1);  // pop backing table
}

LuaState::~LuaState() {
    if (L) {
        lua_close(L);
        L = Q_NULLPTR;
    }
    sandboxCtx.reset();
}

// Security: CVE-2026-42214 / GHSA-m5fq-c9x5-w54g mitigation.
// setVariable() is the ONLY safe way to pass user-controlled data (filenames, file extensions,
// paths, clipboard, document contents) into the Lua environment. It pushes the value as an
// inert opaque Lua string via the C stack — it is NEVER interpolated into code.
void LuaState::setVariable(const char *name, const QString &value) const {
    const QByteArray utf8 = value.toUtf8();
    if (!L || !name) {
        return;
    }
    lua_pushlstring(L, utf8.constData(), static_cast<size_t>(utf8.size()));
    lua_setglobal(L, name);
}

void LuaState::setVariable(const char *name, const char *value) const {
    if (!L || !name) {
        return;
    }
    lua_pushstring(L, value ? value : "");
    lua_setglobal(L, name);
}

void LuaState::setVariable(const char *name, bool value) const {
    if (!L || !name) {
        return;
    }
    lua_pushboolean(L, value ? 1 : 0);
    lua_setglobal(L, name);
}

void LuaState::internal_execute(const char *statement, bool clear) const {
    executeLiteralScript(L, statement, clear);
}

void LuaState::executeFile(const QString &fileName) const {
    if (!L) {
        return;
    }
    QFile ff(fileName);

    if (!ff.open(QFile::ReadOnly)) {
        qWarning("Cannot execute Lua file: %s", qUtf8Printable(fileName));
        return;
    }

    const QByteArray content = ff.readAll();
    ff.close();
    executeLiteralScript(L, content.constData(), true);
}

void LuaState::clearStack() const {
    if (L) {
        lua_settop(L, 0);
    }
}

void LuaState::resetExecutionBudget(lua_State *state, size_t maxInstructions) {
    if (!state) {
        return;
    }
    void *ud = nullptr;
    if (lua_getallocf(state, &ud) == sandboxAlloc && ud) {
        auto *ctx = static_cast<LuaSandboxContext *>(ud);
        ctx->instructionCount = 0;
        ctx->maxInstructions = maxInstructions;
    }
}

void LuaState::restrictDangerousApis() const {
    restrictDangerousApis(L);
}

void LuaState::restrictDangerousApis(lua_State *state) {
    if (!state) {
        return;
    }

    // Security sandbox: exhaustively neutralizes dangerous OS, IO, debugging,
    // package.loaded/preload caches, and dynamic loaders across all entrypoints.
    // Mitigates CVE-2026-42214 / GHSA-m5fq-c9x5-w54g and prevents require("debug") bypass.
    static const char *sandboxScript =
        "if os then\n"
        "  os.execute   = nil\n"
        "  os.exit      = nil\n"
        "  os.tmpname   = nil\n"
        "  os.remove    = nil\n"
        "  os.rename    = nil\n"
        "  os.getenv    = nil\n"
        "  os.setlocale = nil\n"
        "end\n"
        "if io then\n"
        "  io.popen     = nil\n"
        "  io.open      = nil\n"
        "  io.lines     = nil\n"
        "  io.input     = nil\n"
        "  io.output    = nil\n"
        "  io.tmpfile   = nil\n"
        "  io.close     = nil\n"
        "  io.flush     = nil\n"
        "  io.read      = nil\n"
        "  io.type      = nil\n"
        "  io.write     = nil\n"
        "end\n"
        "debug = nil\n"
        "if package then\n"
        "  package.loadlib  = nil\n"
        "  package.loadclib = nil\n"
        "  package.cpath    = \"\"\n"
        "  package.path     = \"\"\n"
        "  if package.loaded then\n"
        "    package.loaded.debug = nil\n"
        "    package.loaded.os    = nil\n"
        "    package.loaded.io    = nil\n"
        "  end\n"
        "  if package.preload then\n"
        "    package.preload.debug   = nil\n"
        "    package.preload.os      = nil\n"
        "    package.preload.io      = nil\n"
        "    package.preload.package = nil\n"
        "  end\n"
        "  if package.searchers then\n"
        "    for i = #package.searchers, 2, -1 do\n"
        "      package.searchers[i] = nil\n"
        "    end\n"
        "  end\n"
        "end\n";
    executeLiteralScript(state, sandboxScript, true);
}

void LuaState::raiseError(const char *errorMessage) const {
    if (!L) {
        return;
    }
    luaL_where(L, 1);
    if (errorMessage) {
        lua_pushstring(L, errorMessage);
    } else {
        lua_insert(L, -2);
    }

    lua_concat(L, 2);
    lua_error(L);
}
