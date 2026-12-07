# SparkNotePad v1.6.0 Implementation Plan & Architectural Blueprint

> **For agentic workers:** Execute milestones `M0` through `M5` sequentially via CMake (`Unix Makefiles`, **NO Ninja**), bounded parallel jobs (`-j 4`), strict TDD (write failing test first, verify failure, implement minimal code, verify pass), zero breaking changes to working features, and full 30-pillar verification before bumping `VERSION` to `1.6.0`.

**Goal:** Deliver all SparkNotePad `v1.6.0` deliverables (`SNP-160-01` .. `SNP-160-07`) cleanly across **macOS**, **Linux**, and **FreeBSD** while keeping macOS DMG strictly between `31,457,280 B` and `41,943,040 B` (`30–40 MB`).

**Architecture:** Prune unused `QSimpleUpdater` first to reclaim macOS DMG budget; implement multi-threaded cancellable `Find in Files` (with optional `$PATH` `ripgrep` acceleration), viewport-bounded hybrid Spell Checking (`NSSpellChecker` on macOS + runtime `QLibrary("hunspell-1.7")` on Linux/FreeBSD + silent `NullSpellChecker` fallback), decoupled opt-in `LocalMcpServer` Preferences UI, OpenSSL PBKDF2/streaming HMAC + async `PythonScriptEngine` + bounded `Macro::replayTillEndOfFile()` + CSP option, optional minimal `simdutf`, per-target visibility hygiene, FreeBSD CI (`vmactions/freebsd-vm`), expanded CTest coverage, and `1.6.0` release docs/SBOM/i18n/DMG packaging.

**Tech Stack:** C++20, Qt `6.2–6.12` (`Core`, `Gui`, `Widgets`, `Network`, `PrintSupport`, `Core5Compat`, `Svg`, `Test`), Scintilla `5.7.0`, Lexilla `5.6.0`, Lua `5.5.1`, Qt-ADS `v5.1.1`, SingleApplication `v3.5.6`, EditorConfig Core Qt, uchardet, OpenSSL `libcrypto`, AppKit (`NSSpellChecker` on macOS), runtime `QLibrary("hunspell-1.7")` (Linux/FreeBSD), optional `--with-utf8 --with-utf16` `simdutf`.

**Spec:** [`tasks/v1.6.0_tasklist.md`](../tasks/v1.6.0_tasklist.md)

## Global Constraints

- **Target OSes:** macOS (`x86_64` / `arm64`, Cocoa `12.0+`), Linux (`x86_64` / `arm64`, X11/Wayland), FreeBSD `13.x–15.x` (`amd64`, Clang + `libc++`, KDE Plasma 6 / XFCE).
- **Mandatory Build Constraints:** Standard CMake (`Unix Makefiles`, NEVER Ninja), bounded `-j 4`, macOS DMG strictly `31,457,280..41,943,040 B` (`30–40 MB`) with valid `backgroundImageAlias` via `scripts/package-dmg.sh`.
- **Invariants:** Dark `#mainToolBar` (`#21252b`) in all themes/modes, `139` lexers / `181` profiles / `76` WCAG themes / `69` icon packs / `StyleNames.h` intact, backward-compatible `SPKENC01` / `NSPENC01` / `.sparkbundle` / `session/` / `draft_*.json` / INI keys.
- **Zero Mandatory External OS Dependencies:** `rg` and `hunspell` are runtime-optional only. No `-march=native`.

## Review Focus (Top 5 Edge Cases & Failure Modes to Pin with Tests)

