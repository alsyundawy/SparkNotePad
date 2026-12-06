# SparkNotePad v1.5.5 — Scintilla 5.7.0 & Lexilla 5.6.0 Engine Upgrade, 139 Lexilla Lexers / 181 Verified Profiles, Symbolic Style Stability & Release Integrity

**Release Version:** `v1.5.5`<br/>
**Maintainer:** [HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)](https://github.com/alsyundawy) — [ALSYUNDAWY IT SOLUTION](https://alsyundawy.com)<br/>
**Core Editing Engine:** Scintilla 5.7.0 (Vendored Official) & Lexilla 5.6.0 (Vendored Official, with `LexDMIS.cxx` ASan UB fix)<br/>
**Embedded Lua Core:** Sandboxed Lua 5.5.1 (Official Patched Source #1–#4 + read-only `sparknotepad` metadata)<br/>
**Standard:** ISO C++20 / Qt 6.2–6.12<br/>
**Target Platforms:** macOS (Intel x86_64 local verified; Universal/ARM64 via CI) | Linux / FreeBSD (built in CI)

---

## Executive Summary

SparkNotePad **v1.5.5** upgrades the core editing and syntax engines from `v1.5.0` (`Scintilla 5.6.9` / `Lexilla 5.5.5`) to pinned upstream **`Scintilla 5.7.0`** and **`Lexilla 5.6.0`**, expands and verifies full lexer profile coverage across all **139** Lexilla lexers (`181` audited Lua profiles), introduces a symbolic `SCE_*` style-ID stability layer (`2,211` constants, `0` ID regressions vs `v1.5.0`), hardens `KEYWORDSET_MAX` (`0..8`) bounds checking, adds strictly opt-in substyle lifecycle support, and enforces single-source version propagation (`VERSION` = `1.5.5`) with empirical sanitizer, fuzz, benchmark, SBOM, i18n, and macOS DMG packaging gates.

## Key Engineering Highlights

1. **Pinned Core Engine Upgrades & Provenance (`G0`–`G2`)**:
   - Upgraded `thirdparty/scintilla` (`5.6.9 -> 5.7.0`) and `thirdparty/lexilla` (`5.5.5 -> 5.6.0`), retaining patched Lua `5.5.1`.
   - Verified upstream tarball SHA-256 digests via `cmake/pins.cmake` and `tools/verify_pins.py`.
   - Regenerated `ScintillaEdit.{h,cpp}` and `src/ScintillaEnums.h` from upstream `.iface` (`scripts/verify-engine-invariants.sh`).
   - Added `tools/lexer_probe`, `tools/profile_probe`, and `tools/compare_lexer_catalogs.py` to guarantee zero lexer stripping in release linkers (`139/139` parity).

2. **139 Lexilla Lexers & 181 Audited Profiles (`G3`)**:
   - Reconciled 16 pre-existing `L.lexer` mismatches and added 52 missing Lexilla `5.6.0` language profiles (`src/languages/*.lua`).
   - Enforced `tools/gate_profiles.py --min 125`: `181` valid profiles covering all `139` distinct Lexilla lexers with symbolic `styleMap` entries and HPND/MIT/GPL provenance.
   - Regenerated `doc/LANGUAGES.md` and `doc/LEXER_PROPERTIES.md` deterministically.

3. **Symbolic Style Stability, Bounded Keywords & Opt-In Substyles (`G4`, `F4`)**:
   - Generated `src/StyleNames.h` (`2,211` `SCE_*` symbols) and `migrations/style-id-map-1.5.5.json` (`0` added/removed/renumbered constants vs `v1.5.0`).
   - Added `LexerStyleHelper` + non-destructive legacy fallback translation and `KEYWORDSET_MAX = 8` bounds validation in both Lua and C++.
   - Added per-set keyword edit, deduplication, sorting, and JSON import/export in `LanguageInspectorDock`.
   - Preserved `76` built-in theme palettes, `69` locked toolbar icon packs, and the permanent dark `#21252b` `#mainToolBar` invariant across Light/Dark/Auto modes.

4. **Single-Source Versioning (`VERSION = 1.5.5`) (`G5`)**:
   - Consolidated scattered hardcoded literals (`1.3.9`, `1.5.0`, `${QMAKE_FULL_VERSION}`, `5.6.9`, `5.5.5`) behind root `VERSION`, `src/version.h.in`, `deploy/macos/info.plist.in`, and read-only Lua `sparknotepad.{VERSION,SCINTILLA_VERSION,LEXILLA_VERSION,LUA_VERSION}`.

5. **Sanitizers, Upstream UB Fix & LibFuzzer Smoke (`G8`, `G9`)**:
   - Caught and patched `strncpy-param-overlap` UB in upstream `thirdparty/lexilla/lexers/LexDMIS.cxx` (documented in `thirdparty/PATCHES.md`).
   - All `28` `SparkNotePadTests` suites (`100%` pass) clean under `ASan + UBSan` (`halt_on_error=1`) and `leaks --atExit` (`0` leaks on probes).

---

## Upgrade & Non-Destructive Rollback to `v1.5.0`

- **Settings & Sessions:** `v1.5.5` retains the existing preferences schema (`ApplicationSettings`), session files, and `.sparkbundle` (`1.4.7`) format without destructive migrations. Any persisted custom numeric lexer style overrides are resolved safely in memory with non-destructive fallback.
- **Rollback:** Users on macOS can replace `/Applications/SparkNotePad.app` with the signed/archived `SparkNotePad v1.5.0` bundle at any time without modifying or erasing user preferences (`~/Library/Preferences/com.alsyundawy.SparkNotePad.plist` / INI settings) or open session data.
