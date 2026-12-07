# SparkNotePad v1.6.0 Official Release Notes — Multi-Threaded Find in Files + Optional `ripgrep`, Hybrid Zero-Bloat Native Spell Checking, Hardened Opt-In MCP Integrations, OpenSSL PBKDF2, Async Python & Automated FreeBSD 14.4 CI

**Release Version:** `v1.6.0`<br/>
**Release Date:** 2026-12-07<br/>
**Developer & Maintainer:** [HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)](https://github.com/alsyundawy) — [ALSYUNDAWY IT SOLUTION](https://alsyundawy.com)<br/>
**Core Editing Engine:** Scintilla `5.7.0` (Vendored Official) & Lexilla `5.6.0` (Vendored Official, `139` Lexers / `181` Profiles)<br/>
**Embedded Lua Engine:** Sandboxed Lua `5.5.1` (Official Patched Source #1–#4 + read-only `sparknotepad` metadata)<br/>
**Optional Fast UTF-8 Engine:** Minimal `simdutf` `v8.2.0` amalgamation (`-DSNP_USE_SIMDUTF=ON`, default `OFF`)<br/>
**Standards:** ISO C++20 / Qt `6.2–6.12`<br/>
**Target Platforms:** macOS `12.0–26.0` (Apple Silicon `arm64` & Intel `x86_64`) | Linux (Ubuntu `22.04–26.04`, Debian `12–14`, Fedora `40–44`, RHEL/Rocky `9–11`, openSUSE) | FreeBSD `13.x / 14.x / 15.x` (`amd64`, KDE Plasma 6 & XFCE)

---

> Lead Developer & Maintainer:<br>
> **[`HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)`](https://github.com/alsyundawy)** — [`ALSYUNDAWY IT SOLUTION`](https://alsyundawy.com)<br>
>
> 🍏 **[`Latest Releases (v1.6.0)`](https://github.com/alsyundawy/SparkNotePad/releases/latest)** &nbsp;|&nbsp;
> 📖 **[`Release DocNotes (DOCNOTE.md)`](../DOCNOTE.md)** &nbsp;|&nbsp;
> 📜 **[`Changelog (CHANGELOG.md)`](../CHANGELOG.md)** &nbsp;|&nbsp;
> 🌐 **[`Platform Support Matrix`](PLATFORM_SUPPORT.md)** &nbsp;|&nbsp;
> 🐛 **[`Issue Tracker`](https://github.com/alsyundawy/SparkNotePad/issues)** &nbsp;|&nbsp;
> 💖 **[`PayPal Support`](https://www.paypal.me/alsyundawy)**

---

## Executive Summary

SparkNotePad **v1.6.0** extends the verified `v1.5.5` (`Scintilla 5.7.0` / `Lexilla 5.6.0` / `139` lexers / `181` profiles / `#mainToolBar` `#21252b`) foundation across macOS, Linux, and FreeBSD with **7 structured milestones (`SNP-160-01` through `SNP-160-07`)**:

1. **Multi-Threaded Find in Files + Optional Runtime `ripgrep` (`SNP-160-01`)**:
   - Completed the 4th **Find in Files** tab in `FindReplaceDialog` and connected `actionFindInFiles` (`Cmd+Shift+F` / `Ctrl+Shift+F`) in `MainWindow`.
   - Built streaming worker `FindInFilesEngine` (`src/features/FindInFilesEngine.{h,cpp}`) supporting glob include/exclude filters, optional follow-symlinks with canonical directory cycle protection, binary NUL skipping, `1 MiB` oversized-line skipping (`readLine(kMaxLineBytes + 2)`), `< 100 ms` cooperative cancellation + unconditional destructor `wait()`, and optional `$PATH` `rg --json --` acceleration (never bundled; separated argv without shell interpolation).
   - Extended `SearchResultsDock` with disk file/line jump-to-location entries and mid-search `deleteAll()`/`deleteEntry()` pointer safety.

2. **Hybrid Zero-Bloat Native Spell Checking (`SNP-160-02`)**:
   - Implemented viewport-bounded (`±150` visible lines, `180 ms` debounce, `2,048`-byte line cap) inline squiggle underlining via a dedicated `ScintillaNext` `"spell_checker"` indicator (`src/features/spell/`) with `QStringDecoder` malformed-UTF-8 byte-offset protection.
   - **macOS (`MacSpellChecker.mm`)**: native AppKit `NSSpellChecker` inside `@autoreleasepool` with strict main-thread guards and per-document tags (`+0 KB` external dependencies).
   - **Linux & FreeBSD (`HunspellRuntimeChecker`)**: zero-mandatory-dependency runtime `QLibrary` probing (`hunspell-1.7` -> `hunspell-1.6` -> `hunspell`) scanning standard OS dictionary roots (`/usr/share/hunspell`, `/usr/local/share/hunspell`, `~/.local/share/hunspell`, `/usr/share/myspell`), newline-sanitized `0600` personal dictionary persistence (`spell_personal.dic`), and silent `NullSpellChecker` degradation when absent.
   - Added context-menu spelling suggestions, `Add to Dictionary`, `Ignore Word`, and Preferences toggle (`SpellCheckEnabled`).

3. **Dependency Pruning & Opt-In Minimal `simdutf` (`SNP-160-03`)**:
   - Removed unused `QSimpleUpdater` CPM submodule, flags, and dead `.ts` translation contexts (`ReleaseManager` natively manages 3-tier update checks).
   - Added pinned minimal singleheader `simdutf` `v8.2.0` (`thirdparty/simdutf/`, SHA-256 `033a91b1d7d1cb818c1eff49e61faaa1b64a3a530d59ef9efef0195e56bda8b1`, no `-march=native`) gated behind `-DSNP_USE_SIMDUTF=ON` (default `OFF` to keep release DMG bundles comfortably under the `40 MB` ceiling).
   - Named vendored version metadata `thirdparty/simdutf/version.txt` to prevent macOS APFS case-insensitive `#include <version>` collision with libc++.

4. **Crypto Acceleration, CSP Hardening, Async Python & Bounded Macros (`SNP-160-04`)**:
   - Replaced the non-macOS `CryptoManager` heap-heavy PBKDF2 loop with OpenSSL `PKCS5_PBKDF2_HMAC` + `OPENSSL_cleanse` and `INT_MAX` overflow guards (preserving 100% compatibility with `SPKENC01` / `NSPENC01`), moved container MAC verification to streaming `QMessageAuthenticationCode`, eliminated strict-aliasing casts via `std::memcpy`, and added RAII `OPENSSL_cleanse` + `EVP_CIPHER_CTX` ownership guards in `DeveloperToolsEngine`.
   - Strengthened `SparkTransferManager::isPathContained()` with existing-ancestor canonicalization & dangling-symlink rejection, and added restrictive `<meta http-equiv="Content-Security-Policy">` + `addEventListener` handlers in `DeveloperToolsEngine` password-protected HTML output.
   - Converted `PythonScriptEngine` (`src/features/PythonScriptEngine.{h,cpp}`) to non-blocking async `PythonScriptTask` execution (`QPointer<ScintillaNext>`, timeout timer, `cancel()`, Python `3.13+`/`3.15` discovery, combined `stderr` capture, honest failure propagation) and bounded `Macro::replayTillEndOfFile()` with `kMaxReplayTillEofIterations = 100000`.

5. **Hardened Opt-In `LocalMcpServer` UI (`SNP-160-05`)**:
   - Decoupled `LocalMcpServer` from `EditorManager` RTTI via signals/slots (`activeDocumentState`, `openDocumentsList`, `openDocumentByPath`), replaced `-32001` substring error detection with explicit unauthorized status tracking + HTTP socket disconnect cleanup, and exposed the OFF-by-default loopback (`127.0.0.1` / `::1`) enable toggle, port selection, Bearer token copy/rotate controls, and `Native Spell Checking` toggle in **&Integrations** (`PreferencesDialog`).

6. **Visibility Hygiene, Automated FreeBSD 14.4 CI & Sanitizer Fixes (`SNP-160-06`)**:
   - Applied `-fvisibility=hidden -fvisibility-inlines-hidden` strictly onto C/internal targets `lua` and `uchardet` without touching Qt/ADS C++ RTTI.
   - Added automated `freebsd-ci` (`ubuntu-24.04`, `vmactions/freebsd-vm` 14.4 pinned SHA, `IGNORE_OSVERSION=yes`) in `.github/workflows/build.yml` enforcing `-DSNP_WERROR=ON`, `ctest`, `lexer_probe --self-test`, and `profile_probe`.
   - Fixed `CWE-415` double-free in `EncodingDetector::detectUchardet()` (`std::unique_ptr` RAII deleter), fixed `ASan+UBSan` `-fsanitize=vptr` downcast in `TailMonitoringManager::onEditorDestroyed()` (`const QObject *` key + `QPointer<ScintillaNext>`), patched `thirdparty/lexilla/lexers/LexModula.cxx` (`sc.Forward(kl > 0 ? kl : 1)`) to eliminate a `CWE-835` infinite-loop hang caught by `G9` libFuzzer on malformed UTF-8 sequences, and removed dead stubs (`MainWindow::checkForUpdatesFinished`, unused SciTE helpers in `LuaExtension.cpp`).

---

## Verification & Release Artifact Checksums (`v1.6.0`)

- **macOS Installer (`x86_64`):** `SparkNotePad-v1.6.0-x64.dmg`
  - **Size:** `38,995,731 bytes` (`37M` / `37.19 MiB`, strictly inside `31,457,280..41,943,040 B`)
  - **SHA-256:** `45f46cac279d40d9701557315d97c17c6d40a2eb9568b029e2f1a616b54f3aee`
  - **DMG Verification:** `hdiutil verify` `VALID`, custom `.background/dmg-background*.png` + `backgroundImageAlias` preserved, mounted launch test passed (`SparkNotePad 1.6.0`)
- **Automated Test Suite:** `SparkNotePadTests` (`36` test suites, `257` tests passing cleanly in Release, `-DSNP_USE_SIMDUTF=ON`, & `ASan+UBSan`)
- **Catalog & Localization Gates:** `139` lexers / `181` audited Lua profiles, `2,589` EN/ID `.ts` translation strings (`0` unfinished), CycloneDX `artifacts/sbom-1.6.0.cdx.json` (`10` components)