1. **`Find in Files` Symlink Cycles, Binary Skips & CLI Flag Injection:** Cyclic directory symlinks (`ln -s .. sub`), binary NUL-byte files, malicious patterns starting with `--` or `-e` passed to `rg`, and rapid cancellation must never hang, crash, or execute flags on Linux/macOS/FreeBSD.
2. **Closed/Destroyed Editor During Async Operations & Tab Previews:** Closing a tab while `PythonScriptEngine` runs asynchronously (`QPointer<ScintillaNext>`), activating a `SearchResultsDock` result after tab closure or for an unloaded disk file, or calling `LocalMcpServer` with missing/deleted tabs must be safe and leak-free.
3. **Cross-OS Cryptographic Container Parity & Alignment (`SPKENC01` / `NSPENC01`):** OpenSSL `PKCS5_PBKDF2_HMAC` + streaming HMAC on Linux/FreeBSD must derive bit-for-bit identical RFC 8018 keys to macOS `CCKeyDerivationPBKDF`, handle unaligned header reads via `std::memcpy`, and reject malformed/tampered containers without large extra allocations.
4. **Viewport Spell Checking Bounds & Missing `hunspell` Fallback:** Opening `10+ MiB` files must only scan `firstVisibleLine ± 150` lines using a dedicated `indicatorResources` slot (no conflict with `find_mark_highlight`, `url_finder`, `smart_highlight`), safely run `NSSpellChecker` on the macOS main thread, and silently degrade to `NullSpellChecker` on Linux/FreeBSD without `libhunspell-1.7.so`.
5. **RTTI / Symbol Visibility & Linux UBSan ELF Typeinfo Safety:** Scoped `-fvisibility=hidden` on `lua` and `uchardet` must leave Qt `qobject_cast`, `Qt6`, and `Qt-ADS` docking completely intact across AppleClang, GCC, and FreeBSD Clang, and decoupling `LocalMcpServer` from `EditorManager` RTTI must pass `-fsanitize=undefined` linking in `SparkNotePadTests`.

---

## Milestones & Verification Map

### Milestone M0: Baseline Verification & Architecture Alignment

- Preserve archived `v1.5.5` snapshot on branch `1.5.5`, tag `v1.5.5`, and `dist/SparkNotePad-v1.5.5-x64.dmg` (`41,463,775 B`).
- Document plan in `doc/SPARKNOTEPAD_1.6.0_IMPLEMENTATION_AND_TASK_LIST_PLAN.md`.

### Milestone M1: Prune Dead `QSimpleUpdater` (`SNP-160-03a`) & Implement `Find in Files` + Optional `rg` (`SNP-160-01`)

- **Files (`SNP-160-03a`):** `thirdparty/CMakeLists.txt`, `cmake/pins.cmake`, `CMakeLists.txt`, `src/CMakeLists.txt`, `src/dialogs/MainWindow.cpp`, `src/dialogs/AboutDialog.cpp`, `scripts/generate_compilation_database.py`, `tools/gen_sbom.py`, `thirdparty/PATCHES.md`, `i18n/*.ts`.
- **Files (`SNP-160-01`):** Create `src/features/FindInFilesEngine.{h,cpp}`, `tests/test_find_in_files.h`; modify `src/dialogs/FindReplaceDialog.{h,cpp,ui}`, `src/docks/SearchResultsDock.{h,cpp}`, `src/ISearchResultsHandler.h`, `src/dialogs/MainWindow.cpp`, `src/CMakeLists.txt`, `tests/CMakeLists.txt`, `tests/test_main.cpp`.
- **Gate:** Measure freed DMG headroom after `QSimpleUpdater` removal; TDD tests cover symlink cycle, binary skip, glob filters, regex safety, cancellation, and disk result activation; `-DSNP_WERROR=ON` + CTest green.

### Milestone M2: Opt-In Hardened `LocalMcpServer` UI (`SNP-160-05`) & Optional Minimal `simdutf` (`SNP-160-03b`)

- **Files (`SNP-160-05`):** Refactor `src/features/LocalMcpServer.{h,cpp}` to consume decoupled `McpTabInfo` / provider callbacks (eliminating `typeinfo for EditorManager` UBSan link failure on Linux ELF while enabling full unit tests for `list_open_tabs` and `read_active_tab`); add `mcpServerEnabled` (`false` default) and `mcpServerPort` (`0` = ephemeral/configured) in `src/ApplicationSettings.{h,cpp}` + `PreferencesDialog`; wire lifecycle & active-tab lookup in `src/dialogs/MainWindow.{h,cpp}`; expand `tests/test_local_mcp_server.h`.
- **Files (`SNP-160-03b`):** Evaluate/vendor minimal `simdutf` (`--with-utf8 --with-utf16`, SHA-256 pinned in `cmake/pins.cmake`) behind `option(SNP_USE_SIMDUTF ...)` without `-march=native`; hook fast-path in `src/utils/EncodingDetector.cpp`; verify macOS DMG strictly `<= 41,943,040 B` (`30–40 MB`).

