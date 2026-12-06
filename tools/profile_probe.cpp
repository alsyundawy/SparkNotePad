/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 *
 * Evaluates src/scripts/init.lua and Lua language modules with the embedded Lua 5.5.1 VM
 * and emits deterministic JSON for profile validation (G3).
 */

#include "lua.hpp"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::filesystem::path gLanguagesDir;

std::string jsonEscape(std::string_view input) {
    std::string out;
    out.reserve(input.size() + 8);
    for (const unsigned char uc : input) {
        switch (uc) {
            case '"':
                out += "\\\"";
                break;
            case '\\':
                out += "\\\\";
                break;
            case '\b':
                out += "\\b";
                break;
            case '\f':
                out += "\\f";
                break;
            case '\n':
                out += "\\n";
                break;
            case '\r':
                out += "\\r";
                break;
            case '\t':
                out += "\\t";
                break;
            default:
                if (uc < 0x20U) {
                    char buf[7];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned int>(uc));
                    out += buf;
                } else {
                    out.push_back(static_cast<char>(uc));
                }
                break;
        }
    }
    return out;
}

bool readFileText(const std::filesystem::path &path, std::string &outText) {
    std::ifstream const in(path, std::ios::in | std::ios::binary);
    if (!in.is_open()) {
        return false;
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    outText = ss.str();
    return true;
}

int requireLanguageModule(lua_State *L) {
    const char *modName = luaL_checkstring(L, 1);
    const std::string_view sv(modName);
    if (sv.find("..") != std::string_view::npos || sv.find('/') != std::string_view::npos ||
        sv.find('\\') != std::string_view::npos) {
        lua_pushfstring(L, "\n\tinvalid module name '%s'", modName);
        return 1;
    }

    const std::filesystem::path modPath = gLanguagesDir / (std::string(sv) + ".lua");
    std::string source;
    if (!readFileText(modPath, source)) {
        lua_pushfstring(L, "\n\tno file '%s'", modPath.string().c_str());
        return 1;
    }

    if (luaL_loadbuffer(L, source.data(), source.size(), modPath.string().c_str()) != LUA_OK) {
        return 1;
    }
    return 1;
}

void writeLuaStringField(std::ostream &os, lua_State *L, int tblIdx, const char *key, const char *fallback = "") {
    lua_getfield(L, tblIdx, key);
    const char *val = lua_isstring(L, -1) ? lua_tostring(L, -1) : fallback;
    os << "\"" << jsonEscape(val != nullptr ? val : "") << "\"";
    lua_pop(L, 1);
}

void writeLuaBoolField(std::ostream &os, lua_State *L, int tblIdx, const char *key, bool fallback = false) {
    lua_getfield(L, tblIdx, key);
    const bool val = lua_isboolean(L, -1) ? (lua_toboolean(L, -1) != 0) : fallback;
    os << (val ? "true" : "false");
    lua_pop(L, 1);
}

void writeLuaStringArrayField(std::ostream &os, lua_State *L, int tblIdx, const char *key) {
    lua_getfield(L, tblIdx, key);
    os << "[";
    if (lua_istable(L, -1)) {
        const lua_Integer len = luaL_len(L, -1);
        for (lua_Integer i = 1; i <= len; ++i) {
            lua_geti(L, -1, i);
            const char *val = lua_isstring(L, -1) ? lua_tostring(L, -1) : "";
            if (i > 1) {
                os << ", ";
            }
            os << "\"" << jsonEscape(val != nullptr ? val : "") << "\"";
            lua_pop(L, 1);
        }
    }
    os << "]";
    lua_pop(L, 1);
}

}  // namespace

