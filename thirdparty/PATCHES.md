# Third-Party Dependency Provenance & Local Patch Inventory

This document records every vendored or pinned third-party component in `thirdparty/`, its primary upstream origin, verified license text, and all SparkNotePad-owned wrappers or patches (`G0` / `G11`).

## 1. Vendored Dependencies

| Component | Version | Upstream Archive / Origin | Verified SHA-256 (Archive) | License (Verified in Tree) |
| --- | --- | --- | --- | --- |
| Scintilla | `5.7.0` | `https://www.scintilla.org/scintilla570.tgz` | `cc9a20bb7ce9fdd8f4ef32a7ba69fa252fcab47f80a149acaa4f5dd597ea1d01` | HPND / MIT-style (`thirdparty/scintilla/License.txt`, Neil Hodgson 1998–2021) |
| Lexilla | `5.6.0` | `https://www.scintilla.org/lexilla560.tgz` | `25a093ead6b57eb0babbc0b6726e2b6919b1449441a86c476184ee1d24ecd730` | HPND / MIT-style (`thirdparty/lexilla/License.txt`, Neil Hodgson 1998–2021) |
| Lua | `5.5.1` | `https://www.lua.org/ftp/lua-5.5.1.tar.gz` | `1c4b4068d67061f2a2231ad2b5422e77acea1487ea9890f6320af614f4373dce` | MIT (`thirdparty/lua/src/lua.h`, PUC-Rio 1994–2026) |
| simdutf | `8.2.0` | `https://github.com/simdutf/simdutf/archive/refs/tags/v8.2.0.tar.gz` | `033a91b1d7d1cb818c1eff49e61faaa1b64a3a530d59ef9efef0195e56bda8b1` | MIT / Apache-2.0 (`thirdparty/simdutf/LICENSE-MIT`, `LICENSE-APACHE`) |
| uchardet | Vendored | Freedesktop `uchardet` | Vendored tree | MPL 1.1 (`thirdparty/uchardet/COPYING`), hidden ELF/Mach-O symbol visibility |

## 2. Local Patches & Build Wrappers

### 2.1 Scintilla (`thirdparty/scintilla/`)

- **Added:** `thirdparty/scintilla/CMakeLists.txt` — builds static library `scintilla` (`SCINTILLA_QT=1`, `MAKING_LIBRARY=1`, `SCI_LEXER=1`, `NDEBUG=1` in Release) matching upstream `qt/ScintillaEditBase/ScintillaEditBase.pro` and `qt/ScintillaEdit/ScintillaEdit.pro` sources/defines.
- **Generated Qt Wrapper:** `thirdparty/scintilla/qt/ScintillaEdit/ScintillaEdit.cpp` and `ScintillaEdit.h` generated directly from pinned `include/Scintilla.iface` via `qt/ScintillaEdit/WidgetGen.py`.
- **Core C++ Source Patches:** None.

### 2.2 Lexilla (`thirdparty/lexilla/`)

- **Added:** `thirdparty/lexilla/CMakeLists.txt` — builds static library `lexilla` (`LEXILLA_NO_EXPORT`) compiling `src/Lexilla.cxx`, `access/LexillaAccess.cxx`, `lexlib/*.cxx`, and `lexers/*.cxx` (`125` lexer implementation files exposing `140` `LexerModule` definitions).
- **Core C++ Source Patches:**
  1. `lexers/LexDMIS.cxx`: Replaced redundant self-overlapping `strncpy(tmpStr, this->UpperCase(tmpStr), MAX_STR_LEN - 1)` in `LexerDMIS::Lex()` with `this->UpperCase(tmpStr)` (since `UpperCase()` already mutates `tmpStr` in place, mirroring line 333 in `LexerDMIS::Fold()`); eliminates ASan `strncpy-param-overlap` undefined behavior caught during `G8` verification.
  2. `lexers/LexMagik.cxx`: Fixed infinite loop in `ColouriseMagikDoc()` when a `#` comment sits on the final line without a trailing newline (`sc.atLineEnd == true` at `#` skipped `for(; sc.More() && !(sc.atLineEnd); sc.Forward())` and jumped back via `goto repeat` indefinitely). Advancing `sc.Forward()` unconditionally on `#` and breaking when `!sc.More()` at `repeat:` eliminates the CWE-835 hang caught by `G9` libFuzzer (`0x45 0x5f 0x00 0x23`).
  3. `lexers/LexModula.cxx`: Prevented `sc.Forward(0)` infinite loop (`CWE-835`) in `ColouriseModulaDoc()` when multi-byte/non-ASCII sequences decode `sc.ch` to an ASCII letter while `sc.GetRelative(0)` returns a non-ASCII raw byte (`kl == 0`, caught by `G9` libFuzzer `0xd7 0x01 0x36 0x00 0xe0 0x01 0x41`); clamped `sc.Forward(kl > 0 ? kl : 1)` across identifier/keyword/pragma advancement paths.
  4. `lexers/LexErlang.cxx`: Guarded `radix_digits` base-10 accumulation in `NUMERAL_START` with `if (radix_digits <= 36)` before multiplying by `10` and adding `sc.ch - '0'`; eliminates signed integer overflow (`CWE-190`, `222222222 * 10`) caught under libFuzzer UBSan while preserving exact handling for valid Erlang radices `2..36`.

