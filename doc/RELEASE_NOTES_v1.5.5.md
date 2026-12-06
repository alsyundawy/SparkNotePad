# SparkNotePad v1.5.5 — Scintilla 5.7.0 & Lexilla 5.6.0 Engine Upgrade, 139 Lexilla Lexers / 181 Verified Profiles, Symbolic Style Stability & Release Integrity

**Release Version:** `v1.5.5`<br/>
**Release Date:** 2026-12-06<br/>
**Maintainer:** [HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)](https://github.com/alsyundawy) — [ALSYUNDAWY IT SOLUTION](https://alsyundawy.com)<br/>
**Core Editing Engine:** Scintilla 5.7.0 (Vendored Official) & Lexilla 5.6.0 (Vendored Official, with `LexDMIS.cxx` ASan UB fix)<br/>
**Embedded Lua Core:** Sandboxed Lua 5.5.1 (Official Patched Source #1–#4 + read-only `sparknotepad` metadata)<br/>
**Scripting Runtime:** Python 3.13+ Tooling & Validation Suite<br/>
**Standard:** ISO C++20 / Qt 6.2–6.12<br/>
**Target Platforms:** macOS 11.0–26.0 (Apple Silicon ARM64 & Intel x86_64) | Linux (Ubuntu 22.04–26.04, Debian 12–14, Fedora 40–44, RHEL/Rocky 9–11, openSUSE, Slackware) | FreeBSD 13.x / 14.x / 15.x (KDE Plasma 6 & XFCE)

---

<p align="center">
  <a href="https://github.com/alsyundawy/SparkNotePad">
    <img src="../assets/sparknotepad-desktop-banner.jpg" width="100%" alt="SparkNotePad Desktop Suite — Native Scintilla &amp; Qt Text and Source Code Editor for Linux &amp; macOS" />
  </a>
</p>

<p align="center">
  <a href="https://github.com/alsyundawy/SparkNotePad">
    <img src="../logo.png" width="128" height="128" alt="SparkNotePad Native macOS &amp; Linux Application Icon" />
  </a>
</p>

<h1 align="center">SparkNotePad</h1>

<p align="center">
  <b>SparkNotePad — Lightweight, blazing-fast native Scintilla &amp; Qt text and source code editor for Linux, FreeBSD, and macOS.</b><br>
  <i>Engineered with Qt 6 and native Scintilla 5.7.0 / Lexilla 5.6.0 core for maximum execution performance and minimal memory footprint</i>
</p>

---

> Lead Developer & Maintainer:<br>
> **[`HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)`](https://github.com/alsyundawy)** — [`ALSYUNDAWY IT SOLUTION`](https://alsyundawy.com)<br>
>
> 🍏 **[`Latest Releases (v1.5.5)`](https://github.com/alsyundawy/SparkNotePad/releases/latest)** &nbsp;|&nbsp;
> 📖 **[`Release DocNotes (DOCNOTE.md)`](../DOCNOTE.md)** &nbsp;|&nbsp;
> 📜 **[`Changelog (CHANGELOG.md)`](../CHANGELOG.md)** &nbsp;|&nbsp;
> 🌐 **[`Platform Support Matrix`](PLATFORM_SUPPORT.md)** &nbsp;|&nbsp;
> 🐛 **[`Issue Tracker`](https://github.com/alsyundawy/SparkNotePad/issues)** &nbsp;|&nbsp;
> 💖 **[`Support via PayPal`](https://www.paypal.me/alsyundawy)**

---

## ⚡ Executive Summary

SparkNotePad **v1.5.5** upgrades the core editing and syntax engines from `v1.5.0` (`Scintilla 5.6.9` / `Lexilla 5.5.5`) to pinned upstream **`Scintilla 5.7.0`** and **`Lexilla 5.6.0`**, expands and verifies full lexer profile coverage across all **139** Lexilla lexers (`181` audited Lua profiles), introduces a symbolic `SCE_*` style-ID stability layer (`2,211` constants, `0` ID regressions vs `v1.5.0`), hardens `KEYWORDSET_MAX` (`0..8`) bounds checking, adds strictly opt-in substyle lifecycle support, and enforces single-source version propagation (`VERSION` = `1.5.5`) with zero-defect static analysis and release gates:

1. **Pinned Core Engine Upgrades & Provenance (`G0`–`G2`)**:
   - Upgraded `thirdparty/scintilla` (`5.6.9 -> 5.7.0`) and `thirdparty/lexilla` (`5.5.5 -> 5.6.0`), retaining patched Lua `5.5.1` (`#1–#4`).
   - Verified upstream tarball SHA-256 digests and license texts via `cmake/pins.cmake` and `tools/verify_pins.py`.
   - Regenerated `ScintillaEdit.{h,cpp}` and `src/ScintillaEnums.h` from upstream `.iface` (`scripts/verify-engine-invariants.sh`).
   - Added `tools/lexer_probe`, `tools/profile_probe`, and `tools/compare_lexer_catalogs.py` to guarantee zero lexer stripping in release linkers (`139/139` parity).

2. **139 Lexilla Lexers & 181 Audited Profiles (`G3`)**:
   - Reconciled 16 pre-existing `L.lexer` mismatches and added 52 missing Lexilla `5.6.0` language profiles (`src/languages/*.lua`).
   - Enforced `tools/gate_profiles.py --min 125`: `181` valid profiles covering all `139` distinct Lexilla lexers with symbolic `styleMap` entries and HPND/MIT/GPL provenance.
   - Deterministically regenerated `doc/LANGUAGES.md` and `doc/LEXER_PROPERTIES.md`.

3. **Symbolic Style Stability, Bounded Keywords & Opt-In Substyles (`G4`, `F4`)**:
   - Generated `src/StyleNames.h` (`2,211` `SCE_*` symbols) and `migrations/style-id-map-1.5.5.json` (`0` added/removed/renumbered constants vs `v1.5.0`).
   - Added `LexerStyleHelper` + non-destructive legacy fallback translation and `KEYWORDSET_MAX = 8` bounds validation in both Lua and C++.
   - Added per-set keyword edit, deduplication, sorting, and JSON import/export in `LanguageInspectorDock`.
   - Preserved all **76 built-in theme palettes** across **26 theme families**, **69 locked toolbar icon packs**, and the permanent dark **`#21252b`** `#mainToolBar` invariant across Light/Dark/Auto modes.

4. **Single-Source Versioning (`VERSION = 1.5.5`), Localization & Static Analysis (`G5`, `G6`, `G12`)**:
   - Consolidated scattered hardcoded literals behind root `VERSION`, `src/version.h.in`, `deploy/macos/info.plist.in`, and read-only Lua `sparknotepad.{VERSION,SCINTILLA_VERSION,LEXILLA_VERSION,LUA_VERSION}`.
   - Completed all `2,536` active entries in `SparkNotePad_en.ts` and `SparkNotePad_id.ts` (`0` unfinished, `100%` placeholder parity).
   - Standardized uniform `16x16` (`@1x`/`@2x`) menu icon sizing and transparent alignment columns across all native Cocoa menubar dropdowns, dynamic submenus, and context menus (replacing legacy `SparkNotePad.svg` on `File -> New Window` and fixing broken `:/icons/save.svg` & `:/icons/wrench.svg` paths), and hid the inert `actionFindInFiles` item in `1.5.5`.
   - Verified `-DSNP_WERROR=ON`, `182`-CU `clang-tidy` (`0` issues), strict `cppcheck` (`0` issues), `flawfinder` (`0` hits), `ruff`, `yamllint`, `actionlint`, and `trunk check --all --no-fix` (`0` issues across 664 files), plus deduplicated `.vscode/settings.json` SonarLint exclusions and `764`-entry enriched `compile_commands.json`.

5. **Security/Data-Safety Addendum, Sanitizers, Upstream UB Fix & macOS DMG (`G7`–`G10`, `G13`, `ADD-155-01`..`ADD-155-10`)**:
   - **Lua `5.5.1` Sandbox & Stability**: Locked `package.searchers` to QRC resources, blocked `require("debug")` / `os.*` / `io.*` even across `LuaExtension` re-init, added 3-arg `lua_newstate` `32 MiB` quota + instruction hook + non-fatal panic (`0` `qFatal`), updated `LuaConsoleDock`, and upgraded live VM tests (`TestLuaSecurity`, `TestLuaSandbox`).
   - **Network, POSIX Tools, Seam & Compute Hardening**: Enforced strict-offline mode / TLS / `10 MiB` cap in `MarkdownBrowser`, replaced `/bin/bash` hardcode with POSIX `/bin/sh` fallback + quoting + `Q_OS_FREEBSD` parity across 6 files, secured `LocalMcpServer` tokens & framing (inactive in `1.5.5`), implemented `4 MiB` UTF-8/UTF-16/UTF-32 seam carry-over + symlink-safe `writeToDisk()`, migrated `AutosaveRecoveryManager` to `QSaveFile` (`0600` + UUIDs), replaced `O(N*M)` diff matrix with bounded iterative Hirschberg LCS + `FindReplaceDialog` ReDoS abort, added refcounted `TailMonitoringManager` watching, and applied dark-mode contrast in `SearchResultsDock`.
   - Caught and patched `strncpy-param-overlap` UB in upstream `thirdparty/lexilla/lexers/LexDMIS.cxx` (`thirdparty/PATCHES.md`).
   - All `32` `SparkNotePadTests` suites (`224` test cases, `100%` pass) clean under Release `-Werror` and `ASan + UBSan` (`halt_on_error=1`).
   - Built verified `40M` macOS `x64` DMG (`41,463,775` B, strictly within `30–40 MB`) via `scripts/package-dmg.sh` preserving `.background/dmg-background*.png` and `backgroundImageAlias`.

---

## 🛡️ Upgrade & Non-Destructive Rollback to `v1.5.0`

- **Settings & Sessions:** `v1.5.5` retains the existing preferences schema (`ApplicationSettings`), session files, and `.sparkbundle` (`1.4.7`) format without destructive migrations. Any persisted custom numeric lexer style overrides are resolved safely in memory with non-destructive fallback.
- **Rollback:** Users can replace `/Applications/SparkNotePad.app` (or Linux `.deb`/`.rpm` packages) with `v1.5.0` at any time without modifying or erasing user preferences or open session data.

---

_Notice: SparkNotePad is an independent project. It is not affiliated with, endorsed by, or associated with Notepad++, NotepadNext, Notepad4, or Notepad3._