int main(int argc, const char *const argv[]) {
    try {
        std::filesystem::path initLuaPath;
        for (int i = 1; i < argc; ++i) {
            const std::string_view arg(argv[i]);
            if (arg == "--init" && i + 1 < argc) {
                initLuaPath = argv[++i];
            } else if (arg == "--languages-dir" && i + 1 < argc) {
                gLanguagesDir = argv[++i];
            } else {
                std::cerr << "Usage: profile_probe --init <path/to/init.lua> --languages-dir <path/to/languages>\n";
                return 2;
            }
        }

        if (initLuaPath.empty() || gLanguagesDir.empty()) {
            std::cerr << "Usage: profile_probe --init <path/to/init.lua> --languages-dir <path/to/languages>\n";
            return 2;
        }

        std::string initSource;
        if (!readFileText(initLuaPath, initSource)) {
            std::cerr << "[ERROR] Cannot read init.lua: " << initLuaPath << '\n';
            return 1;
        }

        lua_State *L = luaL_newstate();
        if (L == nullptr) {
            std::cerr << "[ERROR] Failed to allocate Lua state\n";
            return 1;
        }
        luaL_openlibs(L);

        // Replace package.searchers with our language-dir loader matching LuaState.cpp
        lua_getglobal(L, "package");
        lua_createtable(L, 1, 0);
        lua_pushcfunction(L, requireLanguageModule);
        lua_seti(L, -2, 1);
        lua_setfield(L, -2, "searchers");
        lua_pop(L, 1);

        if (luaL_loadbuffer(L, initSource.data(), initSource.size(), initLuaPath.string().c_str()) != LUA_OK ||
            lua_pcall(L, 0, 0, 0) != LUA_OK) {
            std::cerr << "[ERROR] Failed executing init.lua: " << lua_tostring(L, -1) << '\n';
            lua_close(L);
            return 1;
        }

        lua_getglobal(L, "languages");
        if (!lua_istable(L, -1)) {
            std::cerr << "[ERROR] Global 'languages' table missing after executing init.lua\n";
            lua_close(L);
            return 1;
        }
        const int langsIdx = lua_gettop(L);

        std::vector<std::string> displayNames;
        lua_pushnil(L);
        while (lua_next(L, langsIdx) != 0) {
            if (lua_isstring(L, -2)) {
                displayNames.emplace_back(lua_tostring(L, -2));
            }
            lua_pop(L, 1);
        }
        std::sort(displayNames.begin(), displayNames.end());

        std::cout << "{\n  \"count\": " << displayNames.size() << ",\n  \"profiles\": [\n";
        for (std::size_t idx = 0; idx < displayNames.size(); ++idx) {
            const std::string &dname = displayNames[idx];
            lua_getfield(L, langsIdx, dname.c_str());
            const int tblIdx = lua_gettop(L);
            if (!lua_istable(L, tblIdx)) {
                std::cerr << "[ERROR] languages[\"" << dname << "\"] is not a table\n";
                lua_close(L);
                return 1;
            }

            std::cout << "    {\n";
            std::cout << "      \"displayName\": \"" << jsonEscape(dname) << "\",\n";
            std::cout << "      \"lexer\": ";
            writeLuaStringField(std::cout, L, tblIdx, "lexer");
            std::cout << ",\n";
            std::cout << "      \"isAlias\": ";
            writeLuaBoolField(std::cout, L, tblIdx, "isAlias", false);
            std::cout << ",\n";
            std::cout << "      \"noKeywords\": ";
            writeLuaBoolField(std::cout, L, tblIdx, "noKeywords", false);
            std::cout << ",\n";
            std::cout << "      \"noKeywordsReason\": ";
            writeLuaStringField(std::cout, L, tblIdx, "noKeywordsReason");
            std::cout << ",\n";
            std::cout << "      \"substyles\": ";
            writeLuaBoolField(std::cout, L, tblIdx, "substyles", false);
            std::cout << ",\n";
            std::cout << "      \"extensions\": ";
            writeLuaStringArrayField(std::cout, L, tblIdx, "extensions");
            std::cout << ",\n";
            std::cout << "      \"mimeTypes\": ";
            writeLuaStringArrayField(std::cout, L, tblIdx, "mimeTypes");
            std::cout << ",\n";

            lua_getfield(L, tblIdx, "keywords");
            std::cout << "      \"keywords\": {";
            if (lua_istable(L, -1)) {
                const int kwIdx = lua_gettop(L);
                std::vector<lua_Integer> kwKeys;
                lua_pushnil(L);
                while (lua_next(L, kwIdx) != 0) {
                    if (lua_isinteger(L, -2)) {
                        kwKeys.push_back(lua_tointeger(L, -2));
                    }
                    lua_pop(L, 1);
                }
                std::sort(kwKeys.begin(), kwKeys.end());
                for (std::size_t ki = 0; ki < kwKeys.size(); ++ki) {
                    lua_geti(L, kwIdx, kwKeys[ki]);
                    const char *kwVal = lua_isstring(L, -1) ? lua_tostring(L, -1) : "";
                    if (ki > 0) {
                        std::cout << ", ";
                    }
                    std::cout << "\"" << kwKeys[ki]
                              << "\": " << (kwVal != nullptr && kwVal[0] != '\0' ? "true" : "false");
                    lua_pop(L, 1);
                }
            }
            std::cout << "},\n";
            lua_pop(L, 1);

            lua_getfield(L, tblIdx, "styles");
            std::cout << "      \"styles\": {";
            if (lua_istable(L, -1)) {
                const int stIdx = lua_gettop(L);
                std::vector<std::string> styleKeys;
                lua_pushnil(L);
                while (lua_next(L, stIdx) != 0) {
                    if (lua_isstring(L, -2)) {
                        styleKeys.emplace_back(lua_tostring(L, -2));
                    }
                    lua_pop(L, 1);
                }
                std::sort(styleKeys.begin(), styleKeys.end());
                for (std::size_t si = 0; si < styleKeys.size(); ++si) {
                    lua_getfield(L, stIdx, styleKeys[si].c_str());
                    lua_Integer sid = -1;
                    if (lua_istable(L, -1)) {
                        lua_getfield(L, -1, "id");
                        if (lua_isinteger(L, -1)) {
                            sid = lua_tointeger(L, -1);
                        }
                        lua_pop(L, 1);
                    }
                    lua_pop(L, 1);
                    if (si > 0) {
                        std::cout << ", ";
                    }
                    std::cout << "\"" << jsonEscape(styleKeys[si]) << "\": " << sid;
                }
            }
            std::cout << "},\n";
            lua_pop(L, 1);

            lua_getfield(L, tblIdx, "provenance");
            std::cout << "      \"provenance\": ";
            if (lua_istable(L, -1)) {
                const int provIdx = lua_gettop(L);
                std::cout << "{\"source\": ";
                writeLuaStringField(std::cout, L, provIdx, "source");
                std::cout << ", \"license\": ";
                writeLuaStringField(std::cout, L, provIdx, "license");
                std::cout << ", \"version\": ";
                writeLuaStringField(std::cout, L, provIdx, "version");
                std::cout << "}";
            } else {
                std::cout << "null";
            }
            std::cout << "\n";
            lua_pop(L, 1);

            std::cout << "    }" << (idx + 1 < displayNames.size() ? "," : "") << "\n";
            lua_pop(L, 1);
        }
        std::cout << "  ]\n}\n";

        lua_close(L);
        return 0;
    } catch (const std::exception &ex) {
        std::cerr << "[ERROR] Unhandled exception in profile_probe: " << ex.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "[ERROR] Unknown exception in profile_probe\n";
        return 1;
    }
}
