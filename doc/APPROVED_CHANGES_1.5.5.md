# Approved Intentional Changes — SparkNotePad v1.5.5

This document logs intentional, reviewed behavioral or API deltas between `v1.5.0` and `1.5.5` for Release Gate `G7` / `G15`:

1. **Vendored Scintilla (`5.6.9 -> 5.7.0`) & Lexilla (`5.5.5 -> 5.6.0`) Upgrades (`G1`)**
   - Synced upstream Scintilla `5.7.0` and Lexilla `5.6.0` (while keeping Lua `5.5.1` + upstream patches #1–#4).
   - Regenerated `ScintillaEdit.{h,cpp}` and `src/ScintillaEnums.h` from upstream `.iface` tables (`scripts/verify-engine-invariants.sh` passes).

2. **Lexilla 5.6.0 Lexer & Profile Completeness Expansion (`G3`)**
   - Total distinct Lexilla lexers raised to `139`, mapped across `181` audited Lua profiles (`src/languages/*.lua`, registered in `src/scripts/init.lua` and `src/scripts.qrc`).
   - Fixed 16 pre-existing `L.lexer` mismatches and added 52 missing Lexilla 5.6.0 language profiles without changing existing `v1.5.0` extension associations, style defaults, or theme rendering.

3. **Symbolic Style Stability & Opt-In Substyles Layer (`G4`, `F4`)**
   - Added `src/StyleNames.h` (`2211` `SCE_*` constants from Lexilla 5.6.0 `SciLexer.h`), `migrations/style-id-map-1.5.5.json`, and `src/features/LexerStyleHelper.{h,cpp}` (`0` numeric ID regressions vs `v1.5.0` Lexilla 5.5.5).
   - Enforced `KEYWORDSET_MAX` (`0..8`) bounds checking in both Lua (`SetStyle`) and C++ (`applyKeywordSetSafely`), logging clear diagnostic warnings on out-of-range indices instead of silently overflowing or dropping errors silently.
   - Added strictly opt-in substyle support (`substyles = false` default everywhere) and safe `freeSubStyles()` cleanup on tab close or lexer change.

4. **Single-Source Authoritative Versioning & Read-Only Lua Metadata (`G5`)**
   - Replaced hardcoded/stale version literals (`1.3.9`, `1.5.0`, `${QMAKE_FULL_VERSION}`, `5.6.9`, `5.5.5`) with root `VERSION` (`1.5.5`), `src/version.h.in`, and `deploy/macos/info.plist.in`.
   - Added read-only global Lua table `sparknotepad` (`VERSION`, `SCINTILLA_VERSION`, `LEXILLA_VERSION`, `LUA_VERSION`, `GIT_COMMIT`, `BUILD_NUMBER`), protected by `__newindex` error metamethod and `__metatable = false`.

5. **Non-Negotiable UI / Settings / Packaging Invariants Preserved (`v1.5.0 -> 1.5.5`)**
   - All `76` theme palettes (`25+` families), `#mainToolBar` dark `#21252b` styling, `69` locked toolbar icon packs, `.sparkbundle` (`1.4.7` schema), session restore, and existing Lua sandbox restrictions (`os.*`/`io.*`/`debug`/`package.loadlib` stripped) remain intact.