### Milestone M3: `CryptoManager`, `PythonScriptEngine` Async, `Macro` Bounds, Transfer & CSP (`SNP-160-04`)

- **Files:** `src/utils/CryptoManager.cpp`, `src/SparkTransferManager.cpp`, `src/features/DeveloperToolsEngine.{h,cpp}`, `src/features/PythonScriptEngine.{h,cpp}`, `src/dialogs/MainWindow.{h,cpp}`, `tests/test_crypto_manager.h`, `tests/test_developer_tools_engine.h`, new `tests/test_python_macro_async.h`.
- **Gate:** OpenSSL `PKCS5_PBKDF2_HMAC` + streaming `QMessageAuthenticationCode` + `std::memcpy`; RFC 8018 vector parity across macOS & OpenSSL; non-blocking async Python execution with `QPointer<ScintillaNext>` safety; capped `Macro::replayTillEndOfFile()` (`kMaxReplayIterations`) preventing UI freeze; canonical parent dir check in `SparkTransferManager::importBundle()`.

### Milestone M4: Hybrid Zero-Bloat Spell Checking (`SNP-160-02`)

- **Files:** Create `src/features/spell/{ISpellChecker,NullSpellChecker,HunspellRuntimeChecker,SpellCheckDecorator}.{h,cpp}`, `src/features/spell/MacSpellChecker.mm` (macOS only), `tests/test_spell_checker.h`; update `src/ApplicationSettings.{h,cpp}`, `src/ScintillaNext.{h,cpp}`, `src/EditorManager.{h,cpp}`, `src/dialogs/{MainWindow,PreferencesDialog}.{h,cpp,ui}`, `src/CMakeLists.txt`.
- **Gate:** Dedicated `spell_checker` indicator slot, `±150` visible line scan with `250 ms` debounce, macOS main-thread `@autoreleasepool NSSpellChecker`, Unix runtime `QLibrary("hunspell-1.7")` dictionary scan (`/usr/share/hunspell`, `/usr/local/share/hunspell`), silent `NullSpellChecker` fallback, Preferences toggle, context menu spelling suggestions, zero DMG bloat.

### Milestone M5: Scoped Visibility, FreeBSD CI, Test Coverage (`SNP-160-06`) & `v1.6.0` Release (`SNP-160-07`)

- **Files (`SNP-160-06`):** `thirdparty/{lua,uchardet}/CMakeLists.txt` (`-fvisibility=hidden`), `.github/workflows/build.yml` (`vmactions/freebsd-vm` FreeBSD `14.x`/`15.x` CI job), new tests in `tests/` raising coverage well past `50%` of SparkNotePad core modules.
- **Files (`SNP-160-07`):** Promote `VERSION` (`1.5.5 -> 1.6.0`), update `updates.json`, `deploy/*` manifests, `tools/verify_versions.py`, `i18n/SparkNotePad_{en,id}.ts/.qm` (`0` unfinished), `README*.md`, `CHANGELOG*`, `DOCNOTE*`, `doc/RELEASE_NOTES_v1.6.0*.md`, `doc/FEATURE_INVENTORY.md`, `doc/BUILD_FREEBSD_KDE_XFCE.md`, `wiki/*`, `artifacts/{sbom-1.6.0.cdx.json,SHA256SUMS-1.6.0,final-report-1.6.0.md}`.
- **Final Verification Gate:** `-DSNP_WERROR=ON`, `ctest`, `ASan+UBSan`, `trunk check --all`, `clang-tidy`, `cppcheck`, `flawfinder`, `yamllint`, `actionlint`, `ruff`, `verify_versions.py --strict`, `verify_pins.py --check-vendored --strict`, `check_i18n.py`, `compare_lexer_catalogs.py --min 125`, `gate_profiles.py --min 125`, `scripts/package-dmg.sh` (`30–40 MB`, `backgroundImageAlias`, dark `#mainToolBar` `#21252b`), atomic push & GitHub release.
