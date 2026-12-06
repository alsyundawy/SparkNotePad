#include "TestLuaSandbox.h"
#include "LuaExtension.h"
#include <QCoreApplication>

void TestLuaSandbox::testOsExecuteBlocked() {
    LuaState lua;
    lua.restrictDangerousApis();

    lua.execute("result = (os.execute == nil)");
    lua_getglobal(lua.L, "result");
    QVERIFY(lua_toboolean(lua.L, -1));
    lua_pop(lua.L, 1);

    lua.execute(
        "result_exit = (os.exit == nil) and (os.tmpname == nil) and (os.remove == nil) and (os.rename == nil) and "
        "(os.getenv == nil)");
    lua_getglobal(lua.L, "result_exit");
    QVERIFY(lua_toboolean(lua.L, -1));
    lua_pop(lua.L, 1);
}

void TestLuaSandbox::testIoBlocked() {
    LuaState lua;
    lua.restrictDangerousApis();

    lua.execute(
        "result_io = (io.popen == nil) and (io.open == nil) and (io.lines == nil) and (io.input == nil) and (io.output "
        "== nil) and (io.tmpfile == nil)");
    lua_getglobal(lua.L, "result_io");
    QVERIFY(lua_toboolean(lua.L, -1));
    lua_pop(lua.L, 1);
}

void TestLuaSandbox::testDebugLibraryBlocked() {
    LuaState lua;
    lua.restrictDangerousApis();

    lua.execute("result_debug = (debug == nil)");
    lua_getglobal(lua.L, "result_debug");
    QVERIFY(lua_toboolean(lua.L, -1));
    lua_pop(lua.L, 1);
}

void TestLuaSandbox::testDynamicLoadlibBlocked() {
    LuaState lua;
    lua.restrictDangerousApis();

    lua.execute("result_pkg = (package.loadlib == nil) and (package.loadclib == nil) and (package.cpath == '')");
    lua_getglobal(lua.L, "result_pkg");
    QVERIFY(lua_toboolean(lua.L, -1));
    lua_pop(lua.L, 1);
}

void TestLuaSandbox::testRequireBypassBlocked() {
    LuaState lua;
    lua.restrictDangerousApis();

    const bool reqDebugBlocked = lua.executeAndReturn<bool>("local ok = pcall(require, 'debug'); return not ok");
    QVERIFY2(reqDebugBlocked, "require('debug') must fail under Lua sandbox");

    const bool reqOsBlocked = lua.executeAndReturn<bool>("local ok = pcall(require, 'os'); return not ok");
    QVERIFY2(reqOsBlocked, "require('os') must fail under Lua sandbox");

    const bool reqIoBlocked = lua.executeAndReturn<bool>("local ok = pcall(require, 'io'); return not ok");
    QVERIFY2(reqIoBlocked, "require('io') must fail under Lua sandbox");

    // Legitimate resource-backed language profiles via require_resource MUST keep working after init.lua
    lua.executeFile(QStringLiteral(":/scripts/init.lua"));
    lua.restrictDangerousApis();
    const bool reqCppOk =
        lua.executeAndReturn<bool>("local ok, mod = pcall(require, 'cpp'); return ok and type(mod) == 'table'");
    QVERIFY2(reqCppOk, "Built-in language module require('cpp') must remain intact");
}

void TestLuaSandbox::testLuaExtensionReInitPreservesSandbox() {
    // LuaExtension::Initialise(lua.L, nullptr) runs in SparkNotePadApplication::init()
    // right after luaState->executeFile(":/scripts/init.lua").
    // Note: keep a scoped non-owning state cleanly closed by LuaExtension or detach before destruction.
    LuaState *heapState = new LuaState();
    heapState->restrictDangerousApis();
    LuaExtension::Initialise(heapState->L, nullptr);

    lua_State *L = heapState->L;
    QVERIFY(LuaExtension::RunString(
        "_test_dbg = (debug == nil); _test_os = (os.execute == nil); _test_io = (io.popen == nil)"));
    lua_getglobal(L, "_test_dbg");
    QVERIFY2(lua_toboolean(L, -1), "debug global must remain nil after LuaExtension::Initialise");
    lua_pop(L, 1);

    lua_getglobal(L, "_test_os");
    QVERIFY2(lua_toboolean(L, -1), "os.execute must remain nil after LuaExtension::Initialise");
    lua_pop(L, 1);

    lua_getglobal(L, "_test_io");
    QVERIFY2(lua_toboolean(L, -1), "io.popen must remain nil after LuaExtension::Initialise");
    lua_pop(L, 1);

    QVERIFY(LuaExtension::RunString("_test_req_dbg = not pcall(require, 'debug')"));
    lua_getglobal(L, "_test_req_dbg");
    QVERIFY2(lua_toboolean(L, -1), "require('debug') must remain blocked after LuaExtension::Initialise");
    lua_pop(L, 1);

    // LuaExtension holds raw luaState pointer; Finalise() closes it cleanly
    LuaExtension::Finalise();
    heapState->L = nullptr;
    delete heapState;
}

void TestLuaSandbox::testExecutionLoopAndMemoryLimitsNonFatal() {
    LuaState lua;

    // Instruction hook must cleanly abort infinite loops without hanging the UI thread
    lua.execute("loop_ok = pcall(function() while true do end end)");
    lua_getglobal(lua.L, "loop_ok");
    QVERIFY2(!lua_toboolean(lua.L, -1), "Infinite Lua loop must terminate cleanly via instruction hook");
    lua_pop(lua.L, 1);

    // Allocation past 32 MiB cap must return LUA_ERRMEM gracefully without calling qFatal
    lua.execute("mem_ok = pcall(function() local t = {}; for i = 1, 200000 do t[i] = string.rep('A', 512) end end)");
    lua_getglobal(lua.L, "mem_ok");
    QVERIFY2(!lua_toboolean(lua.L, -1), "Excessive Lua allocation must fail gracefully inside 32 MiB budget");
    lua_pop(lua.L, 1);
}

void TestLuaSandbox::testSafeStandardLibrariesWork() {
    LuaState lua;
    lua.restrictDangerousApis();

    // math library functions
    lua.execute("math_val = math.sqrt(16)");
    lua_getglobal(lua.L, "math_val");
    QCOMPARE(lua_tonumber(lua.L, -1), 4.0);
    lua_pop(lua.L, 1);

    // string library functions
    lua.execute("str_val = string.upper('sparknotepad')");
    lua_getglobal(lua.L, "str_val");
    QCOMPARE(QString::fromUtf8(lua_tostring(lua.L, -1)), QString("SPARKNOTEPAD"));
    lua_pop(lua.L, 1);

    // table library functions
    lua.execute("tbl = {10, 20, 30}; tbl_len = #tbl");
    lua_getglobal(lua.L, "tbl_len");
    QCOMPARE(lua_tointeger(lua.L, -1), 3);
    lua_pop(lua.L, 1);
}