### 2.3 Lua (`thirdparty/lua/`)

- **Added:** `thirdparty/lua/CMakeLists.txt` — builds embedded static library `lua` without standalone CLI entrypoints (`lua.c`, `luac.c`, `Makefile`), defining `LUA_PATH_DEFAULT=""`, `LUA_CPATH_DEFAULT=""`, `LUA_COMPAT_5_3`, with hidden symbol visibility (`CXX_VISIBILITY_PRESET hidden`, `C_VISIBILITY_PRESET hidden`, `VISIBILITY_INLINES_HIDDEN ON`) configured in `thirdparty/CMakeLists.txt`.
- **Official Upstream Lua 5.5.1 Bugfix Patches Applied (`lua.org/bugs.html` #1–#4):**
  1. `lobject.c` + `lgc.c`: Guard `luaO_applyparam` / generational major collector negative `addedbytes` UBSan shift (`#5.5.1-1`, upstream commit `0b29f408433e92953cc72b1d3e06c7ac8139e439`).
  2. `lvm.c`: Fix numeric `for` loop handling with `NaN` limits (`#5.5.1-2`, upstream commit `e8533201cd2448d668c9b64758fc44205544b27f`).
  3. `lcode.c`: Prevent incorrect folding of `(-0.0 - 0)` (`#5.5.1-3`, upstream commit `b35736b9d71182bae67492af2a387b3f6e89fd05`).
  4. `lcorolib.c` + `lstate.c`: Protected-mode `lua_closethread` / `coroutine.close` error propagation (`#5.5.1-4`, upstream commit `15b2a78106f85a3f8ef2efe5683148d9dad84b33`).
- **Security Sandbox Enforcement (`src/LuaState.cpp`):** Strips `os`, `io`, `package`, `debug`, `loadfile`, `dofile` and filesystem `package.searchers` at runtime (`CVE-2026-42214` mitigation).

### 2.4 simdutf (`thirdparty/simdutf/`)

- **Generated:** Minimal single-header amalgamation via upstream `singleheader/amalgamate.py --no-zip --no-readme --with-utf8 --with-utf16 --with-ascii` (`v8.2.0`).
- **Build Gate (`SNP_USE_SIMDUTF`):** Conditionally compiled via `thirdparty/simdutf/CMakeLists.txt` with hidden symbol visibility (`CXX_VISIBILITY_PRESET hidden`) and zero `-march=native` flags so release binaries stay portable across microarchitectures.
- **Core C++ Source Patches:** None.

### 2.5 CPM-Managed Dependencies (`thirdparty/CMakeLists.txt`)

| Package | Repository | Immutable Pin | License | Notes |
| --- | --- | --- | --- | --- |
| Qt-Advanced-Docking-System (`ads`) | `githubuser0xFFFF/Qt-Advanced-Docking-System` | `v5.1.1` | LGPL-2.1 | Built statically (`BUILD_STATIC ON`) |
| `SingleApplication` | `itay-grudev/SingleApplication` | `v3.5.6` | MIT | Built statically |
| `editorconfig-core-qt` | `editorconfig/editorconfig-core-qt` | `ab62f0554abf2bbe4d45427b36a8b2f81ca7b4ab` | MIT | Built statically |
