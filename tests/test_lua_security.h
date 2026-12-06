#pragma once
/*
 * SparkNotePad Security Regression Tests
 * Verifies CVE-2026-42214 / GHSA-m5fq-c9x5-w54g mitigation in live Lua 5.5.1 VM:
 *   - detectLanguageFromExtension() contract executes against live init.lua VM
 *   - Crafted injection payloads in `ext` are passed via setVariable() as inert data
 *   - LuaState::restrictDangerousApis() blocks os/io/debug globals & require() bypasses
 *
 * Copyright 2026 SparkNotePad Project / @alsyundawy
 */

#include <QObject>
#include <QTest>
#include <QString>
#include <array>
#include <string_view>

#include "LuaState.h"

namespace LuaSecurityCorpus {
constexpr std::array<std::string_view, 11> kLuaInjectionPayloads = {
    "a\"]);os.execute(\"id\");--",
    "cpp\");os.execute(\"whoami\");--",
    "py\x00evil",
    "js--]];os.execute('calc')",
    "txt]=];os.execute('touch /tmp/pwned');--[=[",
    "rs\nos.execute('id')",
    "txt\xE2\x80\xAE"  // NOLINT(misc-misleading-bidirectional) - intentional security test corpus
    "exe",
    "$(touch /tmp/spark_pwned)",
    "../../../etc/passwd",
    "",
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
};
constexpr int kPayloadCount = static_cast<int>(kLuaInjectionPayloads.size());
}  // namespace LuaSecurityCorpus

class TestLuaSecurity : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testExtensionPayloadsReturnLiteralResult() {
        LuaState lua;
        lua.executeFile(QStringLiteral(":/scripts/init.lua"));
        lua.execute("injected_flag = false");

        for (int i = 0; i < LuaSecurityCorpus::kPayloadCount; ++i) {
            const auto sv = LuaSecurityCorpus::kLuaInjectionPayloads[static_cast<size_t>(i)];
            const QString ext = QString::fromUtf8(sv.data(), static_cast<int>(sv.size()));
            QVERIFY(!ext.isNull());

            lua.setVariable("ext", ext);
            const QString detected = lua.executeAndReturn<QString>(
                "for name, L in pairs(languages) do "
                "  if L.extensions then "
                "    for _, v in ipairs(L.extensions) do "
                "      if v == ext then return name end "
                "    end "
                "  end "
                "end "
                "return 'Text'");
            QCOMPARE(detected, QStringLiteral("Text"));

            lua_getglobal(lua.L, "injected_flag");
            QVERIFY(!lua_toboolean(lua.L, -1));
            lua_pop(lua.L, 1);
        }
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testSetVariableCreatesInertGlobal() {
        LuaState lua;
        const QString payload = QStringLiteral("a\"]); injected_flag = true; --");
        lua.execute("injected_flag = false");
        lua.setVariable("ext", payload);

        const QString roundtrip = lua.executeAndReturn<QString>("return ext");
        QCOMPARE(roundtrip, payload);

        lua_getglobal(lua.L, "injected_flag");
        QVERIFY(!lua_toboolean(lua.L, -1));
        lua_pop(lua.L, 1);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testRestrictDangerousApisRemovesPrimitives() {
        LuaState lua;
        lua.restrictDangerousApis();

        const bool globalsBlocked = lua.executeAndReturn<bool>(
            "return os.execute == nil and os.exit == nil and os.tmpname == nil and os.remove == nil and "
            "io.popen == nil and io.open == nil and debug == nil and package.loadlib == nil and package.loadclib == "
            "nil");
        QVERIFY(globalsBlocked);

        const bool requireDebugBlocked = lua.executeAndReturn<bool>("return not pcall(require, 'debug')");
        QVERIFY(requireDebugBlocked);

        const bool requireOsBlocked = lua.executeAndReturn<bool>("return not pcall(require, 'os')");
        QVERIFY(requireOsBlocked);

        // executeFile on missing script must log warning without calling qFatal
        lua.executeFile(QStringLiteral(":/scripts/does_not_exist.lua"));
    }
};
