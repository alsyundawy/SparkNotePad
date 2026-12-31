# Changelog

All notable changes to **SparkNotePad** will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [1.6.5] - 2027-01-01

### Added
- Persistent recorded-macro shortcut management (`MacroManager::macroShortcut` / `setMacroShortcut` / `removeMacroShortcut` / `renameMacroShortcut` backed by `QSettings` `"MacroShortcuts"` without breaking `QDataStream` binary compatibility), duplicate-name rejection in `MainWindow` save dialog, and live shortcut binding in `MacroEditorDialog`.
- Regression unit tests in `tests/test_local_mcp_server.h` (HTTP `405 Method Not Allowed`, MCP `202 Accepted` notification, `APP_VERSION` reporting) and `tests/test_markdown_preview_enhancer.h` (SVG entity-bomb rejection).

### Changed & Improved
- `CryptoManager` (Linux/FreeBSD): replaced the 220-line lookup-table `PortableAes` implementation with OpenSSL `EVP_aes_256_cbc()` (manual PKCS#7 padding preserved, byte-for-byte compatible) and cleansed `passBytes` / `padded` buffers on all paths including `deriveKeys()` failure (`CWE-316`, `CWE-327`).
- `FindInFilesEngine`: upgraded multiline line-number/column indexing from `O(N^2)` rescan to incremental `O(N)` cursor tracking.
- `ExternalToolManager::webSearch`: Rust and Python searches now pass the active query to official documentation (`doc.rust-lang.org/std/?search=...`, `docs.python.org/3/search.html?q=...`).
- Removed unreferenced dead modules (`InlineMathEvaluator.{h,cpp}`, `ScrollbarNavigationMarkers.{h,cpp}`, `EditorSelectionIterator.h`), deduplicated `features/MacServicesHandler.h` in `src/CMakeLists.txt`, removed duplicate `NetworkSecurityPolicy.cpp` in `tests/CMakeLists.txt`, removed duplicate `#include`s in `MainWindow.cpp` and `MarkdownBrowser.cpp`, and updated `HtmlConverter.cpp` `<title>` from `Notepad Next` to `SparkNotePad`.
- Synchronized `VERSION`, `sonar-project.properties`, `cmake/pins.cmake`, `updates.json`, `deploy/*`, `.github/workflows/{build,release}.yml`, `scripts/*`, `tools/gen_profiles.py`, `DOCNOTE*`, `CHANGELOG*`, `README*.md`, `doc/*`, `wiki/*`, and `artifacts/sbom-1.6.5.cdx.json` to `1.6.5`.
- Updated `AboutDialog` wording (`76 themes` / `76 Palettes`, `30-Pillar Security Auditing`).

### Security & Fixes
- `LocalMcpServer`: replaced hardcoded `"1.6.0"` with `APP_VERSION`, fixed `bodyOffset + parsed` signed overflow (`CWE-190`), added `kMaxConcurrentClients = 16` connection cap (`CWE-400`), rejected unsupported HTTP methods (`405`) and chunked encoding (`501`), and handled MCP `notifications/*` (`202 Accepted`).
- `MarkdownBrowser`: added `<!ENTITY` / XML depth validation on SVG payloads (`CVE-2026-6210` / `CVE-2026-105925` defense-in-depth), bounded `QImageReader` raster decoding (`<= 8192px`, `CWE-409`), and blocked `169.254.0.0/16` / `fe80::` / `0.0.0.0` / `::` SSRF targets.
- `JsEvaluator` (Linux/FreeBSD): sandboxed Node.js execution via `node:vm` `runInNewContext(..., Object.create(null), {timeout: 2500})` with `--` argument separation (`CWE-94`).
- `NetworkSecurityPolicy`: blocked macOS `.app` bundles and symlink-resolved executables in `file://` URI checks.
- `ExternalToolManager::openTerminal` (macOS): stripped `\r`/`\n`/`\0` before escaping AppleScript command literals.
- `SparkTransferManager`: skipped symlinks during `.sparkbundle` export (`CWE-59`) and validated `..` per path segment so filenames like `draft..v2.json` remain valid.
- `MacServicesHandler.mm`: guarded GCD async blocks with `QPointer<MacServicesHandler>` (`CWE-416`) and guarded `nil` `NSString` in VoiceOver announcements.
- `DocumentationManager`: fixed stale `QFileInfo` caching after extracting doc resources and verified exact byte equality so updated releases always refresh cached docs.
- `UpdateDialog` & `ReleaseManager`: enforced `https://` + `NetworkSecurityPolicy::isSafeUriScheme()` on remote update URLs and markdown notes links, moved HTML escaping strictly to Qt RichText display sites in `UpdateDialog`.
- `PreferencesDialog`: tracked `MainWindow` via `QPointer<MainWindow>` for reliable MCP token rotation/status and stopped `"Bearer token copied"` suffix stacking.
- `MacroManager` & `MacroEditorDialog`: fixed destructor memory leak (`qDeleteAll(macros)` + unsaved `currentMacro`), added `currentMacro` null guard, and HTML-escaped macro names in delete confirmations.
- `ColumnEditorDialog`: sorted multi-caret replacement ranges bottom-to-top to prevent byte-offset corruption on variable-length insertions.
- `LexErlang.cxx` (vendored Lexilla): guarded `radix_digits` accumulation (`radix_digits <= 36`) in `NUMERAL_START` to eliminate UBSan signed integer overflow (`CWE-190`) caught during libFuzzer smoke testing (documented in `thirdparty/PATCHES.md`).
- `MarkdownBrowser`: upgraded `<!ENTITY` detection to zero-allocation ASCII case-insensitive matching, blocked IPv4-mapped IPv6 link-local/unspecified addresses (`toIPv4Address(&isV4)`), and validated `QNetworkReply::redirected` targets to prevent redirect-based SSRF.
- `CryptoManager`: guarded `encrypt()` and `aes256CbcEncrypt()` against `plaintext.size() > std::numeric_limits<int>::max() - 16` (`CWE-190`) and zeroed `decrypted` via `secureZeroMemory()` on CommonCrypto error and PKCS#7 padding failure paths (`CWE-316`).
- `LocalMcpServer`: added a 10-second single-shot idle disconnect timer per client socket (reset on `readyRead`, stopped on disconnect) so stalled slowloris connections cannot exhaust `kMaxConcurrentClients = 16`.
- `MacroManager`: percent-encoded `QSettings` `"MacroShortcuts"` keys (`QUrl::toPercentEncoding`) so macro names containing `/` or `\` cannot split INI groups.
- `wiki/_Sidebar.md`: replaced 4 broken relative wiki links (`09-*`, `10-*`) with valid GitHub links to `doc/PROJECT_PROVENANCE_AND_HERITAGE.md` and `LICENSE`.

## [1.6.0] - 2026-12-07

### Added

- **Multi-Threaded Find in Files + Optional Runtime `ripgrep` (`SNP-160-01`)**:
  - Completed the 4th tab (**Find in Files**) in `FindReplaceDialog` and connected `actionFindInFiles` (`Cmd+Shift+F` / `Ctrl+Shift+F`) in `MainWindow`.
  - Implemented streaming worker `FindInFilesEngine` (`src/features/FindInFilesEngine.{h,cpp}`) with filter globs, follow-symlinks toggle, canonical directory cycle guard, binary NUL detection & `1 MiB` oversized-line cap (`readLine(kMaxLineBytes + 2)`), `< 100 ms` cooperative cancellation + unconditional destructor `wait()`, and optional runtime `rg` accelerator via `$PATH` (never bundled; separated argv + `--` option terminator).
  - Extended `SearchResultsDock` (`src/docks/SearchResultsDock.cpp`) with disk file/line jump-to-location entries and mid-search `deleteAll()`/`deleteEntry()` pointer safety.
- **Hybrid Zero-Bloat Native Spell Checking (`SNP-160-02`)**:
  - Added viewport-bounded (`±150` visible lines, `180 ms` debounce, `2048`-byte line cap) inline squiggle spell checking via dedicated `ScintillaNext` `"spell_checker"` indicator slot (`src/features/spell/`), with `QStringDecoder` malformed-UTF-8 byte-offset protection.
  - macOS (`MacSpellChecker.mm`): native AppKit `NSSpellChecker` wrapped in `@autoreleasepool` with main-thread guard and per-document tags (`+0 KB` external libraries).
  - Linux & FreeBSD (`HunspellRuntimeChecker`): optional runtime `QLibrary` probe (`hunspell-1.7` / `hunspell-1.6` / `hunspell`) scanning standard OS dictionary roots (`/usr/share/hunspell`, `/usr/local/share/hunspell`, `~/.local/share/hunspell`, `/usr/share/myspell`) with newline-sanitized `0600` personal dictionary (`spell_personal.dic`) and silent `NullSpellChecker` fallback when dictionaries or libraries are absent.
  - Added context-menu spelling suggestions, `Add to Dictionary`, `Ignore Word`, and Preferences toggle (`SpellCheckEnabled` in `Integrations`).
- **Hardened Opt-In `LocalMcpServer` UI & Protocol Controls (`SNP-160-05`)**:
  - Decoupled `LocalMcpServer` from `EditorManager` RTTI via signal/slot queries (`activeDocumentState`, `openDocumentsList`, `openDocumentByPath`), added **&Integrations** tab in `PreferencesDialog` (disabled by default, loopback `127.0.0.1` / `::1`, constant-time Bearer token copy/rotate UI), fixed false-positive HTTP `401` classification on `-32001` content bodies, and ensured `Connection: close` socket cleanup.
- **Optional Minimal `simdutf` UTF-8/UTF-16 Fast-Path & Toolchain Hygiene (`SNP-160-03b`, `SNP-160-06`)**:
  - Added opt-in minimal singleheader `simdutf` `v8.2.0` amalgamation (`thirdparty/simdutf/`, pinned SHA-256 in `cmake/pins.cmake`) gated behind `-DSNP_USE_SIMDUTF=ON` (default `OFF` to keep release DMG bundles comfortably under the `40 MB` ceiling, without `-march=native`).
  - Added `-fvisibility=hidden -fvisibility-inlines-hidden` scoping strictly on `lua` and `uchardet` without touching Qt/ADS C++ RTTI, plus automated FreeBSD 14.4 CI job (`vmactions/freebsd-vm` pinned SHA) in `.github/workflows/build.yml`.
  - Expanded `SparkNotePadTests` to `36` test suites (`257` unit/integration tests, `100%` passing under `-DSNP_WERROR=ON`, `-DSNP_USE_SIMDUTF=ON`, and `ASan + UBSan`).

### Changed

- **Cryptographic Acceleration, Non-Blocking Python & Bounded Macros (`SNP-160-04`)**:
  - Upgraded non-macOS `CryptoManager` key derivation to OpenSSL `PKCS5_PBKDF2_HMAC` + `OPENSSL_cleanse` with `INT_MAX` overflow guards (preserving `SPKENC01` / `NSPENC01` compatibility), converted container MACs to incremental streaming `QMessageAuthenticationCode`, eliminated unaligned/strict-aliasing casts via `std::memcpy`, and added RAII `OPENSSL_cleanse` + `EVP_CIPHER_CTX` ownership guards in `DeveloperToolsEngine`.
  - Converted `PythonScriptEngine` (`src/features/PythonScriptEngine.{h,cpp}`) to non-blocking async execution (`PythonScriptTask` + `QPointer<ScintillaNext>` + timeout timer + cancellation + honest stderr/exit-code failure reporting and Python `3.13+`/`3.15` detection) so long Python scripts never freeze the UI thread.
  - Bounded `Macro::replayTillEndOfFile()` with `kMaxReplayTillEofIterations = 100000` to halt infinite cyclic macros cleanly.
  - Removed dead stubs (`MainWindow::checkForUpdatesFinished`, unused SciTE helpers in `LuaExtension.cpp`) and updated `.vscode/*` + `scripts/generate_compilation_database.py` to AppleClang/SDK defaults with full `src/features/spell` & `thirdparty/simdutf` header coverage.
- **Documentation, Licensing & i18n Parity (`SNP-160-07`)**:
  - Updated single-source `VERSION` to `1.6.0` across CMake, `Info.plist`, `metainfo.xml`, `updates.json`, `sonar-project.properties`, Homebrew Formula/Cask, CycloneDX `artifacts/sbom-1.6.0.cdx.json`, and docs/wiki.
  - Synchronized `2,589` active translation entries (`0` unfinished) across `SparkNotePad_en.ts` and `SparkNotePad_id.ts`.

### Removed

- **Pruned Dead `QSimpleUpdater` CPM Dependency (`SNP-160-03a`)**:
  - Removed unused `QSimpleUpdater` submodule, CMake pin, compiler defines, and obsolete translation contexts (`ReleaseManager` natively handles 3-tier update checks).

### Fixed

- Fixed a `CWE-415` double-free in `EncodingDetector::detectUchardet()` when `uchardet` reported an unsupported charset (`std::unique_ptr` RAII deleter).
- Fixed an `ASan+UBSan` `-fsanitize=vptr` downcast in `TailMonitoringManager::onEditorDestroyed()` by keying `m_monitored` on `const QObject *` + `QPointer<ScintillaNext>`, and patched `thirdparty/lexilla/lexers/LexModula.cxx` (`sc.Forward(kl > 0 ? kl : 1)`) to eliminate a `CWE-835` infinite loop hang caught by `G9` libFuzzer on malformed UTF-8 sequences.
- Hardened `.sparkbundle` destination containment (`isPathContained()`) in `SparkTransferManager` with existing-ancestor canonicalization & dangling-symlink rejection, and added a restrictive CSP `<meta>` policy with `addEventListener` handlers in `DeveloperToolsEngine` password-protected HTML output.
- Resolved APFS case-insensitive `#include <version>` collision by naming vendored metadata `thirdparty/simdutf/version.txt`.

## [1.5.5] - 2026-12-06

### ⚡ Release: Scintilla 5.7.0 & Lexilla 5.6.0 Upgrade, 139 Verified Lexers / 181 Profiles, Symbolic `SCE_*` Style Layer & Release Integrity

#### 🆕 Added

- **Single-Source Authoritative Versioning (`G5`)**:
  - Added root `VERSION` (`1.5.5`), generated `sparknotepad/version.h`, parameterized `deploy/macos/info.plist.in` (eliminating unexpanded `${QMAKE_FULL_VERSION}` / `${MACOSX_DEPLOYMENT_TARGET}` placeholders), and read-only Lua metadata table `sparknotepad.{VERSION,SCINTILLA_VERSION,LEXILLA_VERSION,LUA_VERSION,GIT_COMMIT,BUILD_NUMBER}`.
  - Added `tools/verify_versions.py` positive and negative anti-drift gate.
- **Runtime Introspection, UI Alignment & Verification Tooling (`G0`–`G12`)**:
  - Added `cmake/pins.cmake`, `thirdparty/PATCHES.md`, `tools/verify_pins.py`, `tools/check_macos_arch.py`, `tools/lexer_probe`, `tools/profile_probe`, `tools/compare_lexer_catalogs.py`, `tools/gen_profiles.py`, `tools/gate_profiles.py`, `tools/gen_style_names.py`, `tools/bench_155.py`, `tools/gen_sbom.py`, and `tools/check_i18n.py`.
  - Added uniform menu icon normalization (`16x16` `@1x`/`@2x` Retina canvas) and transparent `16x16` alignment spacer column balancing in `ToolbarIconManager::applyToMenu` so all top-level menubar dropdowns, dynamic submenus, and context menus align in vertical columns without jagged label offsets.
  - Added non-GUI libFuzzer target `tests/fuzz/fuzz_lexers.cpp` (`73,964` runs / `0` crashes in local bounded smoke).
  - Added `src/features/LexerStyleHelper.{h,cpp}`, `src/StyleNames.h` (`2,211` `SCE_*` symbols), and `migrations/style-id-map-1.5.5.json` (`0` numeric ID regressions vs `v1.5.0`).
  - Added `TestStyleMigration`, `TestSubstylesKeywords`, `TestInvariantsV155`, and `TestLexerMatrix` to `SparkNotePadTests`.

#### 🔄 Changed

- **Core Engines Upgraded (`G1`)**:
  - Synchronized vendored `thirdparty/scintilla` (`5.6.9 -> 5.7.0`) and `thirdparty/lexilla` (`5.5.5 -> 5.6.0`); retained Lua `5.5.1` + official upstream patches #1–#4.
- **Complete Lexer & Profile Coverage (`G3`)**:
  - Fixed 16 legacy `L.lexer` mismatches and added 52 missing Lexilla `5.6.0` language profiles (`181` audited Lua profiles across all `139` distinct Lexilla lexers).
  - Hardened `KEYWORDSET_MAX = 8` (`0..8`) bounds checking in Lua `SetStyle` and `LexerStyleHelper`, added `LanguageInspectorDock` keyword edit/deduplication/sorting and JSON import/export, and added strictly opt-in substyle lifecycle cleanup.
- **Localization & Documentation Completeness (`G12`)**:
  - Updated `i18n/SparkNotePad_en.ts` and `i18n/SparkNotePad_id.ts` to `2,536` active entries with `0` unfinished strings and `100%` placeholder parity (including new Addendum security/diff/ReDoS/tail diagnostics), and fixed `tools/sync_translations.py` to preserve `vanished`/`obsolete` TS attributes.
  - Synchronized `updates.json` (adding `freebsd`, `freebsd-x64`, and `freebsd-arm64`), `README*.md`, `DOCNOTE.md`, `doc/` guides (`USER_GUIDE.md`, `DEVELOPER_GUIDE.md`, `BUILD_UBUNTU_DEBIAN.md`, `RELEASE_NOTES_v1.5.5*.md`), and all bilingual `wiki/` chapters (`01`–`08`, `Home`, `_Sidebar`, `_Footer`) to `v1.5.5` with corrected GitHub Wiki chapter links and live `PerformanceProfiler` Scintilla/Lexilla/GetLexerCount() telemetry.

#### 🔒 Security & Quality Hardening

- **Recursion Depth & File Descriptor Hardening**:
  - Added explicit recursion depth guards (`kMaxParseDepth` / UI tree depth caps) in `MathEvaluator`, `InlineMathEvaluator`, and `ShortcutCustomizerDialog` (`CWE-674`).
  - Converted post-write `chmod` paths to descriptor-based `::fchmod` (`O_RDONLY | O_NOFOLLOW | O_NONBLOCK`) in `ScintillaNext`, `SparkTransferManager`, and `PosixFileInspector` (`CWE-362`).
  - Consolidated shared fallback theme color lookup into `ThemeManager::resolveColor` and refactored `tests/.clang-tidy` + multi-language `.clang-format` (`Cpp` + `ObjC`) with 0 `clang-tidy`, `flawfinder --minlevel=4`, and `trunk` issues on first-party code.
- **v1.5.5 Security, Data-Safety & 3-OS Parity Addendum**:
  - Closed Lua `5.5.1` `require("debug")` / `require("os")` / `require("io")` cache/preload bypasses (`package.searchers` restricted strictly to `:/languages/*.lua`), eliminated double `luaL_openlibs()` resets in `LuaExtension::InitGlobalScope()`, enforced 3-arg `lua_newstate` (`32 MiB` quota + instruction hook), removed `qFatal` aborts, upgraded `LuaConsoleDock` to UTF-8 `QByteArray`, and migrated `TestLuaSecurity` / `TestLuaSandbox` to live VM execution.
  - Enforced `NetworkSecurityPolicy` strict-offline gate, TLS 1.2+, and `10 MiB` cap in `MarkdownBrowser`.
  - Replaced hardcoded `/bin/bash` in `ExternalToolManager` with `bash -> /bin/sh` resolution for FreeBSD, added contextual POSIX shell quoting against `CWE-78`, and strengthened `ConfigIntegrityGuard` against `-c` subshell/wrapper bypasses.
  - Added constant-time Bearer token validation, `1 MiB` frame caps, and `1..262144` `max_bytes` clamping to `LocalMcpServer` (kept inactive by default until `v1.6.0` Preferences UI).
  - Migrated `AutosaveRecoveryManager` to atomic `QSaveFile` (`0700` dir / `::fchmod 0600`) with per-tab UUID draft isolation from `MainWindow` so untitled `"new 1"` drafts never collide.
  - Added overlapping alternation ReDoS detection (`(a|a)+`) in `RegexSafetyEngine` and updated `FindReplaceDialog::prepareToPerformSearch()` to return `bool` and abort cleanly across all 8 call sites.

#### 🐛 Fixed

- Fixed undefined-behavior `strncpy-param-overlap` in upstream `thirdparty/lexilla/lexers/LexDMIS.cxx` (`LexerDMIS::Lex()`) detected under AddressSanitizer (`G8`).
- Fixed line-splice `-Wcomment` warning in `tests/test_extended_search_parser.h` and unused capture under `UNIT_TESTING` in `src/docks/DocumentMinimapDock.cpp`.
- Fixed macOS and Qt menu icon/text column misalignment across all menubar dropdowns (`File`, `Edit`, `Search`, `View`, `Tools`, `Macro`, `Window`, `Help`) and popup context menus: replaced legacy `SparkNotePad.svg` badge on `File -> New Window` with active icon pack `newfile.svg`, repaired broken `:/icons/save.svg` and `:/icons/wrench.svg` menu icon paths, added `QMenu::icon { width: 16px; height: 16px; }` in `ThemeManager.cpp`, wired `aboutToShow` and `ToolTipTranslucentFilter` menu alignment hooks across `MainWindow`, `RecentFilesListMenuBuilder`, and `SparkNotePadApplication`, and added unit tests in `TestToolbarIconManager`.
- Fixed stale `Q_OS_MACOS` UI fallbacks, `LuaPanicFunction` callback mutability, integer narrowing across Scintilla/Qt boundaries, XXE-safe Expat parsing in `tools/check_i18n.py`, and shellcheck/ruff/yamllint script diagnostics.
- Fixed UTF-8, UTF-16 surrogate pair, and UTF-32 multi-byte sequence splitting across `4 MiB` chunks in `EncodingDetector` & `ScintillaNext::readFromDisk()`, and hardened `writeToDisk()` against short writes and premature target deletion on rename failures.
- Replaced unbounded `O(N*M)` DP diff matrix in `MyersDiffEngine` with bounded iterative linear-space Hirschberg LCS + truncation warning banner in `FileDiffDialog`.
- Completed `Q_OS_FREEBSD` / `__FreeBSD__` parity in `main.cpp`, `MainWindow.cpp` PDF export, `ReleaseManager.cpp` (`freebsd-*`, `QPointer<QWidget>`, `10 MiB` JSON limit), `UpdateDialog.cpp`, and `PerformanceProfiler.cpp` (`sysctlbyname("hw.model")`, `getrusage`).
- Added refcounted parent-directory watching and debounced `QSaveFile` rename re-arming to `TailMonitoringManager`, plus `qApp` null-check & dark-palette row contrast to `SearchResultsDock`.
- Hid the unwired `actionFindInFiles` menu item in `1.5.5` (deferred to `v1.6.0`), fixed `.vscode/settings.json` duplicate `sonarlint.analysisExcludesStandalone` overrides (restoring `i18n/**, **/*.ts, src/stylesheets/**` exclusions) alongside `764`-entry enriched `compile_commands.json`, modernized `.trunk/configs/ruff.toml` `[lint]`, fixed `.github/workflows/*.yml` comment spacing, and resolved remaining `clang-tidy` (182 TUs) & strict `cppcheck` items across test suites (`32` suites / `224` passing cases).

---

## [1.5.0] - 2026-11-20

### 🌟 Release: Full Developer Tools Suite (JSON/XML/HTML/CSS/JS, Encryption, JWT, Radix), Re-Architected Menus, GitHub Primer Markdown Preview & View Enhancements

SparkNotePad v1.5.0 brings a complete, unified Developer Tools suite ported from NotepadMac, re-architected menu ergonomics, GitHub Primer Markdown Safe Live Preview, and extended view control:

#### 🆕 Added

- **Comprehensive Developer Tools Suite (`DeveloperToolsEngine` & `DeveloperToolsDialog`)**:
  - Unified interactive Developer Tools Hub dialog (`Ctrl+Alt+T` / `Ctrl+Cmd+T`) with 5 dedicated functional tabs:
    - **Hash Tools**: 11 cryptographic hash algorithms (MD5, SHA-1, SHA-224, SHA-256, SHA-384, SHA-512, SHA3-224, SHA3-256, SHA3-384, SHA3-512, Keccak-256), file integrity hashing with progress, and side-by-side verification comparison with match status badge.
    - **MIME Tools**: Base64 line-by-line encode/decode, Quoted-Printable (RFC 2045) encode/decode, URL percent-encoding/decoding, and HTML entity encode/decode in a clean 2x4 grid layout with compact 8.5px typography.
    - **Converter Tools**: Radix base converter (bases 2, 8, 10, 16), ASCII <-> Hexadecimal converter with configurable delimiters, and advanced Case Conversion (Title Case, Invert Case, Sentence Case).
    - **Encryption Tools**: HTML Document Protection with 3 distinct operational modes:
      1. JavaScript unescape string injection.
      2. Base64 `atob()` encoding.
      3. Military-grade Password AES-256-GCM encryption with embedded CryptoJS runtime decryption harness.
      - Integrated real-time zxcvbn password strength and entropy evaluation meter.
    - **Developer Tools**: Format and minify for JSON, XML, HTML, CSS, and JavaScript; RFC 7519 JWT Token Inspector with decoded header, payload claims, and expiration dates; UUID v4 generator; and Unix Epoch / ISO-8601 bidirectional converter.
  - Complete layout and ergonomics overhaul of `DeveloperToolsDialog`: compact 8.5px typography, zero clipped button text across all tabs, balanced grids, 940x680 minimum size, and 100% comprehensive localized tooltips on all controls.
  - Added dedicated unit test suite in `tests/test_developer_tools_engine.h` covering all 10 developer tools features.
- **Editor Context Menu Ergonomics**:
  - Inserted mandatory visual separator line between `Select All` and `UPPER CASE` / `lowercase` across all menu configurations and dynamic settings.
- **Perfect GitHub Primer Markdown Safe Live Preview (`mjbvz/vscode-github-markdown-preview-style`)**:
  - Re-engineered preview HTML generator strictly conforming to GitHub Markdown CSS specifications.
  - Eliminated Qt rich text formatting artifacts (`-qt-block-indent`, zero margin resets) and fixed CSS text inheritance across all elements (`p`, `li`, `td`, `th`, `span`, `div`), completely resolving invisible white-on-white text in light themes (`GITHUB`, etc.).
  - Added native GitHub Alert Callout rendering (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`) with official icons, accent borders, and background tints.
  - **Modern GitHub Primer Code Blocks & Pill Header**: Redesigned fenced code block containers with sleek `#0d1117` background, dark file header pill (`#161b22`, `#30363d` border), rounded pill badges (`#21262d`), clean copy action button, and pure monospace typography.
  - **Bash Strict Mode & Terminal Script Execution Guarantee**: Fenced code blocks masked before math expressions to prevent shell variables (`$VAR`, `$$`, `$'...'`) from being corrupted by math regexes; converted curly/smart quotes to ASCII, enforced pure Unix LF, stripped trailing whitespace, and eradicated redundant copy labels, ensuring copied bash commands paste and execute in terminals with 0 syntax errors.
  - **Shields.io SVG Badge Normalizer & Centered Table Layout**: Automatically normalizes Shields.io SVG badges into 2-cell centered HTML tables, completely eliminating Qt rich text line height collapse and vertical badge overlapping.
  - **Sub-Pixel Anchor-Bracketed Scroll Synchronization**: Line anchors registered for headings, code blocks, tables, and list items, with single-shot anchor snapping to keep preview and editor side-by-side aligned without lag.
  - **Massive Document Resilience (100k+ Lines)**: Validated on massive technical documents without CPU spikes, memory leaks, or rendering constraints.
- **macOS Release Packaging Standard (30MB–40MB Standard)**:
  - Pruned unneeded Qt plugins and stripped local symbols (`strip -x`) on binary and staged dylibs, achieving a verified 39MB release DMG with custom background presentation preserved and auto-synced to `/Applications/SparkNotePad.app`.
  - **macOS Font Alias Optimization**: Replaced non-existent `-apple-system` font references with standard `'Helvetica Neue', Helvetica, Arial, sans-serif` across all 30 markdown themes, eliminating a 3.1-second QPA font database rebuild stall on every render.
  - Completely removed "Open in Default Browser" buttons and functions across all preview docks and widgets for maximum security and zero-bloat standalone operation.
- **Re-Architected Top-Level Menu Structure**:
  - Created top-level **Format** menu grouping character set encodings (`ui->menuEncodings`) and newline conversions (`ui->menuEOLConversion`).
  - Relocated **Run & External Execution** from top-level menubar into `Tools -> Run & External Execution` (`Ctrl+Alt+R` / `F5`).
  - Added dedicated **Developer Tools** submenu inside `Tools` with direct actions for formatters, minifiers, encoders, and the Developer Tools Hub (`Ctrl+Alt+T`).
- **Enhanced View & Navigation Toggles**:
  - Added toggle actions in `View` menu for Line Numbers, Code Folding, Indent Guides, Caret Line Highlight, Read-Only mode, and Zoom In / Out / Reset.
- **Redesigned & Theme-Aware Tab Color System (`TabColorManager` & `DockedEditor`)**:
  - Completely re-engineered tab coloring architecture: replaced intrusive border-only styling with a full, theme-aware ADS tab stylesheet preserving background gradients, border-radius (`6px`), active/inactive tab states, and close button hover aesthetics.
  - Implemented 3px solid top accent bar (`border-top: 3px solid <color>`) and soft gradient background tinting (28% active, 14% inactive).
  - Extended support to untitled buffers (`new 1`, `new 2`) using buffer names with automatic persistence migration upon saving.
  - Added real-time palette adaptation via `ThemeManager::themeChanged` and `paletteChanged` listeners.
  - Added interactive `Custom Color...` dialog (`QColorDialog`) and dedicated `Clear Tab Color` action with visual icons.
- **Editor Context Menu Ergonomic Separator**:
  - Added dedicated visual separator between `Select All` and `UPPER CASE` / `lowercase` in the editor right-click context menu, cleanly isolating selection commands from text transformation tools.
- **Developer Tools Hub Layout & Universal Tooltip Overhaul**:
  - Standardized compact button geometry (`font-size: 10px`, `padding: 2px 6px`, `min-height: 24px`, base font `9.5pt`) to eliminate all button label truncation across resolutions and languages.
  - Removed restrictive minimum width constraints and split crowded utility controls into two spacious, balanced rows (`rowJwt` and `rowUuid`).
  - Added comprehensive, informative tooltips (`setToolTip(...)`) across 100% of dialog widgets without exception (buttons, tabs, inputs, checkboxes, spinboxes, and comboboxes).
- **Shields.io Badge Spacing & Paragraph Layout**:
  - Enforced 34px vertical line height and proper margins for paragraphs containing badges and inline images, completely eliminating vertical clipping and overlapping in documents like `SparkleSFTP/README.md`.
- **Complete i18n Localization**:
  - 100% translation coverage for Indonesian (`SparkNotePad_id.ts`, 2,347 strings) and English (`SparkNotePad_en.ts`, 2,376 strings) with 0 unfinished entries, compiled to binary `.qm` packages.
- **Updated Credits, Shortcuts & Translations**:
  - Full updates to `AboutDialog` Credits & Shortcuts tabs with the new hotkeys and attributions.

---

## [1.4.7] - 2026-11-14

### 🌟 Release: Core Engine Upgrade (Scintilla 5.6.9, Lexilla 5.5.5, Patched Lua 5.5.1), System Transfer (.sparkbundle), POSIX File Inspector, 3-Point Encoding Detection & 2025–2026 CVE Security Hardening

SparkNotePad v1.4.7 delivers core engine upgrades, cross-platform workspace mobility, POSIX script diagnostics, large-file encoding resilience, enhanced navigation ergonomics, and comprehensive 2025–2026 CVE security hardening:

#### 🆕 Added

- **Core Engine Upgrade to Scintilla 5.6.9 & Lexilla 5.5.5**:
  - Synchronized Scintilla to **v5.6.9** (Unicode 17 character categories, 40-byte lexeme cache, line-start layout calculation bypass accelerating rendering, change history undo crash fix, and restored XPM autocompletion/marker colors).
  - Synchronized Lexilla to **v5.5.5** (Markdown YAML/TOML/JSON front-matter recognition at file start [#59], HTML/JS nested template literals [#290], regex `/` in `[]` character classes [#377], `$`/`#`/non-ASCII JS identifiers [#371], PHP `$$variable` styling [#2208], SQL `q-string` acceleration [#378], and all 12 memory safety/OOB/hang fixes [#388]).
  - Applied the 4 official post-5.5.1 bug-fix patches to embedded Lua 5.5.1 (`luaO_applyparam` negative shift guard, `lvm.c` NaN `for` loop fix, `lcode.c` `-0.0 - 0` folding prevention, and `lcorolib.c` error message preservation during unwind).
- **System Transfer & Portable Workspace Bundle (`SparkTransferManager` & `TransferBundleDialog`)**:
  - Implemented **File → System Transfer → Export / Import Workspace Bundle (`.sparkbundle`)** enabling seamless migration of preferences, custom themes (QSS), macros, sessions, and Lua/Python user scripts across macOS, FreeBSD, and Linux.
  - Hardened with Zip-Slip path sanitization (`CVE-2026-57233`), path traversal rejection (`CVE-2026-52886`), in-memory SHA-256 HMAC integrity verification (`CVE-2026-52885`), and optional AES-256-CBC encryption.
- **POSIX Shell Inspector & Touch Utility (`PosixFileInspector`)**:
  - Added shebang dialect detection for Bash, Zsh, Dash, Ksh, POSIX sh, Python, Lua, and FreeBSD `rc.d` scripts.
  - Added octal (`0755`/`0600`) and symbolic (`rwxr-xr-x`/`rw-------`) permission formatters.
  - Integrated `FieldPosixPerms` badge in `EditorInfoStatusBar` with one-click executable bit toggle (`chmod +x`).
  - Added File Permissions submenu in MainWindow with **Toggle Executable Bit (chmod +x)** and **Enforce Owner-Only Private Mode (chmod 0600)**.
  - Added precision file touch utility using POSIX `utimes`.
- **Stateless 3-Point `EncodingDetector` & Atomic Large-File Save Guard**:
  - Implemented 3-point sampling (header 16KB, midpoint 16KB, tail 16KB) for robust large-file character set detection via `uchardet`.
  - Added explicit UTF-32 LE/BE BOM support (`\xFF\xFE\x00\x00` and `\x00\x00\xFE\xFF`).
  - Hardened `ScintillaNext::writeToDisk` with atomic saving via private sibling temporary files (`.filename.sparktmp`), `0600` permissions, `fsync()`, original permission mode preservation, and atomic POSIX `rename()`.
- **Multi-Mode `GotoDialog` & Project Tree Safe Rename Preview**:
  - Replaced legacy modal input with multi-mode `GotoDialog` supporting Visual Line:Column, Character Offset (`Line:-Col`), and Document Byte Offset with real-time target position calculation.
  - Implemented safe rename dialog in `FolderAsWorkspaceDock` with path traversal defense, collision detection, and dry-run preview before disk modification.
- **Markdown Live Preview Dedicated Engine & HTML Viewer Deprecation**:
  - Completely removed legacy HTML preview functionality and format toggles; SparkNotePad exclusively standardizes on a dedicated, lightweight, high-performance Markdown live preview engine.
  - Implemented queued asynchronous downloading (`QQueue<QUrl> m_downloadQueue`, 256-entry image cache, 16 concurrent network workers) guaranteeing that all remote online Markdown assets (Shields.io badges, SVGs, documentation diagrams) render completely whenever connected to the internet.
  - Added reactive document layout dirty tracking (`markContentsDirty`) ensuring newly retrieved remote images dynamically trigger geometry recalculation and viewport repaint without requiring manual scroll interaction.
- **Visual Polish & Credits Color Fix**:
  - Resolved `%2` placeholder index bug in `AboutDialog` Credits tab where raw color code `#0550ae` erroneously showed up as the section title.
  - Stripped hardcoded `#0550ae` on inline/block math equations in Markdown preview so equations dynamically adapt to active light/dark themes.
- **14-Pillar Code Quality & SonarLint/Clang-Tidy Remediation**:
  - Resolved clang-tidy braces around statements, virtual override visibility, and move semantics across `EditorInfoStatusBar`, `QuickFindWidget`, `StatusLabel`, and `FocusWatcher` with 0 linter errors.
- **macOS Lightweight DMG Packaging Standard**:
  - Packaged and verified build/SparkNotePad-v1.4.7-x64.dmg (40M, 40,652,861 bytes) with custom background, layout preset `.DS_Store` (680x440), and verified CRC32 checksum.
- **Localization & Translation Synchronization**:
  - Fully synchronized English (`i18n/SparkNotePad_en.ts`) and Indonesian (`i18n/SparkNotePad_id.ts`) translation catalogs with 2,247 strings, 100% completion, and strict EYD V / PASTI compliance.

#### 🛡️ Security Hardening (2025–2026 CVE Audit)

- **CVE-2026-42214 Immunity**: Eliminated arbitrary Lua code injection via filename extensions by passing all parameters through the Lua C stack (`lua_pushlstring`) and keeping unsafe system/OS/IO packages stripped.
- **CVE-2026-48778, CVE-2026-48800, CVE-2026-52885 Immunity**: Enforced in-memory SHA-256 HMAC integrity validation and atomic disk writes with `0600` permissions.
- **CVE-2026-52886 & CVE-2026-57233 Immunity**: Strict canonicalization of all archive and session paths via `weakly_canonical` / `canonicalFilePath` with Zip-Slip traversal rejection.
- **CVE-2026-54758, CVE-2026-85279, CVE-2026-86054, CVE-2026-5525 Immunity**: Zero fixed-size stack buffers in core codebase; all string parsing uses bounded `QString` and `std::string`.
- **CVE-2026-77605 & CVE-2026-25926 / CVE-2026-38972 Immunity**: Absolute path resolution for external system utilities (`/usr/bin/open`, `/usr/bin/xdg-open`), strictly prohibiting execution of sibling scripts from project trees or dynamic library loading from CWD.
- **CVE-2025-14575 & CVE-2026-20841 Immunity**: Minimum TLS 1.2+ enforcement and strict Markdown preview URI scheme whitelisting.
- **Automated Regression Test Suite**: Added `tests/test_v147_features.h` containing 9 comprehensive test cases verifying all new features and CVE regressions.

---

## [1.4.6] - 2026-11-10

### 🌟 Release: 41 New Modern Toolbar Icon Packs (69 Total Built-in Suites), Context Menu Ergonomics, General Preferences Options, WCAG 2.1 Syntax Highlighting Overhaul & Standard 30MB–40MB DMG Packaging

SparkNotePad v1.4.6 delivers major enhancements across visual customization, editor context menu ergonomics, general preferences options, WCAG 2.1 contrast mathematical safety for syntax highlighting, and canonical 30MB–40MB macOS DMG packaging over version 1.4.5:

#### 🆕 Added

- **41 New Toolbar Icon Packs (69 Total Built-in Multi-Resolution Suites)**:
  - Multiplied the icon library from 28 packs in v1.4.5 to 69 complete built-in suites (16x16, 20x20, 24x24, 32x32, 48x48, 64x64):
    - 11 Thematic Suites: `royal_blue`, `notepad_pro`, `pastel`, `fluent_modern`, `macos_bigsur_modern`, `dark_neon_pro`, `macos_glass`, `modern_flat_colorful`, `glossy_3d_skeuomorphic`, `retro_8bit_pixel`, `sketchy_doodle`.
    - 30 Modern Suites: `01-macos-big-sur`, `02-windows-11-fluent`, `03-arc-browser-glow`, `04-nordic-frost-minimal`, `05-dracula-cyber-neon`, `06-catppuccin-macchiato`, `07-tokyo-night-storm`, `08-synthwave-80s`, `09-monokai-pro-vivid`, `10-solarized-accent`, `11-retro-commodore-64`, `12-retro-win95-classic`, `13-matrix-phosphor-green`, `14-gameboy-nostalgia`, `15-pixel-dungeon-rpg`, `16-claymorphism-3d`, `17-skeuomorphic-leather-brass`, `18-neu-brutalism-bold`, `19-isometric-voxel-3d`, `20-origami-paper-fold`, `21-cyberpunk-2077-yellow`, `22-lofi-aesthetic-grain`, `23-vaporwave-pastel-sunset`, `24-astronomy-deep-space`, `25-botanical-nature-green`, `26-blueprint-schematic`, `27-chalkboard-handdrawn`, `28-gouache-art-paint`, `29-stained-glass-mosaic`, `30-swiss-minimal-3d`.
  - Pristine Notepad++ Classic clean standard: zero floor drop shadows, halos, gray background tiles, or embossed borders, with 18% breathing margins preventing clipping on Retina displays.
  - Permanent Dark Toolbar Invariant (`#21252b`) locked across all themes and appearance modes to preserve icon contrast.
- **Editor Context Menu Ergonomics**:
  - Added **Paste & Match Style** (`pasteAndMatchStyle`, `Cmd+Alt+Shift+V` / `Ctrl+Shift+V`) to strip external formatting and match current editor indentation.
  - Added **Search on Google** (`searchOnGoogle`, `Cmd+Alt+G` / `Ctrl+Alt+G`) to query selected text or word under cursor in default system browser.
  - Streamlined case conversion to direct **UPPERCASE** and **lowercase** actions without multi-tier submenus.
- **General Preferences Options**:
  - Added option to Enable / Disable Character Encoding Auto-detection (`enableEncodingAutoDetection`).
  - Added option to Enable / Disable Save All Confirmation dialog (`enableSaveAllConfirmation`).
- **WCAG 2.1 Contrast Safety & Syntax Highlighting Overhaul**:
  - Integrated WCAG 2.1 relative luminance and contrast calculations (0.2126*R + 0.7152*G + 0.0722*B) guaranteeing minimum 4.0:1 contrast ratio across all 70+ themes.
  - High-visibility Gold Badges (`#FFD700`, bold) for TODO, FIXME, BUG, HACK, NOTE.
  - Warm golden amber for string escape sequences (`\n`, `\t`, `\xHH`).
  - Theme-synchronized rounded border box indicator for SmartHighlighter word occurrences.
- **Markdown Live Preview & Engine Architecture Overhaul**:
  - Deep research and integration of industry-standard patterns from markedjs, markdown-it, stackedit, editor.md, milkdown, and GitHub Flavored Markdown (GFM).
  - Consolidated and deduplicated callout rendering into `MarkdownPreviewEnhancer::enhanceCallouts`, eliminating duplicate implementations across docks and tabs.
  - Implemented GitHub Alert Admonitions (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`) with high-contrast icons, tinted backgrounds, and accent borders.
  - Added interactive Table of Contents generator (`[TOC]` / `{:toc}`) with hierarchical navigation and automatic heading slug anchors.
  - Added automated heading slug generation (`<h1 id="...">`) to support deep linking and TOC navigation.
  - Added emoji shortcodes expansion (e.g., `:rocket:`, `:sparkles:`, `:white_check_mark:`, `:fire:`, `:star:`, `:memo:`, `:100:`, etc.) with code block protection.
  - Added keyboard shortcut chips `[[Key]]` -> `<kbd>Key</kbd>`.
  - Harmonized `copyHtml()`, `openInBrowser()`, and `DocumentExportManager::markdownToHtml` to ensure exported HTML and clipboard contents contain full math, mermaid diagrams, task lists, footnotes, and callout enhancements.
  - Fixed compilation database generation (`compile_commands.json`) with 685 synchronized header entries, resolving 945+ IDE linter errors and SonarLint language server issues.

#### 🔧 Changed & Improved

- **Canonical 30MB–40MB macOS DMG Packaging & Qt 6.2 Hardening**:
  - Calibrated release DMG packaging to 36MB–39MB across Qt 6.2–6.12 while retaining universal Qt libraries and core rendering plugins (`libqsvg`, `libqsvgicon`, `libqgif`, `libqico`).
  - Packaged via canonical native `hdiutil` with custom retina background, layout preset `.DS_Store` (680x440), and verified CRC32 checksum.
  - Implemented `scripts/deploy-mac-bundle.sh` with architecture-aware `otool` header normalization and duplicate-slice deduplication resolving Qt 6.2 `macdeployqt` parsing errors on modern Xcode 15/16 macOS runners.
  - Configured `INSTALL_RPATH "@executable_path/../Frameworks"` in `cmake/PackagingMac.cmake` and enforced `LC_RPATH` + `@rpath` linkage verification in `scripts/deploy-mac-bundle.sh` to prevent Qt 6.2 `no LC_RPATH's found` launch failures.
  - Protected Qt plugins and frameworks from over-aggressive stripping, restricting symbol stripping to the main application executable only.
  - Added early headless `--version` / `-v` interceptor in `src/main.cpp` guaranteeing clean execution without display server initialization.
  - Fixed MOC preprocessor `#include <QObject>` in `src/widgets/FadingIndicator.cpp`.
- **Context Menu Noise Reduction**:
  - Removed Run and Bash encode/decode actions from right-click context menu for cleaner ergonomics.
- **Modern Split View Tab Coloring & Zero Theme Clash Architecture**:
  - Eliminated legacy hardcoded peach/orange borders and unsightly dark metallic gradients in split mode by setting `ads::CDockManager::DisableStylesheet, true` and unifying all tab and dock area styling exclusively through `ThemeManager`.
  - Implemented modern, theme-adaptive dual-state visual hierarchy for split editor panes:
    - **Active Tab in Focused Split Pane**: Seamless editor card background (`%5`), vibrant theme accent top border (`2px solid %6`), bold primary text (`%2`, weight 600), and seamless bottom merge into the editor viewport.
    - **Active Tab in Unfocused Split Pane**: Matching editor card background (`%5`), refined subtle indicator line (`2px solid %12`), and legible primary text (`%2`, weight 500), guaranteeing zero theme clash and optimal contrast across all light, dark, and custom palettes.
    - **Inactive Tabs**: Harmonized container background (`%1`), secondary text (`%4`), with smooth hover state (`%3`, text `%2`).
    - **Splitter Separators (`ads--CDockSplitter::handle`)**: Clean 1px theme border (`%3`) with interactive accent hover illumination (`%6`).
    - **Tab Close Button & Tab Bar Plus Button**: Modernized SVG iconography matching theme modes with soft coral hover highlight (`rgba(235, 87, 87, 0.25)`).
- **Auto-Completion UX & Non-Intrusive Defaults**:
  - Auto-completion disabled by default (`autoCompletion = false`) in `ApplicationSettings.cpp` to prevent disruptive popups during normal typing.
  - Cleared aggressive auto-fill triggers (`autoCSetFillUps("")`), preventing accidental candidate insertions when typing spaces or parentheses.
  - Enforced `autoCSetChooseSingle(false)`, `autoCSetAutoHide(true)`, and calibrated word trigger threshold to 3 characters minimum with large-file protection guards.
- **Theme Renaming & Brand Consistency ("NotepadNext" -> "SparkNotepad")**:
  - Harmonized default light theme palette identifier and family to `sparkNotepad` ("SparkNotepad Default") with automatic backward compatibility for legacy `notepadNext` settings keys.
  - Updated toolbar icon pack branding and reset actions across the user interface.
- **Markdown & HTML Live Preview Lifecycle Hardening**:
  - Synchronized dock visibility with active editor lifecycle in `MainWindow`: closing tabs or switching away from Markdown/HTML files automatically hides `markdownSafePreviewDock` when auto-show is enabled.
  - Immediately hides the preview dock when all documents are closed (`editor == nullptr`).
- **Rendering & Memory Performance Optimizations**:
  - Eliminated repetitive Scintilla IPC queries inside `HighlightedScrollBar::paintEvent` by precomputing track geometry, arrow heights, and total line counts outside the tick mark rendering loops.
  - Replaced regular-expression word-splitting allocations (`split(QRegularExpression)`) in `MarkdownSafePreviewDock` with an ultra-fast linear zero-allocation word counter.
  - Added early fast-path detection in `MarkdownPreviewEnhancer` to skip markdown regex pipelines for plain text without special tokens, and guarded against large-file preview memory spikes.
- **14-Pillar Code Quality & Multi-Linter Remediation**:
  - 100% clean passes across `clangd`, `trunk check` (`cppcheck-qt`, `clang-format`, `ruff`, `shellcheck`), and `ctest`.
  - Resolved dynamic linker dependencies (`libz3.5.3.dylib`), refreshed compilation database (`compile_commands.json`), and validated IDE diagnostics.
- **Comprehensive Multi-Build updates.json & Force-Update Delivery Engine**:
  - Upgraded `updates.json` to v1.4.6 covering the full build matrix: macOS Apple Silicon (arm64) and Intel (x86_64) across Qt 6.2–6.12, Linux Debian/Ubuntu (.deb) and RedHat/Fedora (.rpm) packages for both x86_64 and aarch64 architectures, and POSIX default editor scripts.
  - Activated mandatory force update (`force-update: true`, `mandatory: true`, `minimum-supported-version: "1.4.6"`) across all builds to guarantee security, stability, and zero regressions for all previous versions.
  - Upgraded `ReleaseManager` with a 3-tier update check pipeline (Tier 1: unmetered direct `updates.json` with hardware architecture awareness; Tier 2: official GitHub REST API with ETag caching; Tier 3: HTTP redirect location fallback).
  - Enhanced `UpdateDialog` with prominent red/amber mandatory update badge, direct platform-specific package download link, and force update status messaging.

---

## [1.4.5] - 2026-11-08

### 🌟 Major Release: Closed Tab Stack, Tab Color Tagging, Crash Recovery, Extended Search, PDF Export, Mermaid/LaTeX Preview, Developer Tools, Corresponding Switcher, EditorConfig, Clipboard History & Quick Switcher

SparkNotePad v1.4.5 is a major feature release delivering 12 primary architectural pillars inspired by modern IDE standards and power-user workflows:

#### 🆕 Added

- **Closed Tab Stack & Reopen Closed Tab (`Ctrl+Shift+T` / `Cmd+Shift+T`)**:
  - Implemented `ClosedTabsManager` maintaining a resilient FIFO stack of up to 50 recently closed document tabs.
  - Automatically preserves and restores caret position, line scroll ratio, text encoding, EOL mode, language syntax styling, and tab color tags.
  - Context menu and File menu actions for instant tab restoration.
- **Tab Color Tagging & Grouping**:
  - Implemented `TabColorManager` providing 8 accessible color presets (Red, Orange, Yellow, Green, Cyan, Blue, Purple, Magenta) with high-contrast borders.
  - Full tab bar visual indicator integration and persistent state across app restarts via `ApplicationSettings`.
- **Autosave & Crash Recovery Manager (10s Interval, Strict 0600 POSIX Permissions)**:
  - Implemented `AutosaveRecoveryManager` writing background snapshots every 10 seconds for modified documents.
  - Protected with strict `0600` POSIX file permissions and SHA-256 integrity checksums.
  - Interactive `CrashRecoveryDialog` enabling selective document restoration or discard on startup after unexpected shutdowns.
- **Extended Search Escape Sequence Engine**:
  - Implemented `ExtendedSearchParser` supporting `\xHH` (hexadecimal byte), `\dDDD` (decimal byte), `\0` (NUL byte), `\b` (backspace), `\f` (form-feed), and `\v` (vertical tab).
  - Integrated into Find/Replace Dialog and Quick Find Widget in Extended Search mode.
- **100+ Lexers Audit & Modern Language Expansion (129 Total Languages)**:
  - Added new native Lua/Lexilla syntax lexers: Crystal (`.cr`), Cangjie (`.cj`), LLVM IR (`.ll`), JSON5 (`.json5`).
  - Modernized keyword definitions for C23 (`_BitInt`, `constexpr`, `nullptr`), Rust 2024 (`gen`, `async gen`), Swift 6 (`consuming`, `borrowing`, `sending`), and TypeScript 5.8.
- **Native Markdown / HTML / PDF Export Pipeline**:
  - Implemented `DocumentExportManager` with native Qt 6 `QPrinter` / `Qt6::PrintSupport` and Pandoc fallback engine.
  - Interactive `ExportOptionsDialog` supporting custom page sizes (A4, Letter, Legal), orientation, margins, and embedded CSS styling.
- **Markdown Preview Enhancements (30 Themes, markdown-it Formatting, Mermaid Diagrams & LaTeX Math Formulas)**:
  - Integrated 30 classless CSS preview themes (`GITHUB`, `GITHUB-DARK`, `ALMOND`, `AWSM`, `AXIST`, `BAMBOO`, `BULLFRAME`, `HOLIDAY`, `KACIT`, `LATEX`, `MARX`, `MINI`, `MODEST`, `NEW`, `NO-CLASS`, `PICO`, `RETRO`, `SAKURA`, `SAKURA-VADER`, `SEMANTIC`, `SIMPLE`, `STYLE-SANS`, `STYLE-SERIF`, `STYLIZE`, `SUPERSTYLIN`, `TACIT`, `VANILLA`, `WATER`, `WATER-DARK`, `WRIT`) based on `cleanrmd` / `simov/markdown-viewer`.
  - Comprehensive format detection regex: `\.(?:markdown|mdown|mkdn|md|mkd|mdwn|mdtxt|mdtext|text)(?:#.*|\?.*)?$` for Markdown and `\.(?:html|htm|shtml|xhtml|xht|dhtml)(?:#.*|\?.*)?$` for HTML.
  - Complete `markdown-it` format support: GFM tables, interactive task lists (`- [ ]`, `- [x]`), strikethrough (`~~text~~`), highlight (`==text==`), subscript (`~text~`), superscript (`^text^`), insert (`++text++`), footnotes (`[^1]`), protected code blocks, Mermaid diagrams, and LaTeX math.
  - Two-Way SyncScroll matching Scintilla editor line ratios with Markdown preview viewport.
- **Developer Tools Suite**:
  - Implemented `DeveloperToolsEngine` in Tools menu: JSON Prettify & Minify, URL Encode & Decode, Unicode Escape & Unescape, UUID v4 generator.
  - Interactive `TimestampConverterDialog` converting Unix Epoch timestamps (seconds/milliseconds) to human-readable UTC and Local ISO formats with copy helpers.
- **Scrollbar Navigation Markers & Corresponding Header/Source Switcher (`F4` / `Alt+O`)**:
  - Implemented `CorrespondingFileSwitcher` supporting instant bidirectional toggle between C/C++ header (`.h`, `.hpp`, `.hxx`) and source (`.c`, `.cpp`, `.cxx`), and TypeScript/JavaScript source and test files (`.test.ts`, `.spec.ts`).
  - Added `ScrollbarNavigationMarkers` tracking bookmark lines and search match highlights on the scrollbar track.
- **Native `.editorconfig` Automatic Parser & Enforcement**:
  - Implemented `EditorConfigParser` supporting `indent_style`, `indent_size`, `tab_width`, `end_of_line`, and `root = true` parent directory traversal.
  - Automatic indentation and newline enforcement when loading project files.
- **Clipboard History Dock & Character Info Dock**:
  - Implemented dockable `ClipboardHistoryDock` tracking recent clipboard history (FIFO queue of 20 items), search filtering, and one-click editor insertion.
  - Implemented dockable `CharacterInfoDock` displaying real-time Unicode glyph preview, code point `U+XXXX`, Unicode character name, category, UTF-8/16/32 hex, and HTML entities.
- **Fuzzy Quick Switcher (`Cmd+P` / `Ctrl+P`) & Document Minimap Dock**:
  - Implemented Spotlight-style frameless `QuickSwitcherDialog` with subsequence fuzzy matching scoring open tabs and recent files.
  - Implemented `DocumentMinimapDock` providing a lightweight overview minimap with viewport tracking and a >50 MB large file safeguard.
  - Added native macOS Dock recent documents integration via `MacServicesHandler::updateDockRecentMenu`.
- **Aksara Toolbar Icon Pack Suite (28 Packs Total) & Menu Ergonomics**:
  - Integrated 10 curated Aksara toolbar icon packs (340 vector SVGs and 32-bit PNGs): `aksara-arch-linux`, `aksara-elementary-os`, `aksara-icon-pack-rounded`, `aksara-macos-bigsur`, `aksara-npp-vista`, `aksara-npp-win10`, `aksara-npp-win11`, `aksara-npp-xp`, `aksara-ubuntu-yaru`, `aksara-vista-aero`.
  - Registered packs in `toolbar_icons.qrc` and `ToolbarIconManager.cpp`, maintaining 28 built-in toolbar icon packs with robust alias normalization and unit test coverage.
  - Streamlined Themes & Tools menus: relocated Toolbar Icon Size above Toolbar Icon Packs in Themes, moved Customize Toolbar into the Tools menu (`Tools > Customize Toolbar Buttons...`), and removed Open Custom Icon Pack from the menubar.

#### 🛠️ Fixed & Hardened

- **Permanent Dark Mode Toolbar Background Invariant Across All Modes & Themes**:
  - Re-architected toolbar styling in `ThemeManager.cpp` and `MainWindow.cpp`, eliminating invalid Qt Style Sheet syntax (`:not(...)` and `!important`) and removing `setAutoFillBackground(true)` to lock `#mainToolBar` and `QToolBar` permanently to dark charcoal `#21252b` across all themes (light, dark, auto).
  - Preserved pastel icon contrast on permanent dark toolbar background without Qt QSS parser warnings or native Cocoa window bleed-through.
- **Canonical IANA Media Types Registry Integration (100+ MIME Types)**:
  - Grounded `SparkNotePad-Default-Editor.sh` and `SparkNotePad-Default-Editor-Linux.sh` in the official IANA Media Types registry (`https://www.iana.org/assignments/media-types`).
  - Expanded macOS LaunchServices (`duti`) associations and Linux `xdg-mime` definitions to cover 100+ text, data, schema, and developer formats (`.json5`, `.jsonc`, `.jsonl`, `.ndjson`, `.geojson`, `.webmanifest`, `.graphql`, `.vtt`, `.srt`, `.ics`, `.vcf`, `.dot`, `.bib`, `.sty`, `.cls`, `.nim`, `.d`, `.hs`, `.ml`, `.desktop`).
  - Synchronized `deploy/linux/SparkNotePad.desktop` with complete IANA MIME type specifications.
- **Strict Lightweight macOS DMG Packaging Standard (< 35MB Ceiling)**:
  - Hardened `scripts/package-dmg.sh` and `cmake/PackagingMac.cmake` to strip binary symbols (`strip -x`), eradicate unused Qt 6 frameworks (`QtPdf`, `QtQml`, `QtQuick`, `QtVirtualKeyboard`), and verify that final DMG remains strictly between 30MB and 34MB (hard limit: 35MB).
  - Preserved drag-and-drop presentation layout with pre-baked `.DS_Store`, 680x440 window bounds, and high-DPI background artwork.
- **SonarLint & Clang-Tidy Static Analysis Resolution**:
  - Resolved all SonarLint/SonarQube diagnostics across `MainWindow.cpp`, `MarkdownSafePreviewDock.cpp`, `MarkdownSafePreviewDock.h`, and `ThemeManager.cpp` (`cpp:S6004`, `cpp:S6177`, `cpp:S5350`, `cpp:S3358`, `cpp:S1448`).
  - Passed universal syntax and linter checks with 0 errors across `shellcheck`, `markdownlint`, and `cppcheck`.
- **14-Pillar Quality Verification Gate**:
  - Verified 0 errors across `cppcheck`, `clangd --check`, `lint-check.sh`, and unit test suite `SparkNotePadTests`.
  - Built strictly with standard CMake Unix Makefiles without Ninja.

---

## [1.4.0] - 2026-11-07

### 🚀 Line Spacing, Enriched Tab Tooltips, Fuzzy Search, Batch Macros, MCP Server & 2025–2026 Security Hardening

SparkNotePad v1.4.0 introduces essential productivity features inspired by Nextpad++ research and modern editor capabilities, while fortifying system security against 2025–2026 vulnerabilities:

#### 🆕 Added

- **Configurable Line Spacing (Extra Ascent & Descent)**:
  - Added user-customizable extra ascent and extra descent (0–30 px) under Preferences > Margins/Padding.
  - Implemented `ScintillaNext::setExtraLineSpacing()` using Scintilla's `SCI_SETEXTRAASCENT` and `SCI_SETEXTRADESCENT`.
  - Dynamic live propagation across all open editors via `EditorManager`.
- **Enriched Tab Tooltips with Metadata Inspection**:
  - Implemented `DockedEditor::buildEnrichedToolTip()` displaying full canonical file path, file size on disk, line count, character length, text encoding (`UTF-8`, `UTF-16`, etc.), EOL format (`CRLF`, `LF`, `CR`), and last modified timestamp.
  - Live tooltip updates triggered on buffer modifications, save points, and file renames.
- **Non-Backtracking Fuzzy Subsequence Search Engine**:
  - Added `RegexSafetyEngine::buildFuzzySubsequencePattern()` converting loose search strings into linear, non-backtracking regex patterns (`[^char]*char...`).
  - Added Fuzzy Match option in both Find & Replace Dialog (`checkBoxFuzzy`) and Quick Find Widget (`buttonFuzzy` `~`).
  - Fully integrated into `Finder` search engine.
- **Batch Macro Execution Across All Open Documents**:
  - Added execution scope selector to Macro Run Dialog: "Current Document" or "All Open Documents".
  - Executes recorded macros sequentially across all tabs in a single invocation.
- **High-Integrity Local Loopback MCP Server (`Opt-In UI Slated for v1.6.0`)**:
  - Loopback-only JSON-RPC backend (`LocalMcpServer`) bound to `127.0.0.1` (`list_open_tabs`, `read_active_tab`); fortified in `v1.5.5` with constant-time Bearer token auth and `1 MiB` / `max_bytes` bounds while kept inactive by default until `v1.6.0` Preferences UI wiring.
- **One-Click Debug Diagnostics Clipboard Copy**:
  - Help > Debug Info (`actionDebugInfo`) copies full runtime configuration, Scintilla 5.6.9, Lexilla 5.5.5, Lua 5.5.1, Qt version, and OS details directly to the system clipboard.

#### 🛡️ Security Hardening (2025–2026 CVE Mitigations)

- **CVE-2026-20841 (Dangerous URI Protocol & Shell Hijacking Mitigation)**:
  - `NetworkSecurityPolicy::isSafeUriScheme()` blocks exploitation via malicious URI schemes (`ms-office:`, `cmd:`, `powershell:`) and direct executable execution.
- **CVE-2026-16762 (XML/JSON Nesting Depth & Parser Stack Overflow DoS Mitigation)**:
  - `ConfigIntegrityGuard::isPayloadStructureSafe()` bounds XML element nesting depth to 32 levels and caps payload size at 10 MB to prevent XML entity expansion and parser recursion crashes.
- **CVE-2026-48778 & CVE-2026-48800 (External Tool Command Tampering Mitigation)**:
  - `ConfigIntegrityGuard::isExternalCommandSafe()` blocks unauthorized privilege escalation (`sudo`, `pkexec`, `doas`) and shell pipe chaining in external tool definitions.
  - Enforces strict `0600` owner-only file permissions on session and configuration files.

#### 🌐 Localization

- Updated `i18n/SparkNotePad_en.ts` and `i18n/SparkNotePad_id.ts` with 12 new translation keys.
- Compiled `.qm` catalogs with 1,862 finished translations (0 unfinished).

---

## [1.3.9] - 2026-11-07

### ⚡ Scintilla 5.6.9 & Lexilla 5.5.5 Engine Upgrade, Default Language Setting, Qt 6.2 LTS Compatibility, Linux ARM64 Matrix & 14-Pillar Hardening

SparkNotePad v1.3.9 is a major foundational milestone consolidating all architectural evolutions from v1.3.8 to v1.3.9. It upgrades the core editing subsystem to Scintilla 5.6.9 and Lexilla 5.5.5, resolves algorithmic regular expression vulnerabilities, adds user-configurable default language preferences, expands Markdown front-matter syntax styling, restores complete Qt 6.2 LTS compatibility (macOS Catalina & Ubuntu 20.04), establishes a 50+ binary release matrix with native Linux ARM64 packaging, and passes rigorous 14-pillar static analysis and code review:

#### 🆕 Added

- **Official Scintilla 5.6.9 & Lexilla 5.5.5 Core Integration**:
  - Upgraded embedded Scintilla engine from 5.6.7 to **5.6.9** (official upstream release from `scintilla.org`) in `thirdparty/scintilla` (160 files updated, 3,206 insertions).
  - Upgraded embedded Lexilla lexer library from 5.5.4 to **5.5.5** (official upstream release from `scintilla.org`) in `thirdparty/lexilla`.
  - Regenerated Qt wrapper interface (`ScintillaEdit.cpp` and `ScintillaEdit.h`) via upstream `WidgetGen.py`.
  - Full Unicode 17 character category mapping and case conversions.
  - Restored full-color rendering for XPM images.
  - Accelerated line-start position queries by skipping unnecessary line layout calculations during rapid scrolling.
  - Expanded cached lexeme buffer from 30 to 40 bytes for large identifiers and SQL query columns.
- **Markdown Front-Matter Syntax Highlighting**:
  - Implemented 3 new Lexilla 5.5.5 style definitions in `src/languages/markdown.lua`:
    - `SCE_MARKDOWN_FRONT_MARK` (ID 22): Boundary delimiters for YAML (`---`), TOML (`+++`), and JSON (`{}`) front matter.
    - `SCE_MARKDOWN_FRONT` (ID 23): Front matter body and property values.
    - `SCE_MARKDOWN_FRONT_KEY` (ID 24): Front matter property keys and attributes.
- **Default Language Setting for New Documents**:
  - Added `DefaultLanguage` configuration key to `ApplicationSettings` (defaulting to `"Text"`).
  - Added "Default Language" dropdown to Preferences > Editor (`PreferencesDialog`), populated with all supported languages.
  - Automatically applies the user's preferred language when creating new untitled documents.
- **Enhanced Lexer Capabilities**:
  - HTML & JavaScript: Support for `$`, `#`, non-ASCII identifiers, and nested template literals.
  - PHP: Support for variable variables (`$$var`) styling as `SCE_HPHP_VARIABLE`.
  - SQL: Enhanced Oracle complement quote resolution (`GetQuoteComplement`).
- **Multi-Architecture Linux ARM64 & x64 Release Matrix (50+ Distribution Binaries)**:
  - Added native Linux ARM64 (`aarch64`) packaging for Ubuntu, Debian, and RPM distributions across Qt 6.8, 6.10, 6.11, and 6.12.
  - Restored macOS Catalina (Qt 6.2 LTS) and Ubuntu 20.04 LTS (Qt 6.2 LTS) matrix runners.
  - Immediate publishing of release assets per job completion without waiting for whole matrix completion.
  - Prioritized x64 build pipeline execution.
  - Pinned canonical default release artifact to Qt 6.5 LTS.
- **About Dialog Overhaul & Dynamic Metadata Architecture**:
  - Release Tag dynamically parameterized with `APP_VERSION` so it always links to `v1.3.9` without stale hardcoded tags.
  - Updated Scintilla 5.6.9 and Lexilla 5.5.5 labels across About, Maintainer, and Diagnostics tabs.
  - Synchronized clipboard system info diagnostics copy to reflect Scintilla 5.6.9 and Lexilla 5.5.5.
  - Explicitly recognized `NotepadNext-MacOS` (`@alsyundawy`) as the ancestral macOS port repository.

#### 🛡️ Security & Bug Fixes

- **Infinite-Loop Regex Replace-All Fix (CWE-835 / DoS)**:
  - Fixed application hang and event loop freeze in `Finder::replaceAll` (`src/Finder.cpp`) when matching zero-length regular expressions (`^`, `$`, `\b`, lookarounds).
  - Enforced forward cursor progression using `editor->positionAfter()`.
- **Search & Replace Dialog State Invariant Fix**:
  - Automatically unchecks and disables backwards direction searching when Regular Expression search mode is selected in `FindReplaceDialog.cpp`.
- **Lexilla Memory Safety Hardening**:
  - Mitigated out-of-bounds write vulnerabilities (CWE-787) in DMIS, Perl here-doc delimiters, Raku, TCMD, and TeX lexers.
  - Mitigated out-of-bounds read vulnerabilities (CWE-125) in Ruby and X12 lexers.
  - Fixed preprocessor macro invocation crash in C++ lexer and deep nesting recursion crash in Visual Prolog lexer.
- **Qt 6.2 LTS Stability & Backward Compatibility**:
  - Replaced `QTimeZone::UTC` with universal `QTimeZone::utc()` in `TokenForensicUtils.cpp` for Qt 6.2+ support.
  - Replaced `QLatin1StringView` with `QLatin1String` in `MainWindow.cpp` and `TabsQuickActionsBar.cpp`.
  - Removed redundant inline specifiers in `TabsQuickActionsBar.h`.
  - Implemented `parseColor` fallback for Qt < 6.4 where `QColor::fromString` is absent.
  - Guarded Qt 6.4+ cryptographic APIs in `HashIntegrityManager.cpp`.
- **macOS DMG Packaging & Aesthetic Polish**:
  - Eliminated unstyled `--skip-jenkins` fallback in CI so DMG always builds with official background, icon, and 680x440 geometry.
  - Pruned bloatware Qt frameworks (`QtPdf`, `QtQml`, `QtQuick`, `QtVirtualKeyboard`) from DMG bundles, saving ~15 MB.
  - Verified local DMG generation: `build/SparkNotePad-v1.3.9-x64.dmg` (33 MB) valid and verified with `hdiutil`.

#### 🔧 Code Quality, i18n & 14-Pillar Verification

- 100% bilingual translation parity (1,850 finished, 0 unfinished) across Indonesian and English catalogs.
- Zero warnings across `clangd --check`, `cppcheck` (152 `src/` files), `clang-tidy`, and SonarLint.
- Strict Unix Makefiles compilation enforcement with controlled `-j2` concurrency (Ninja permanently prohibited).
- 51/51 unit tests passed in `SparkNotePadTests`.
- 100% parity across Python 3.14 and 3.15 environments (73 identical modules).

---

## [1.3.8] - 2026-11-02

### 🎨 Toolbar Icon Packs Suite (22 Built-In Vector & Bitmap Packs), High-DPI Retina Scaling & Dark Mode Luminance Adaptation

SparkNotePad v1.3.8 features an extensive toolbar personalization architecture with 22 curated icon packs, native vector SVG scaling, multi-resolution `@2x` Retina pixmaps, and intelligent dark-mode luminance tone mapping:

#### 🆕 Added

- **22 Built-in Toolbar Icon Packs**:
  - **Modern Ribbon (Default)** (`modernRibbon`): High-DPI 20x20 monoline vector SVG suite with refined contours (Default).
  - **Microsoft Fluent UI (Win 11)** (`fluentUi`): Microsoft Fluent Design vector and bitmap iconography suite.
  - **Windows 11 (Fluent 2)** (`windows11`): Microsoft Fluent Design System 2 with rounded geometry from Directory Opus 32px iconography.
  - **Windows 7 (Aero Glass)** (`windows7`): Authentic Windows 7/8 Aero Glass Azure suite rebuilt from UltimateDesktops sprite sheet with translucent cyan glass gradients and polished chrome borders.
  - **Windows XP (Luna Classic)** (`windowsXp`): Authentic Windows XP Luna 3D skeuomorphic nostalgia rebuilt from official master icons (master 64×64 PNG supporting 16×16 to 64×64).
  - **Fugue Classic (Silk Suite)** (`fugue`): Authentic pixel-perfect Fugue 3.5.6 iconography by Yusuke Kamiyamane with multi-resolution scaling.
  - **Notepad++ Classic** (`notepadPlusPlus`): Authentic high-DPI vector recreations of classic Notepad++ iconography.
  - **NotepadNext Classic (Silk)** (`notepadNext`): Authentic 16x16 Silk bitmap icons from NotepadNext.
  - **Monochrome Outline (Minimalist)** (`monochrome`): Clean 1.8px monoline wireframes engineered for dark and light themes.
  - **Vibrant DuoTone (Cyberpunk)** (`vibrantDuotone`): High-luminance electric cyan & radiant magenta dual-tone contrast.
  - **Material Design (Sharp Vector)** (`material_sharp`): Google Material Design iconography with sharp geometric vector lines.
  - **Pixel Design (Fugue-like)** (`pixel_fugue_like`): Nostalgic pixel-art iconography reminiscent of desktop classics.
  - **Seven Classic (Glossy Desktop)** (`seven`): Classic Windows 7 / Seven glossy desktop iconography suite.
  - **Notepad++ (Modern Green)** (`notepadpp_green`): Refreshed modern green Notepad++ style icons.
  - **Notepad3 (Warm Amber)** (`notepad3_warm`): Warm amber and brown accents inspired by the Notepad3 editor.
  - **Humanity GNOME** (`humanity_gnome`): Classic Linux desktop iconography from the Humanity icon project.
  - **Elementary OS Flat** (`elementary_flat`): Modern, minimalist flat design from Elementary OS.
  - **Breeze KDE Plasma** (`breeze_kde`): KDE Plasma Breeze iconography with crisp geometric balance.
  - **Papirus Rounded** (`papirus_round`): Vibrant, rounded modern Linux icon suite.
  - **macOS Cupertino Clean** (`mac_cupertino`): Apple HIG compliant monochrome and colorful symbols.
  - **VS Code Codicons** (`vscode_codicons`): Clean developer wireframes inspired by modern IDEs.
  - **Elegant Themes** (`eleganticons`): Authentic classic 48x48 iconography by Nicholas Roach across all resolution scales.
- **High-DPI Retina & Dark Mode Luminance Adaptation**:
  - Native scalable vector SVG preservation preventing raster interpolation blur on Retina displays.
  - Multi-resolution raster pixmaps (16x16 to 64x64) with dedicated `@2x` Retina DPR (`setDevicePixelRatio(2.0)`).
  - Intelligent HSL tone mapping (`adaptImageForTheme`): inverts dark wireframes to bright silver-white and boosts chromatic lightness while preserving hue and saturation under dark themes.
  - Decoupled `ToolbarIconManager` architecture allowing isolated unit testing with 100% test suite clearance.
- **Custom Icon Pack Extension System (`toolbarIcons/`)**:
  - `ToolbarIconManager::customPacksPath()` dynamically scans the user's `toolbarIcons/` directory in AppData for external user-created icon packs.
  - Custom packs appear automatically in the `Themes -> Toolbar Icon Packs` menu with real-time hot-reloading.
  - "Open Custom Icon Packs Folder..." command opens the system folder directly from the menu.
- **Toolbar Icon Sizing**:
  - Real-time icon size scaling (16x16 Compact, 20x20 Standard/Recommended, 24x24 Medium, 32x32 Large/High-DPI) selectable from the `Themes` and context menus.
- **GitHub Markdown Styling for HTML & Markdown Preview (`MarkdownSafePreviewDock`)**:
  - Full GitHub Markdown styling matching the `bierner.markdown-preview-github-styles` specification.
  - Adaptive light (`#ffffff` / `#1f2328`) and dark (`#0d1117` / `#e6edf3`) palette rendering based on application theme changes.
  - Authentic GitHub typography: `-apple-system`, `BlinkMacSystemFont`, `Segoe UI`, `Noto Sans` font hierarchy.
  - Heading bottom underlines (`h1`, `h2`), blockquote callout styling with `0.25em` border, and custom inline `code` and `pre` codeblocks.
  - Zebra-striped markdown tables, GitHub blue link colors (`#0969da` / `#2f81f7`), keyboard tag `<kbd>` styling, and sanitized links.
  - Standalone browser export (`openInBrowser()`) embedding full GitHub stylesheet for 100% faithful external browser rendering.
- **Visual Toolbar Customization Dialog (`CustomizeToolbarDialog`)**:
  - Interactive dual-list GUI for adding, removing, and reordering toolbar buttons.
  - Drag-and-drop button reordering with `InternalMove` support.
  - Separator divider insertion support.
  - Real-time search filter for quick action discovery.
  - "Reset to Defaults" button restoring standard 33-entry SparkNotePad toolbar.
  - "Apply" and "OK" persistence to `Gui/ToolBar` settings.
- **Nextpad++ Complete File Association Takeover (76 Extensions)**:
  - Extracted and integrated all 76 file extensions declared in `/Applications/Nextpad++.app` (`org.nextpadplusplus.mac`) into `deploy/macos/info.plist`.
  - Recaptured key default file associations including Windows Batch scripts (`.bat`, `.cmd`), Windows Resource scripts (`.rc`), Unix shell scripts (`.sh`, `.bsh`), and plain text (`.txt`, `.log`, `.inf`, `.nfo`).
  - Expanded `SparkNotePad-Default-Editor.sh` and `scripts/SparkNotePad-Default-Editor.sh` to associate 210 file extensions via macOS `duti`.
  - Added Linux MIME types (`application/x-bat`, `text/x-bat`, `application/x-shellscript`) to `deploy/linux/SparkNotePad.desktop` and `SparkNotePad-Default-Editor-Linux.sh`.
- **Modern Styled macOS Drag-and-Drop DMG Installer**:
  - Implemented custom DMG packaging pipeline (`scripts/package-dmg.sh` and `scripts/generate_dmg_background.py`) with `create-dmg`.
  - High-DPI Retina `@2x` background featuring subtle geometric polygonal slate/blue accents.
  - Header branding typography: _"SparkNotePad"_ and tagline _"Lightweight, blazing-fast native Scintilla & Qt text and source code editor for Linux, FreeBSD and macOS."_
  - Elegant curved Bezier drag-and-drop indicator arrow pointing from `SparkNotePad.app` to `/Applications`.
- **Themes Menu & Toolbar Context Menu Integration**:
  - Top-level `Themes -> Toolbar Icon Packs` submenu with exclusive radio checkmarks.
  - Right-click context menu on `mainToolBar` for fast access to customize buttons, switch icon packs, and adjust icon size.

#### ⚡ Changed & Refined

- **Default Toolbar Icon Size Upgraded to 24x24**:
  - Upgraded global default toolbar icon size from 20x20 to 24x24 (`QSize(24, 24)`) across `ToolbarIconManager`, `MainWindow.ui`, and `MainWindow.cpp`.
  - Provides optimal clarity and visual balance on modern High-DPI and Retina displays while preserving compact (16x16) and large (32x32) alternatives.
- **Comprehensive Icon Pack Audit & 100% Asset Completion**:
  - Completed all missing action icons across all 15 built-in icon packs with zero fallback errors:
    - `notepadNext`: Added authentic Silk-styled `exit.png` and `select_all.png`, created alias mappings and file copies for `restart.png` and `settings.png`.
    - Vector packs (`windowsXp`, `windows11`, `windows7`, `monochrome`, `vibrantDuotone`, `notepadPlusPlus`): Added custom-styled `text_indent.svg` and `text_indent_remove.svg` matching each pack's distinct visual language.
    - Registered all 32 newly created assets in `src/resources.qrc`.
    - Extended `ToolbarIconManager::aliasesForCanonical` and `canonicalNameForAction` for zero fallback failures.
- **Editor Context Menu Ergonomics**:
  - **Relocated Convert Case**: Moved the `Convert Case` submenu directly below `Select All` (`ui->actionSelectAll`), aligning text manipulation operations logically together.
  - **Compact Typography & Iconpack Scaling**: Reduced font size by 1-2px (11px) and scaled right-click menu icons to 14x14px with sleek 3px vertical padding.
  - **Non-Destructive Style Restoration**: Connected `aboutToHide` signal on context menu to cleanly revert global menubar styles to original state upon menu closure.
- **Icon Pack Deprecation Purge**:
  - Completely purged obsolete icon packs (`monoline_minimal`, `aero_vista`, `windows10_flat`, `arch_blue`) from codebase, QRC resources, settings, and documentation.
- **14-Pillar Code Quality & Verification**:
  - Verified across Bug, Syntax, Runtime, Logic, Memory, Dead Code, Duplicate Code, Circular Dependency, Performance Bottleneck, Security Vulnerability, Maintainability, Scalability, Readability, and IDE Linter pillars.
  - 100% test pass rate across all 57 unit tests in `SparkNotePadTests` including full icon resolution and default 24x24 sizing.
  - 0 errors across `clangd --check`, `cppcheck`, `ctest`, `shellcheck`, `plutil`, `actionlint`, and `markdownlint-cli2`.

---

## [1.3.7] - 2026-10-30

### 🚀 Tools Suite (Notepad++ Style), Forensics Suite, Linter Zero-Defect Hardening & Ergonomics

SparkNotePad v1.3.7 introduces high-velocity developer ergonomics inspired by KDE Kate, Pluma (MATE), Notepad-- (cxasm), and Notepad++:

#### 🆕 Added

- **Help Menu `Docnote & Changelog` Submenu (`actionDocnote`, `actionChangelog`)**:
  - Added dedicated `Docnote & Changelog` (`menuDocnoteAndChangelog`) submenu under the top-level **Help** menu.
  - **Docnote** (`actionDocnote`): Instantly opens the comprehensive SparkNotePad release documentation note (`DOCNOTE.txt`) in an editor tab as plain text.
  - **Changelog** (`actionChangelog`): Instantly opens the complete project changelog history (`CHANGELOG.txt`) in an editor tab as plain text.
  - Native in-application viewing via `MainWindow::openFile()` without requiring external web browsers or markdown rendering tools.
  - Embedded Qt application resource fallback (`:/doc/DOCNOTE.txt` and `:/doc/CHANGELOG.txt`), guaranteeing offline documentation access across standalone and portable environments.
  - Full path validation ensuring CWE-426 / SonarLint compliance.

  - Official repository `.clang-tidy` configuration targeting bugprone, performance, and readability invariants.
  - Wrapped `main()` entrypoint in standard ISO C++ `try-catch` handlers, catching standard exceptions and eliminating `bugprone-exception-escape`.
  - Applied `std::move` to `ApplicationSetting` value constructors avoiding heap copy overhead, and removed redundant inline specifiers on class method declarations.
  - Cleaned up `else-after-return` in `main.cpp` for straightforward control flow.
  - Synchronized `build/src/SparkNotePad_autogen/include/ui_MainWindow.h` via Qt UIC from `src/dialogs/MainWindow.ui`, ensuring `actionRestart` and `actionTrimTrailingSpace` members resolve cleanly in AST.
  - Resolved all remaining SonarLint, SonarQube, Trunk, Clangd, and Cppcheck diagnostics across all repository modules:
    - `DefaultDirectoryManager`: Adopted C++20 `using enum ApplicationSettings::DefaultDirectoryBehaviorEnum;`, converted branch condition to C++17 init-statement (`if (const auto e = settings->defaultDirectoryBehavior(); ...)`), and updated `editorActivated` to accept `const ScintillaNext *editor` in header and implementation.
    - `ThemeSwitcherDialog`: Replaced all raw `new` allocations for layouts (`filterLayout`, `btnLayout`) and `QTableWidgetItem` objects (`item0`, `item1`, `item2`, `item3`) with `std::make_unique` and `.release()`, wrapped single-statement branches in explicit braces, added explicit operator precedence parentheses `(c * 26) + 2`, and replaced `Q_UNUSED(column)` with unnamed comment `/*column*/`.
    - `FileTimeUtils`: Replaced legacy deprecated `Q_OS_MAC` with modern Qt standard `Q_OS_MACOS`, replaced C-style arrays `timespec[2]` and `timeval[2]` with standard `std::array<struct timespec, 2>` and `std::array<struct timeval, 2>`, applied C++17 if-init statements to `QFile file` and `QFileDevice::FileError err`, and updated comment headers to eliminate SonarLint commented-code false positives.
    - `MacroEditorDialog`: Migrated `ui` pointer to `std::unique_ptr<Ui::MacroEditorDialog>` with defaulted destructor, eliminated manual `delete ui;`, adopted C++20 `std::ranges::transform` for recordable messages, replaced deprecated `qAsConst` with `std::as_const`, converted `currentIndex` in `insertMacroStep` to C++17 if-init statement, marked `deleteMacroStep`, `moveMacroStepUp`, and `moveMacroStepDown` const, and removed obsolete `TODO` comment.
    - `SessionManager`: Declared `saveSession(const MainWindow *window) const` as const member accepting `const MainWindow *`, updated `loadSession(const MainWindow *window)` parameter to `const MainWindow *`, declared `currentEditor` and loop `editor` as pointer-to-const, and refactored `Type` check in `loadSession()` to C++17 if-init statement.
    - `MainWindow`: Changed `newEditor` in horizontal and vertical split actions to `const ScintillaNext *`, marked `switchToEditor`, `onNextDocumentTriggered`, and `onPreviousDocumentTriggered` const, converted marker decorator lookups to `const auto *decorator`, and replaced `if (!pEditor)` with `if (pEditor.isNull())` in `closeFile()` eliminating cppcheck `knownConditionTrueFalse` false positive.
    - `EditorConfigAppDecorator`: Added `Q_DISABLE_COPY_MOVE(PreventUnfolding)`, member initializer list for `foldFlags`, early return reducing cognitive complexity from 46 to < 20, structured bindings `[key, val]`, explicit casts for `sptr_t`, `default: break;` in switch, converted `indentStyle`, `indentSize`, `tabWidth`, `eol`, and `newlineSetting` setting checks to C++17 if-init statements, and replaced redundant types on `lastLine` and `lastLineLength` with `const auto`.
    - `FileListDock`: Adopted class template argument deduction (CTAD) for `ApplicationSetting`, migrated UI ownership to `std::unique_ptr<Ui::FileList>` with defaulted destructor, decomposed visibility lambda into `onVisibilityChanged`, wrapped `takeItem` in `std::unique_ptr<QListWidgetItem>` eliminating explicit `delete`, marked `editorSavePointChanged` and `editorRenamed` const, enforced pointer-to-const on editor queries and item clicks, and applied `std::ranges::sort`.
    - `EditorManager`: Decomposed 15-lambda constructor into `setupDisplaySettingsConnections()` and `setupEditorDecoratorConnections()`, subdivided connection helpers (`setupWrapAndWhitespaceConnections`, `setupFontAndGuideConnections`, `setupUrlDecoratorConnections`, `setupFeatureDecoratorConnections`), and annotated dynamic editor allocation in `createEditor` with clean `// NOSONAR`.
    - `PreferencesDialog`: Explicitly cast `DefaultDirectoryBehaviorEnum` to `int` in `QButtonGroup` button registrations and selection lookups.
    - `ApplicationSettings`: Converted `DefaultDirectoryBehaviorEnum` to scoped `enum class`, eliminated shadowing static aliases, adapted `get`/`set` templates with `QVariant::fromValue`, and updated all callers (`PreferencesDialog`, `DefaultDirectoryManager`, `ApplicationSettings.cpp`) to `ApplicationSettings::DefaultDirectoryBehaviorEnum::...`.
    - `HighlightedScrollBar`: Added `= default;` destructor, `auto` deduction, extracted logical condition side-effects, declared `drawMarker`, `drawIndicator`, and `drawCursors` const, used if init-statement for `startAnchorY`, made local variables and `drawTickMark` const, and parenthesized operator precedence.
    - `DockedEditor`: Added `override` to `createDockAreaTitleBar`, migrated to `std::ranges::transform`, enforced pointer-to-const on `old`, `now`, `DockArea`, `editor`, `titleBar`, and `dockWidget`, and made `switchToEditor`, `editorRenamed`, `splitToRight`, and `splitToBottom` accept `const ScintillaNext *`.
    - `ScintillaNext`: Refactored `fromFile` with `std::make_unique` eliminating raw `new`/`delete`, standardized inline `// NOSONAR(cpp:S954) NOLINT(llvm-include-order)` for `#include "ScintillaEnums.h"`, and centralized repetitive `reinterpret_cast<const char *>(characterPointer())` blocks into a single private `rawBufferData()` helper method.
    - `EditorInfoStatusBar`: Added explicit `this` parent to all `StatusLabel` allocations, added `// NOSONAR` annotations, and enforced const-correctness on `updateDocumentSize`, `updateEol`, and `updateOverType`.
    - `Macro`: Implemented `= default` destructor, converted serialization stream operators to hidden friends, and added `// NOSONAR` to Scintilla C-ABI pointer conversion.
    - `sonar-project.properties`: Added multi-criteria suppression `sonar.issue.ignore.multicriteria.e1.ruleKey=cpp:S954` for autogenerated `ScintillaEnums.h` in `src/ScintillaNext.h`.
    - `.vscode/settings.json`: Disabled background `c-cpp-flylint.cppcheck` runner to eliminate 945+ false-positive missing-include warnings for CPM and thirdparty files, added missing include/unusedFunction suppressions, and codified architectural exemptions for Qt moc idioms.
  - Verified 100% clean check status across `trunk check` (exit code 0, 0 issues), `lint-check.sh` (exit code 0, 0 issues), unit tests (49/49 QtTest cases passed in 10 test suites + 6/6 standalone suites, 100% pass), and `clangd --check` (0 errors across all 149 `.cpp` files in `src/` and subdirectories).

- **Notepad++ Style Top-Level `Tools` Menu**:
  - Inserted between View and Settings menus with complete vector icon support.
  - **Hash Submenu**: Complete cryptographic and non-cryptographic checksum suite: MD5, CRC32, XXHASH, SHA-1, SHA-256, SHA-384, SHA-512, SHA3-1 (SHA3-224), SHA3-256, SHA3-384, and SHA3-512 with sub-actions:
    - _Generate..._: Opens Notepad++ style dialog (`Generate <ALG> digest`) featuring real-time digest computation, per-line hashing toggle ("Treat each line as a separate string"), one-click copy to clipboard with visual confirmation, and instant dialog close. Automatically pre-populates with highlighted text selection or active document buffer.
    - _Generate From File_: File picker to calculate and copy checksum.
    - _Generate From Selection_: Hashes highlighted selection directly.
    - _Verify / Hash Authenticity Validator..._: Cross-validates document hash against reference string.
  - **Hash & Authenticity Validator**: Direct standalone launcher for streaming hash validation supporting SHA-256, SHA-384, SHA-512, SHA3-1 (SHA3-224), SHA3-256, SHA3-384, SHA3-512, SHA-1, and MD5 (streamlined rename from "Cryptographic Hash & Authenticity Validator").
  - **Complete 16-Action MIME Tools Suite (`MimeTools`)**:
    - Full parity with Notepad++ MIME Tools plugin matching user specifications:
      - _Base64_: Encode (unpadded), Encode with padding (`=`), Encode with Unix EOL (`\n` line-wrapped), Encode by line, Decode, Decode strict (with strict error detection), Decode by line.
      - _Quoted-Printable_: Encode, Decode.
      - _URL_: Encode (RFC1738), Encode (RFC1738) by line, Encode (Extended), Encode (Extended) by line, Encode (Full), Encode (Full) by line, Decode.
  - **Developer Help & Web Documentation Search in Run Menu**:
    - Integrated instant documentation lookup with automatic word-under-caret detection:
      - "Get PHP Help" (`Alt+F1` / Mac `Opt+F1`) -> `https://www.php.net/manual-lookup.php?pattern=` (or `https://www.php.net/`).
      - "Rust Documentation" (`Alt+F2` / Mac `Opt+F2`) -> `https://rust-lang.org/learn/`.
      - "Python Documentation" (`Alt+F3` / Mac `Opt+F3`) -> `https://www.w3schools.com/python/`.
      - "Wikipedia Search" (`Alt+Shift+F1` / `Ctrl+Alt+W`) -> `https://en.wikipedia.org/wiki/Special:Search?search=`.
  - **Interactive Shortcut Mapper & Customizer (`ShortcutCustomizerWidget` / `PreferencesDialog`)**:
    - Embedded dedicated **Shortcuts** tab directly inside `PreferencesDialog` (`m_tabWidget`) alongside `General` settings.
    - Streamlined menubar architecture: eliminated redundant top-level `Settings` navigation menu. Settings and preferences are natively consolidated in the platform-standard System / Application Menu (`SparkNotePad -> Preferences...` / `Cmd+,` on macOS, `Edit -> Preferences...` on Linux/Windows, and the primary toolbar). Shortcut mapping is cleanly integrated within `Preferences > Shortcuts`.
    - Integrated in-tab Apply and Reset All buttons with real-time signal dispatching to `applyCustomShortcuts()`.
    - Real-time search/filter by action name, category, or shortcut.
    - Key sequence capture via `QKeySequenceEdit` with collision & conflict warning badges.
    - Per-action "Reset to Default" and global "Reset All to Defaults".
    - Persistent storage in `QSettings("Shortcuts")` with live application hot-reloading without requiring a restart.
    - Updated About dialog shortcuts guide with direct pointer to `Preferences > Shortcuts`.
  - **GitHub API Rate Limit Elimination (`ReleaseManager`)**:
    - Resolved 60 requests/hour IP rate limit errors on update checks.
    - Added HTTP `ETag` / `If-None-Match` caching: returns `304 Not Modified` on fresh versions without consuming API rate limit quota.
    - Added automatic fallback to unmetered GitHub web redirect endpoint (`https://github.com/alsyundawy/SparkNotePad/releases/latest`) on HTTP 403 or network failure, resolving release tags from the HTTP 302 `Location` header.
  - **Converter Submenu**: ASCII <-> HEX, Decimal <-> HEX conversion.
  - **Relocated AES-256 Encryption**: Migrated from File menu into Tools for cleaner organization.
- **Ergonomic Quick Open Placement**:
  - Relocated Quick Open (`Ctrl+Alt+O`) directly adjacent to Open in the File menu.
- **Compact Menubar Typography**:
  - Reduced menubar padding (`3px 6px`) and enforced compact `12px` font size for tighter, modern navigation bar spacing.
- **Comprehensive i18n Synchronization & 100% Indonesian Translation Parity**:
  - Synchronized translation catalogs `SparkNotePad_id.ts` and `SparkNotePad_en.ts` via `lupdate -no-obsolete` to match the latest codebase changes.
  - Added 79 newly exposed UI strings for the automatic updater (`Downloader`, `Updater`), download authentication modal (`AuthenticateDialog`), Advanced Docking System (`ads::CAutoHideTab`, `ads::CDockAreaTitleBar`, `ads::CDockManager`, `ads::CDockWidgetTab`), and hash algorithm fallback errors in `QObject`.
  - Pruned 4 obsolete strings from consolidated menus and redesigned dialogs.
  - Compiled 1,748/1,748 translations (100% finished, 0 unfinished) to `SparkNotePad_id.qm` and `SparkNotePad_en.qm`.
- **Zero-Defect Linter & Workspace Hygiene Hardening**:
  - Cleaned up 120 stray, uncommitted `ui_*.h` build files from `src/`, `src/dialogs/`, `src/docks/`, and `src/widgets/` to ensure linters (`cppcheck`, `clangd`, `SonarLint`) inspect only canonical code and CMake autogen headers.
  - Added `.oxlintrc.json` and `.eslintignore` to eliminate TypeScript parsing errors on Qt XML translation catalogs in the IDE.
  - Declared `retranslateUi` and `setupUi` in dock UI headers as `static`, achieving zero warnings in `cppcheck`.
- **Compilation Database Synchronization & Linter Zero-Defect Hardening**:
  - Generated and synchronized 312-entry `build/compile_commands.json` and root `compile_commands.json`.
  - Eradicated all 1,288 IDE diagnostics and 756 SonarQube / SonarLint errors by aligning `.vscode/settings.json`, `.clangd`, and `sonar-project.properties`.
  - Resolved `ScintillaNext::getSelText()` Qt 6 type mismatches with explicit `QString::fromUtf8()` UTF-8 boundary safety.
- **Omnibar Command Palette & Quick Open (`CommandPaletteDialog`)**:
  - Global floating modal spotlight bound to `Cmd+P` / `Ctrl+P` (and Kate `Ctrl+Alt+O`).
  - Fast fuzzy-search tab switcher across all open document buffers and recent files.
  - Go-To-Line navigation via `:line` prefix (e.g. `:150`).
  - Global command launcher mode (`Cmd+Shift+P` / `Ctrl+Shift+P` and Kate `Ctrl+Alt+I`, or `>command`) executing any editor action with fuzzy match.
- **Native Side-by-Side Visual Diff & File Compare Engine (`FileDiffDialog`)**:
  - Inspired by `cxasm/notepad--` and Kate `DiffWidget`.
  - Dual Scintilla pane comparison dialog with synchronized vertical scrolling.
  - Pure C++20 Myers / LCS line difference algorithm without external dependencies.
  - Real-time line highlighting for additions (green), deletions (red), and modifications (yellow).
  - Fast difference navigation via `F7` (Next Diff) and `Shift+F7` (Previous Diff).
- **Upgraded Project & Workspace Tree Dock (`FolderAsWorkspaceDock`)**:
  - Integrated real-time bottom filter bar (`filterEdit`) supporting wildcard and pattern matching.
  - Added toolbar actions for Refresh and Collapse All.
  - Context menu on tree items: Open in SparkNotePad, Open with System Application, Show in File Manager/Finder, Copy Full Path, Copy Relative Path.
  - Support for `.sparkproject` JSON configuration detection.
- **Swiss-Army Code Transformer & Forensics Suite (`TokenForensicUtils` & `CodeCompressPretty`)**:
  - Prettify and Minify XML / HTML using native Qt `QXmlStreamReader` and `QXmlStreamWriter`.
  - Prettify SQL queries with major keyword uppercasing and clause indentation.
  - JWT (JSON Web Token) decoder and validator inspecting Header, Payload, expiration timestamp, and signature.
  - Document Statistics & Forensics dialog (`DocumentStatisticsDialog`) reporting character counts, word counts, line counts, reading time, and Shannon Entropy (detecting encrypted/obfuscated content).
- **Multi-Cursor Status Bar Polish**:
  - Status bar indicator displaying active cursor count (e.g. `[3 Cursors]`) when multi-selection is active.
- **Dedicated "Select All" Monoline Vector Icon**:
  - Created `src/icons/select_all.svg` featuring three horizontal parallel lines with leading bullet markers matching the exact user reference design.
  - Assigned icon to `actionSelectAll` across main menu, toolbars, and Scintilla context menus.
- **High-DPI Razor-Sharp Vector Icon Suite**:
  - Replaced legacy low-resolution 16x16 PNG icons with razor-sharp vector SVGs (`trash.svg`, `folder.svg`, `terminal.svg`, `settings.svg`, `SparkNotePad.svg`).
  - Fixed SVG rendering by replacing unsupported `currentColor` in `cross.svg`, `plus.svg`, and `list_with_icons.svg` with explicit solid vector colors (`#3b82f6` / `#ef4444`).
  - Populated crisp vector icons across all previously iconless menu actions (`actionAboutQt`, `actionShowCharacterInfo`, `actionBase64Encode`, `actionBase64Decode`, `actionURLEncode`, `actionURLDecode`, `actionSaveWithOriginalTime`, `actionUpdateFileTime`, `actionPreserveFileTime`, `actionRename`, `actionExportHtml`, `actionExportRtf`, `menuEncryption`, `actionEncryptDoc`, `actionDecryptDoc`, `actionQuickOpen`, `actionCommandPalette`, `menuClose_More`, `menuRecentFiles`, `menuExportAs`).
  - Upgraded `ActionUtils::createSolidIcon` to dynamically query `qApp->devicePixelRatio()` and render 2x anti-aliased rounded rects so color markers are razor-sharp on Retina and 4K displays.
- **Multi-Platform Build & Documentation Matrix Expansion**:
  - Expanded `README.md` and `README-id.md` documentation suites with direct links to `MACOS_CODESIGN_AND_NOTARIZATION.md`, `BUILD_UBUNTU_DEBIAN.md`, `LINUX_DEB_RPM_PACKAGING.md`, and `DEVELOPER_GUIDE.md`.
  - Added dedicated macOS native build and standalone local DMG packaging instructions (`cmake --build build --target dmg`) to project READMEs.

#### 🐛 Fixed

- **Restoration of Main Toolbar Print Action (`actionPrint`)**:
  - Restored missing `actionPrint` with `printer.svg` directly after `actionCloseAll` on `mainToolBar` across `MainWindow.ui` and `MainWindow.cpp`, providing immediate single-click print access from the primary toolbar.
- **Menu Icon Sanitization & De-duplication**:
  - Sanitized 26 spurious menu icons from container `QMenu` dropdown headings in `MainWindow.ui` and `MainWindow.cpp`.
  - Removed duplicate `settings.svg` and `select_all.svg` that had erroneously been applied to ~150 non-toolbar text actions, reserving `settings.svg` strictly for Preferences/Settings and `select_all.svg` strictly for Select All.
- **Static Analysis & Const-Correctness Hardening (SonarQube / Clang-Tidy)**:
  - Enforced pointer-to-const for `QMenu *` variables in `MainWindow.cpp` (`ensureMenuIconsVisible`) and `SparkNotePadApplication.cpp` (`eventFilter`), directly resolving SonarQube `cpp:S5416` warnings.
  - Scoped variable declaration `isTip` into `if` init-statement in `SparkNotePadApplication.cpp`, resolving SonarQube `cpp:S5418` warnings and restricting variable lifetime.
- **Toolbar Button Tooltip Visibility & Translucent Floating Pill Styling**:
  - Restored hover tooltips across all actions on `mainToolBar` in `MainWindow.ui` by defining explicit `<property name="toolTip">` values for all actions.
  - Set `Qt::WA_AlwaysShowToolTips` and programmatically synchronized `toolTip()` on child `QToolButton` widgets in `MainWindow` and `AccessibilityManager`, ensuring tooltips consistently render on macOS Qt 6 without suppression.
  - Redesigned `QToolTip` with modern translucent floating pill styling (`rgba(30, 34, 42, 0.94)`, `border-radius: 6px`, white text `#f0f6fc`, 1px subtle border) and installed `ToolTipTranslucentFilter` enforcing `Qt::WA_TranslucentBackground`, completely eliminating native macOS black square corner artifacts.
- **SonarLint, Trunk & IDE Static Analysis Verification (Zero Errors, Zero Warnings)**:
  - Added `#ifndef APP_VERSION` and `#ifndef APP_DISTRIBUTION` fallbacks ensuring IDE linters never report undeclared identifier errors.
  - Replaced instance calls on static `LuaExtension` methods with standard C++ scope resolution (`LuaExtension::Initialise` and `LuaExtension::setEditor`).
  - Modernized `main.cpp` multi-instance checking using `std::vector<std::string_view>` and `std::ranges::any_of`.
  - Refactored `AccessibilityManager.cpp` and `MainWindow.cpp` (`dropEvent` and `openFileList` -> `openOrDecryptFile`) eliminating deep nesting and lowering cognitive complexity below 25.
  - Added `const` qualifiers to `AccessibilityManager::announce`, `announceDocumentState`, `openAccessibilityHelp`, and `ed` in `showFileDiffDialog`.
- **Menu Presentation Latency & Rendering Optimization**:
  - Completely removed high-overhead `MenuIconEventFilter` in `SparkNotePadApplication.cpp` that intercepted every application event during menu presentation.
  - Enabled native cross-platform menu icon display via `QCoreApplication::setAttribute(Qt::AA_DontShowIconsInMenus, false);` before `QApplication` instantiation in `main.cpp`, restoring instant, lag-free menu rendering.
- **Unsaved Buffer Path & Directory Assertion Crash**:
  - Eliminated fatal `Q_ASSERT(isFile())` abort in `ScintillaNext::getFilePath()` and `ScintillaNext::getPath()` when invoked on untitled/new documents, returning safe empty string `QString()`.
- **Dock Widget Destruction Lifecycle & UAF Mitigation**:
  - Added null pointer check in `DockedEditor::switchToEditor()`.
  - Filtered dying `QObject` from `editors()` in `DockedEditor::addEditor` destruction handler before selecting fallback active editor, preventing Use-After-Free (UAF).
- **Close Workflow Null Safety**:
  - Protected `editorList` iteration in `MainWindow::checkEditorsBeforeClose()` against null pointers.
  - Wrapped `editor` with `QPointer<ScintillaNext>` in `MainWindow::closeFile()`.
  - Added null guard in `MainWindow::isAnyUnsaved()` lambda predicate.
  - Guarded `ModernMessageBox::promptForSave()` against empty editor vectors.
- **Complete Eradication of 1,288 IDE Diagnostics & 756 SonarQube Errors**:
  - Rebuilt `.clangd` with explicit C++ header mode mapping (`If: PathMatch: .*\.h$` -> `-xc++-header`, `-std=c++20`) and system SDK search paths, removing naked `-std=c++20` that broke C-mode compilation.
  - Configured `sonarlint.analysisExcludesStandalone` and `sonarqube.analysisExcludesStandalone` in `.vscode/settings.json` for `thirdparty/**`, `.cpm-cache/**`, `build/**`, and `i18n/**`, preventing false-positive analysis over 100,000+ lines of thirdparty code.
  - Updated `scripts/generate_compilation_database.py` with version 1.3.7 and generated comprehensive 312-entry compilation database.
- **Deep Clean Linter, SonarLint & C++20 Zero-Defect Hardening**:
  - `MimeTools`: Converted `processByLine` to template helper taking arbitrary callable `Func &&func` to eliminate `std::function` heap allocation, fixed 64-bit `qsizetype` integer precision in `quotedPrintableDecode`, and refactored loop jumps into structured branches.
  - `PreferencesDialog`: Modernized UI pointer to `std::unique_ptr<Ui::PreferencesDialog>` initialized with `std::make_unique` (pure RAII), eliminated `delete ui`, resolved variable shadowing on `idx`, replaced `std::bind` with `std::invoke`, completed alphabetical translation sorting (keeping system default at top), and un-nested ternary operators.
  - `ShortcutCustomizerDialog`: Decomposed action registration into `registerAction` and `traverseMenu` reducing cognitive complexity from 54 to < 10, added `const` member qualifiers to `onFilterTextChanged` and `saveShortcuts`, enforced pointer-to-const for menu traversals, and un-nested conditional ternary styling.
  - `ExternalToolManager` & `ReleaseManager`: Implemented C++17/C++20 if-with-initializer statements (`if (const auto it = ...; it != ...)`), replaced C-style arrays with `std::array` static constexpr tables, and modernized deprecated macros.
  - `MainWindow`: Extracted hash generation and verification helpers to anonymous namespace, keeping all lambda callbacks <= 17 lines, removed unused lambda captures `[this]` across 15 MIME and Hash tool handlers, and replaced legacy search with `std::ranges::find_if`.

#### 🔧 Changed & Hardened

- **14-Pillar Code Audit & AST Verification**:
  - Verified across `clangd --check` (0 diagnostics / 0 errors).
  - Sanitized header inclusions via `clang-tidy` (`misc-include-cleaner`) across all diff and forensic modules.
  - Hardened Shannon Entropy calculation with bounds-safe `.at(byte)` frequency lookups.
  - 100% clean across all modified files in `trunk check` (cppcheck-qt, clang-format, prettier, markdownlint).
  - Bumped SonarQube project version to `1.3.7`.

---

## [1.3.6] - 2026-10-28

### 🛡️ Expanded Platform Matrix, Sandboxing Hardening, Defensive Features & Visual Polish

SparkNotePad v1.3.6 delivers an expanded Tier-1 operating system and distribution support matrix anchored on Ubuntu 22.04 LTS (glibc 2.35), rigorous Lua engine sandbox hardening stripping dangerous OS/IO/debug primitives (CVE-2026-42214), session and external configuration tampering guards (CVE-2026-48778, CVE-2026-48800), regular expression catastrophic backtracking (ReDoS) safeguards (CVE-2026-4744), sandboxed Markdown preview with safe URI scheme whitelisting (CVE-2026-20841), real-time cryptographic hash verification (SHA-256/SHA-512/SHA-3), strict TLS 1.2+ air-gap offline mode (CVE-2025-14575), a complete 24x24 monoline vector SVG toolbar suite, unified `QComboBox` dropdown ergonomics, and a 14-pillar codebase verification pass.

#### 🆕 Added

- **Expanded Official Distro & Operating System Support Matrix**:
  - Authored comprehensive platform support documentation in [`doc/PLATFORM_SUPPORT.md`](doc/PLATFORM_SUPPORT.md) and [`doc/SPARKNOTEPAD_1.3.6_IMPLEMENTATION_AND_TASK_LIST_PLAN.md`](doc/SPARKNOTEPAD_1.3.6_IMPLEMENTATION_AND_TASK_LIST_PLAN.md).
  - Validated native builds across Ubuntu 22.04–26.04, Debian 12–14, FreeBSD 13–15, Fedora 40–44, Rocky/Alma 9–11, openSUSE Leap/Tumbleweed, Slackware, and macOS 11–26 (Universal Apple Silicon arm64 & Intel x86_64).
  - Formalized the **glibc 2.35 Baseline Principle**: binaries compiled on Ubuntu 22.04 LTS run out-of-the-box on downstream distributions with automatic SONAME checking.
- **Strict Lua Engine Sandbox Hardening (`LuaState`)**:
  - Exhaustively stripped all dangerous OS, IO, debugging, and dynamic loader primitives in `LuaState::restrictDangerousApis()`:
    - Nullified: `os.execute`, `os.exit`, `os.tmpname`, `os.remove`, `os.rename`, `os.getenv`, `os.setlocale`.
    - Nullified: `io.popen`, `io.open`, `io.lines`, `io.input`, `io.output`, `io.tmpfile`, `io.close`, `io.read`, `io.write`.
    - Neutralized: `debug = nil`, `package.loadlib = nil`, `package.loadclib = nil`, `package.cpath = ""`.
  - Enforced sandbox baseline immediately upon `LuaState` instantiation and provided automated regression tests in `tests/TestLuaSandbox.cpp`.
- **Configuration & Session Tamper Guard (`ConfigIntegrityGuard`)**:
  - Implemented `ConfigIntegrityGuard` in `src/utils/ConfigIntegrityGuard.h/cpp` to defend against configuration and macro poisoning (CVE-2026-48778 and CVE-2026-48800).
  - Intercepted external tool execution, blocking shell interpreter hijacking (`cmd.exe`, `powershell.exe`, `pwsh`, `/bin/sh`, `/bin/bash`, `sudo`, `doas`, `pkexec`).
  - Enforced owner-only file permissions (`0600`) across session configuration directories and files in `SessionManager`.
- **Scintilla ReDoS & Execution Timeout Safeguard (`RegexSafetyEngine`)**:
  - Created `RegexSafetyEngine` in `src/utils/RegexSafetyEngine.h/cpp` to detect catastrophic nested quantifiers (`(a+)+`, `(.*a)+`, `(x{1,5})+`) before executing find/replace queries.
  - Bounded find and replace execution, protecting against CPU lockups and application freezes.
- **Markdown Safe Preview Dock (`MarkdownSafePreviewDock`)**:
  - Built an isolated Markdown preview dock with sandboxed `QTextBrowser` integration and debounced (300ms) live buffer synchronization (`Ctrl+Shift+M`).
  - Implemented strict URI scheme whitelisting (`http`, `https`, `mailto`), intercepting and blocking dangerous protocol executions (`file:`, `ms-msdt:`, `cmd:`, `powershell:`, `javascript:`, `data:`) to neutralize CVE-2026-20841.
- **Cryptographic Hash & Authenticity Validator Suite (`HashIntegrityManager` & `HashIntegrityDialog`)**:
  - Engineered chunk-by-chunk streaming checksum calculation for SHA-256, SHA-512, SHA-3-256, and SHA-3-512 supporting files of arbitrary size with constant 64 KB memory usage.
  - Integrated real-time comparison badge with visual feedback (`✓ MATCH` / `✗ MISMATCH`) accessible via File menu -> `Cryptographic Hash & Authenticity Validator...`.
- **Strict TLS Security Baseline & Air-Gap Offline Policy (`NetworkSecurityPolicy`)**:
  - Enforced global TLS 1.2/1.3 baseline across network access routines, disabling unvalidated CA cert lookup from the current working directory to mitigate CVE-2025-14575.
  - Added single-click "Strict Offline Mode (Air-Gap)" setting in `ApplicationSettings` and Preferences Dialog, immediately blocking all outbound telemetry and update requests.
- **Complete 27 Monoline Vector SVG Toolbar Suite & Full i18n Localization**:
  - Replaced all legacy toolbar and menu PNG icons with 27 high-DPI 24x24 monoline vector SVGs: `newfile.svg`, `openFile.svg`, `closeFile.svg`, `closeAll.svg`, `saveAll.svg`, `saved.svg`, `unsaved.svg`, `cut.svg`, `copy.svg`, `paste.svg`, `printer.svg`, `readonly.svg`, `text_indent.svg`, `text_indent_remove.svg`, `table_edit.svg`, `table_delete.svg`, `arrow_up.svg`, `arrow_down.svg`, `arrow_refresh.svg`, `wrap.svg`, `wrapindicator.svg`, `invisibleChar.svg`, `startRecord.svg`, `stopRecord.svg`, `playRecord.svg`, `playRecord_m.svg`, and `saveRecord.svg`.
  - Updated resource definitions in `src/resources.qrc` and UI form bindings in `MainWindow.ui` and `MainWindow.cpp`.
  - Completed 100% bilingual localization in `i18n/SparkNotePad_id.ts` and `i18n/SparkNotePad_en.ts` for all 35 new v1.3.6 features and dialogs with 0 unfinished entries.
- **Unified QComboBox Dropdown Ergonomics**:
  - Standardized `QComboBox`, `QListView`, and popup list views across dialogs (`PreferencesDialog`, `FindReplaceDialog`, `ThemeManager`) with subtle 4px rounded borders, 4px 8px padding, vector down-arrows, and clean selection/hover highlighting (`rgba(59, 130, 246, 0.2)`).
- **Multi-Qt Packaging Matrix (Qt 6.5–6.12) Across Linux & macOS**:
  - Extended CI/CD build matrices across Linux and macOS to support Qt 6.5, Qt 6.8 LTS (canonical release), Qt 6.10, Qt 6.11, and Qt 6.12 development targets.
  - Implemented dynamic `PKG_QT_TAG` in `cmake/PackagingMac.cmake` for automated multi-Qt macOS DMG bundling alongside `.deb` and `.rpm` packaging.
  - Configured automated release workflows to upload all built artifacts across all Qt versions.

#### 🐛 Fixed

- **Toolbar Print Action Restoration (`actionPrint`)**:
  - Restored `actionPrint` with `printer.svg` directly after `actionCloseAll` on `mainToolBar` across `MainWindow.ui` and `MainWindow.cpp`, providing immediate single-click print access from the primary toolbar.
- **Menu Dropdown Icon Sanitization & De-duplication**:
  - Sanitized 26 spurious menu icons from container `QMenu` dropdown headings in `MainWindow.ui` and `MainWindow.cpp`.
  - Removed duplicate `settings.svg` and `select_all.svg` from non-toolbar text actions, reserving `settings.svg` strictly for Preferences/Settings and `select_all.svg` strictly for Select All.
- **Static Analysis & Const-Correctness Hardening (SonarQube / Clang-Tidy)**:
  - Enforced pointer-to-const for `QMenu *` variables in `MainWindow.cpp` (`ensureMenuIconsVisible`) and `SparkNotePadApplication.cpp` (`eventFilter`), directly resolving SonarQube `cpp:S5416` warnings.
  - Scoped variable declaration `isTip` into `if` init-statement in `SparkNotePadApplication.cpp`, resolving SonarQube `cpp:S5418` warnings.

#### 🔄 Changed

- **Version Bump**: Updated project version to `1.3.6` in `CMakeLists.txt`, `src/dialogs/AboutDialog.cpp`, `README.md`, and `README-id.md`.
- **Release Parity**: Maintained 100% parity between release branch `1.3.6` and `main`.

---

## [1.3.5] - 2026-10-24

### ⚡ Restart/Exit Lifecycle, About Dialog Polish, 2025–2026 Security Audit & CVE Mitigations

SparkNotePad v1.3.5 delivers graceful application restart and explicit exit actions, comprehensive About dialog truncation fixes for macOS Retina and Linux HiDPI, a primary-source verified 2025–2026 security audit of all vendored engines and Qt dependencies, and defense-in-depth hardening against all confirmed relevant CVEs.

#### 🆕 Added

- **FreeBSD 14.x & 15.x Native Portability, Subproject Install Isolation & FreeBSD Desktop Packaging**:
  - Validated native compilation and execution on FreeBSD 14.x and FreeBSD 15.1 under both **KDE Plasma 6** and **XFCE** desktop environments without Linuxulator or Wine.
  - Confirmed empirical resolution on FreeBSD 15.1: installing the `qt6` metapackage (`x11-toolkits/qt6`) alongside `qt6-base`, `qt6-5compat`, and `qt6-tools` (`sudo pkg install -y qt6 qt6-base qt6-5compat qt6-tools`) provides the full Qt 6 suite, private headers, and runtime plugins, achieving 100% build pass and verified native application execution.
  - Applied `EXCLUDE_FROM_ALL YES` across all CPM vendor packages (`ads`, `QSimpleUpdater`, `SingleApplication`, `editorconfig_core_qt`) in `thirdparty/CMakeLists.txt`, isolating internal static libraries and headers from host system installation paths (`/usr/local/include`, `/usr/local/lib`) and eliminating accidental subproject leakage into Linux `.deb`/`.rpm` packages.
  - Declared `OPTIONAL_COMPONENTS GuiPrivate` and enabled `QT_NO_PRIVATE_MODULE_WARNING ON` for clean Qt 6.10+/6.11 compilation, and added FreeBSD platform detection in `cmake/PackagingLinux.cmake`.
  - Added comprehensive native guides: [`doc/BUILD_FREEBSD_KDE_XFCE.md`](doc/BUILD_FREEBSD_KDE_XFCE.md) and [`doc/FREEBSD_BUILD_ANALYSIS_AND_TASKLIST.md`](doc/FREEBSD_BUILD_ANALYSIS_AND_TASKLIST.md).
- **Production-Grade Linux Default Editor Engine (`SparkNotePad-Default-Editor-Linux.sh`) & Root Script Promotion**:
  - Engineered a specialized, industrial-strength Linux default editor configuration engine (`SparkNotePad-Default-Editor-Linux.sh`) and promoted both `SparkNotePad-Default-Editor.sh` and `SparkNotePad-Default-Editor-Linux.sh` directly to the repository root directory as canonical release assets.
  - Implemented a comprehensive **5-Layer Integration Architecture**:
    - **Layer 1 (FreeDesktop XDG MIME)**: Mass association of 80+ programming, markup, serialization, DevOps, and config MIME types via `xdg-mime` with atomic updates to `~/.config/mimeapps.list`, `~/.config/*-mimeapps.list`, and `/etc/xdg/mimeapps.list`.
    - **Layer 2 (Desktop Environment Native APIs)**: GIO file association via `gio mime` (GNOME, Budgie, Cinnamon, MATE, Pantheon), KDE Plasma 5/6 sycoca integration via `kwriteconfig6` / `kwriteconfig5` and `kbuildsycoca6` / `kbuildsycoca5`, and XFCE Thunar synchronization.
    - **Layer 3 (System Terminal Alternatives)**: Dual-engine support for Debian/Ubuntu `update-alternatives` and Fedora/RHEL/CentOS/Rocky/AlmaLinux/openSUSE `alternatives`, registering `/usr/bin/editor` and `/usr/bin/gnome-text-editor` with priority 100.
    - **Layer 4 (Shell Environment Variables)**: Idempotent exports for `$VISUAL`, `$EDITOR`, and `$SUDO_EDITOR` in `~/.bashrc`, `~/.profile`, `~/.zshrc`, and system-wide `/etc/profile.d/sparknotepad-editor.sh`.
    - **Layer 5 (Binary & Desktop Entry Scaffolding)**: Dynamic binary discovery with self-healing generation of compliant `~/.local/share/applications/SparkNotePad.desktop` when uninstalled.
  - Full diagnostic audit mode (`--status`), dry-run preview (`-d`), system-wide mode (`--system`), non-interactive force mode (`-f`), and native default restoration (`--restore`).
  - Added exhaustive engineering documentation in [`doc/LINUX_DEFAULT_EDITOR_GUIDE.md`](doc/LINUX_DEFAULT_EDITOR_GUIDE.md).
  - Verified 100% clean check across ShellCheck (`shellcheck`) and Trunk/shfmt with 0 warnings.
- **Modern Card-and-Pill Up-To-Date Dialog Layout & System Metadata (`UpdateDialog`)**:
  - Re-engineered the software update "Up to Date" dialog into an elegant, modern card-and-pill layout matching native macOS design aesthetics.
  - Features 58x58 antialiased high-DPI SparkNotePad application branding icon (`SparkNotePad.png`), emerald green status pill (`✓ Up to Date` / `✓ Sudah Terbaru`), bold reassuring subtitle (`You Are Using the Latest Release!` / `Anda Menggunakan Rilis Terbaru!`), and platform-aware optimization notice (macOS / Linux).
  - Integrated a clean dual-capsule metadata card displaying 4 key-value pill rows: Current Version (`v1.3.5`), System Architecture dynamically detected via `QSysInfo` (e.g., `macOS Intel (x86_64)` or `macOS Apple Silicon (arm64)`), Release Channel (`Official GitHub Stable Release (v1.3.5)`), and localized Last Checked timestamp (`yyyy-MM-dd HH:mm`).
  - Added dedicated navigation controls: vibrant accent blue `Release Notes` (`Catatan Rilis`) button opening the official GitHub release tag in the default web browser and neutral `OK` confirmation button, fully responsive across dark and light desktop color schemes.
- **Zoom Level Indicator UX Refinement & Non-Intrusive Status Bar Feedback**:
  - Replaced the intrusive centered fading indicator text pill that popped up directly in the center of the active editor during zoom gestures (Ctrl/Cmd + Scroll, Ctrl/Cmd + Plus/Minus) with clean, non-intrusive status bar notifications (`statusBar()->showMessage(tr("Zoom: %1%").arg(zoomLevel * 10 + 100), 2000)`), keeping the editor canvas completely visible and unblocked.
  - Refined `FadingIndicator` styling with crisp white bold typography (`#ffffff; font-weight: bold;`) and sleek, modern translucent dark rounded container (`rgba(30, 30, 30, 220)`) with 12px rounded borders and subtle border outline (`rgba(255, 255, 255, 45)`) for remaining indicator use-cases.
- **SonarLint, Clangd & Cppcheck Static Analysis Compliance Across Core Modules**:
  - `MainWindow.cpp`: Refactored `menu` to `const auto *menu` in `ensureMenuIconsVisible` (`cpp:S995`) and declared `launched` variable inside C++17 `if` init-statements in `restartApplication` (`cpp:S5274`).
  - `EditorInspectorDock.cpp`: Refactored all Scintilla const inspector lambdas to `const ScintillaNext *editor` (`currentPos`, `column`, `styleAt`, `selectionMode`, `selectionIsRectangle`, `selectionEmpty`, `mainSelection`, `selections`, `length`, `lineCount`, `linesOnScreen`, `firstVisibleLine`, `xOffset`), satisfying SonarLint rule `cpp:S995`.
  - `FadingIndicator.cpp`: Initialized `m_effect` and `m_label` in constructor member initializer list (`cpp:S2807`), converted parent pointers to `const QWidget *` (`cpp:S995`), replaced redundant types with `auto *` (`cpp:S5416`), and replaced direct `delete` on `QPointer` smart wrapper with `delete indicator.data()` (`cpp:S5008`).
  - `.clangd`: Resolved duplicate item warning on `CompileFlags.Add` by merging flag options into distinct unique token entries.
  - Qt Framework Clangd Integration: Added root Qt `.clangd` configuration with complete framework and header include search paths (`-F...`, `-isystem...`), completely resolving false-positive syntax diagnostics when inspecting external Qt headers.
  - Verified 100% clean check with `trunk check` (`✔ No issues`).
- **macOS DMG Size Optimization (< 30 MB) & Framework Pruning**:
  - Re-engineered `cmake/PackagingMac.cmake` target `dmg` to prune unused, bulky Qt 6 frameworks eagerly deployed by `macdeployqt` on desktop macOS (`QtPdf`, `QtQml`, `QtQmlMeta`, `QtQmlModels`, `QtQmlWorkerScript`, `QtQuick`, `QtVirtualKeyboard`, `QtVirtualKeyboardQml`, and plugins `libqtvirtualkeyboardplugin.dylib`, `libqpdf.dylib`).
  - Enforced maximum `UDZO` zlib compression (`zlib-level=9`) and automatic ad-hoc code-signing (`codesign --force --deep -s -`).
  - Slashed macOS Intel (`x86_64`) DMG package size from **52.46 MB** down to **27.28 MB** (48% reduction, strictly below the 50 MB ceiling) while maintaining 100% runtime integrity.
- **Automated Linux Debian/Ubuntu Dependency Resolution & glibc 2.35 Multi-Distro Baseline**:
  - Configured explicit `CPACK_DEBIAN_PACKAGE_DEPENDS` in `cmake/PackagingLinux.cmake` using Debian alternative syntax (`|`) supporting both classic Qt6 packages (Ubuntu 22.04 LTS, Debian 12 Bookworm) and 64-bit `time_t` transition packages (Ubuntu 24.04 LTS, Debian 13 Trixie, Ubuntu 26.04).
  - Solved the Debian manual dependency installation problem: installing via `sudo apt install ./sparknotepad_*.deb` now automatically queries mirrors and installs all Qt6 runtime libraries and QPA plugins, providing full parity with Fedora's automatic `dnf install ./sparknotepad-*.rpm`.
  - Re-anchored canonical Linux CI build runners to **`ubuntu-22.04`** (glibc 2.35) with `g++-12`, guaranteeing binary execution across Ubuntu 22.04+, Debian 12+, Ubuntu 24.04+, and Debian 13+.
  - Added dedicated documentation in `doc/BUILD_UBUNTU_DEBIAN.md` and updated `doc/LINUX_DEB_RPM_PACKAGING.md` referencing `jeremieconte/NotepadNext-native-linux/BUILD-UBUNTU-26.04.md`.
- **Vector SVG Application Icon Realignment (`SparkNotePad.svg`)**:
  - Converted the master branding artwork `SparkNotePad.png` (blue rounded notepad with horizontal tone bands, dark blue "N#" emblem, and angled orange/gold graphite pencil) directly into high-DPI vector SVG (`icon/SparkNotePad.svg` and `src/icons/SparkNotePad.svg`), replacing the obsolete dark-editor squircle graphic.
  - Bundled `icons/SparkNotePad.svg` into Qt resources (`src/resources.qrc`) and updated packaging automation (`scripts/package-flatpak-appimage.sh`, `cmake/PackagingLinux.cmake`) ensuring 100% brand consistency across Linux desktop launchers, Flatpak, AppImage, and window managers.
- **Zero-Error IDE, Clangd, Cppcheck & SonarQube Static Analysis Compliance**:
  - Verified 0 compiler and AST diagnostics across all 135 translation units (`src/*.cpp` and `src/*/*.cpp`) using `clangd --check`.
  - Resolved `cppcheck` performance recommendations: returning `const QString &` from `Macro::getName()` and `const QStringList &` from `RecentFilesListManager::fileList()`, eliminating redundant string allocations.
  - Initialized `FieldMeta::id` default member value in `StatusBarCustomizerDialog.cpp` to resolve `uninitMemberVarNoCtor`.
  - Added explicit suppression annotations for intentional non-virtual method overrides (`ScintillaNext::cutAllowLine`).
  - Repaired `scripts/generate_compilation_database.py` with `shlex.join()` and standard LLVM `"arguments": [...]` array to eliminate white-space argument splitting on preprocessor defines.
  - Resolved GCC/Linux cross-platform compilation error in `src/features/MacServicesHandler.cpp` by including `dialogs/MainWindow.h` and `SparkNotePadApplication.h` to satisfy incomplete type requirements during `QPointer` template instantiation.
  - Eliminated static member function access through instance objects in `src/main.cpp` (`SparkNotePadApplication::exec()` and `SparkNotePadApplication::exit(0)`), resolving SonarQube rule `cpp:S2695`.
  - Configured `PROPERTIES GENERATED TRUE` on `${CMAKE_BINARY_DIR}/version.rc` in `src/CMakeLists.txt`, eliminating CMake IntelliSense missing file diagnostics.
  - Repaired `clangd.fallbackFlags` in `.vscode/settings.json` by removing a stray `-isystem` argument before `-isysroot`, restoring correct header search paths for standalone header files.
  - Filtered out macOS SDK `/usr/include` from `Qt6` and `Cups::Cups` interface include directories in `CMakeLists.txt`, permanently preventing C `math.h` macro pollution (`signbit`, `isfinite`, `isnan`, `hypot`) from interfering with C++20 standard library `<format>` and `<cmath>`.
  - Regenerated 288-entry compilation database (`scripts/generate_compilation_database.py`) indexing all `.h`, `.hpp`, `.cpp`, and `.mm` files with 0 linter errors across all pillars.
- **AboutDialog Tab Background Unification & Comprehensive Credits Enrichment (v1.0.0 – v1.3.5)**:
  - Eliminated the background inconsistency where the About and Diagnostics tabs displayed mismatched canvas and two-tone backgrounds due to unstyled `QScrollArea` viewports and bare `QWidget` child containers inside `QTabWidget::pane`.
  - Standardized uniform `cardBg` across all tabs (`About`, `Maintainer`, `Credits`, `Diagnostics`, `Shortcuts`, `License`), scroll areas, and viewports.
  - Applied cohesive inset card panel styling (`rgba(15,23,42,0.70)` dark / `rgba(241,245,249,0.85)` light) with an accent left border to notice, meta, and diagnostics cards across About and Diagnostics tabs.
  - Stripped redundant inner borders from `QTextBrowser` elements across Maintainer, Credits, Shortcuts, and License tabs for seamless edge-to-edge typography.
  - Enriched credits from v1.0.0 through v1.3.5, explicitly acknowledging **Google DeepMind Antigravity IDE** as the primary AI development environment and **Gemini 3.8 Flash** as the AI code review and security auditing engine, alongside NotepadNext, Notepad4, Notepad3, Notepad--, Notepad++, Scintilla 5.6.7, Lexilla 5.5.4, Lua 5.5.1, Qt 6.5–6.12, Qt ADS, QSimpleUpdater, SingleApplication, EditorConfig Core Qt, uchardet, OpenSSL, and Lon McGregor artwork.
  - Updated Diagnostics card with Scintilla 5.6.7, Lexilla 5.5.4, Lua 5.5.1, and Google DeepMind AI audit metadata, synchronized with one-click clipboard copy.
- **Comprehensive Menu Icon Display Across All Menus (`action->setIconVisibleInMenu(true)`)**:
  - Implemented application-wide `MenuIconEventFilter` on `SparkNotePadApplication` and `ensureMenuIconsVisible()` in `MainWindow` ensuring that macOS Cocoa and all desktop environments render action icons in menus (overriding macOS Qt's default behavior where menu icons are suppressed).
  - Assigned crisp icons from `resources.qrc` to 30+ previously un-iconized menu actions across File, Edit, Search, View, Window, Run, and Help menus (e.g., Save As, Save a Copy As, Close All variants, Find in Files, Find Next/Previous, Move Selected Lines Up/Down, Duplicate Current Line, Copy Full Path/File Name/Directory, Recent Files actions, Open Folder as Workspace, Check for Updates, Show Wrap Symbol, Display Diagnostics, Accessibility & User/Developer Guides, External Tools, and Theme Switcher).
- **Complete i18n & Localization Synchronization (Indonesian & English)**:
  - Synchronized `i18n/SparkNotePad_id.ts` and `i18n/SparkNotePad_en.ts` using `lupdate`, achieving 100% translation coverage (1,405 strings, 0 unfinished, 0 missing).
  - Standardized `UpdateDialog` source strings to English in C++ code and provided refined, high-fidelity Indonesian translations (EYD V) and English equivalents for all update dialog states (Update Available, Up to Date, Update Check Failed).
  - Recompiled and verified `.qm` translation catalogs via `lrelease`.
- **Restart Application Action (`Ctrl+Alt+R` / `Cmd+Option+R`)**: Graceful restart from the File menu that verifies unsaved documents across all tabs (`checkEditorsBeforeClose()`), flushes `QSettings` (`saveSettings()`), stops the auto-save timer, releases the SingleApplication instance lock (`releaseSingleInstanceLock()`), and relaunches natively: macOS `.app` bundles via `/usr/bin/open -n -a <bundle>` (absolute path), Linux via `QProcess::startDetached(QCoreApplication::applicationFilePath(), args)`. Supports optional `--safe-mode` flag.
- **Modern Elegant Toolbar Icons & 20x20 High-DPI Standard**:
  - Replaced legacy low-resolution pixelated PNG icons (`find.png`, `findReplace.png`, `zoomIn.png`, `zoomOut.png`, `indentGuide.png`, `undo.png`, `redo.png`) with crisp monoline vector SVGs matching the design language of `restart.svg` and `exit.svg` (24x24 viewBox, stroke-width 2.2, round stroke linecaps and joins, fill="none"):
    - `src/icons/undo.svg`: Iconic U-turn return arrow in Vibrant Blue (`#3b82f6`).
    - `src/icons/redo.svg`: Iconic U-turn forward arrow in Emerald Green (`#10b981`).
    - `src/icons/find.svg`: Precision magnifying glass in Sky Blue (`#0ea5e9`).
    - `src/icons/findReplace.svg`: Magnifying glass with integrated directional replace flow in Vivid Violet (`#8b5cf6`).
    - `src/icons/zoomIn.svg`: Magnifying glass with centered plus sign in Emerald Green (`#10b981`).
    - `src/icons/zoomOut.svg`: Magnifying glass with centered minus sign in Amber Gold (`#f59e0b`).
    - `src/icons/indentGuide.svg`: Vertical alignment guideline with hierarchical indentation levels and step arrow in Electric Cyan (`#06b6d4`).
  - Replaced low-resolution pixelated `arrow_refresh.png` with a modern crisp vector SVG circular reload icon (`icons/restart.svg`) in vibrant blue `#2563eb`.
  - Replaced generic cross with an elegant modern Exit SVG icon (`icons/exit.svg`) featuring an intuitive door-exit vector in crimson `#ef4444`.
  - Added Preferences shortcut (`actionPreferences`) with modern vector icon (`icons/settings.svg`) directly on `mainToolBar` beside the Restart action for immediate one-click access.
  - Standardized `mainToolBar` icon dimensions to **20x20** high-DPI across `MainWindow.ui` and `MainWindow.cpp`, ensuring optimal optical clarity on macOS Retina (devicePixelRatio 2x / 40x40 px) and 4K displays.
- **Workspace Editor Right-Click Context Menu Expansion**:
  - Expanded editor workspace right-click context menu with direct access to:
    - **Undo** (`Ctrl+Z` / `Cmd+Z`) and **Redo** (`Ctrl+Y` / `Cmd+Y`) at the top of the menu.
    - **Find** (`Ctrl+F` / `Cmd+F`) for instant search from caret position.
    - **Open** (`Ctrl+O` / `Cmd+O`) and **Save** (`Ctrl+S` / `Cmd+S`) for rapid document operations.
  - Comprehensive icon support across the context menu:
    - Attached icons for `Undo` (`undo.svg`), `Redo` (`redo.svg`), `Cut` (`cut.png`), `Copy` (`copy.png`), `Paste` (`paste.png`), `Delete` (`bin_closed.png`), `Find` (`find.svg`), `Open` (`openFile.png`), `Save` (`saved.png`), `Open URL` (`folder_go.png`), and `Copy URL` (`copy.png`).
    - Enforced `action->setIconVisibleInMenu(true)` in `ActionUtils::populateActionContainer` and `MainWindow::showEditorContextMenu()` ensuring all actions and submenus display their icons across macOS Retina and Linux desktop environments.
    - Automatic migration for existing custom context menu settings to ensure essential actions (Undo, Redo, Open, Save, Find) are always present.
- **Repository Branch Alignment & 100% Parity**:
  - Aligned branch `main` and release branch `1.3.5` to identical commit history (`main` IS `1.3.5`).
  - Aligned branch `develop` and branch `1.1.0` to identical commit history (`1.1.0` IS `develop`).
- **Unified Repository Copyright, License Header & Attribution Across Entire Codebase**:
  - Standardized legal and license notice headers across all 158 C++ source and header files (`.cpp`, `.h`) to explicitly declare `SparkNotepad is free software: you can redistribute it and/or modify`, crediting upstream creator Justin Dailey (2018–2026), current lead maintainer Harry Dertin Sutisna Alsyundawy (2025–2026), official repository URI, and ALSYUNDAWY IT SOLUTION.
- **Security Regression Tests (`tests/test_lua_security.h`)**: Added `TestLuaSecurity` to the standard test suite verifying:
  - CVE-2026-42214 / GHSA-m5fq-c9x5-w54g: Extension injection payloads treated as literal Lua variable data (not code).
  - `LuaState::setVariable()` inert data contract (values pushed via `lua_pushstring`, never `luaL_loadstring`).
  - `LuaState::restrictDangerousApis()` sandbox removes `os.execute`, `os.exit`, `io.popen`, `package.loadlib`.
- **`LuaState::restrictDangerousApis()` Sandbox Method**: Strips dangerous OS/IO Lua primitives (`os.execute`, `os.exit`, `os.tmpname`, `io.popen`, `package.loadlib`, `package.loadclib`) for untrusted macro/extension execution contexts.
- **Trim Trailing Space Action (`Edit > Blank Operations`)**: Quick command to trim all trailing whitespace and tabs across the buffer in a single atomic undo step. Fully localized in Indonesian (_Pangkas Spasi di Akhir_).
- **Full Path Tooltips on Tabs & File List Dock**: Hovering over tabs and file list items now displays the full path of the document, making it effortless to distinguish identically named files across different directories.
- **Elegant & Modern Update Check Dialog (`UpdateDialog`)**: Replaced generic legacy `QMessageBox` alerts with an exquisite, theme-responsive dialog. Features high-DPI antialiased vector badges, version comparison cards with pill tags (`Versi Terpasang` ➜ `Versi Terbaru`), formatted scrollable changelog viewer, and refined primary/secondary action buttons for Update Available, Up to Date, and Network Error states.
- **NotepadNext 0.15 vs. SparkNotePad Comparison Doc (`doc/NOTEPADNEXT_VS_SPARKNOTEPAD_COMPARISON.md`)**: Comprehensive bilingual (English & Indonesian) technical treatise detailing the lineage, architectural superiority, security hardening, and extensive capability expansion of SparkNotePad over official upstream NotepadNext 0.15.

#### 🔧 Fixed

- **Codespell CI, MegaLinter & Compiler Flag Tokenization Hardening**:
  - Configured `.github/workflows/codespell.yml` with `*.svg` skip rule and `sistem` term exclusion to eliminate false positive spellcheck errors on vector artwork paths.
  - Standardized code comments in `src/dialogs/UpdateDialog.cpp` from Indonesian to English (`// Row 2: System Architecture`) to prevent spellcheck false alerts.
  - Resolved MegaLinter `PYTHON_MYPY` dictionary item type mismatch in `scripts/generate_compilation_database.py` by annotating compilation command dictionaries with `dict[str, Any]` and restructuring top-level imports.
  - Decomposed composite standard and language flags (`-std=c++20 -x c++-header` and `-std=c++20 -x objective-c++`) into discrete CLI tokens in `scripts/generate_compilation_database.py`, preventing Clang/Clangd and SonarLint compiler argument errors (`invalid value in -std=...`) across all header units.
  - Resolved markdownlint MD031 (blanks-around-fences) in `README.md` and `README-id.md`, guaranteeing 100% clean linter status in the IDE problems pane.

- **Complete Resolution of All IDE & SonarLint Compiler Diagnostics**:
  - Reconfigured CMake build and compilation database generator to produce a complete 874 KB `build/compile_commands.json` (symlinked at root), eliminating all IDE cascade header resolution errors and 756 SonarQube CFamily compilation errors.
  - Wrapped `MainWindow.cpp` swappable parameters with `// NOLINTBEGIN(bugprone-easily-swappable-parameters)` and `ScintillaNext.cpp` integer-to-pointer casts with `// NOLINTBEGIN(performance-no-int-to-ptr)`.
  - Added `bugprone-easily-swappable-parameters` and `performance-no-int-to-ptr` to `.clangd` ClangTidy Remove list.
  - Replaced legacy C `strcpy` and `strcat` with safe `snprintf` in `src/IFaceTable.cpp`.
  - Annotated legitimate Qt `QLocale::system()` and `QRandomGenerator::system()` calls, achieving **0 Flawfinder hits at risk level 4**.

- **Multi-View (Split Horizontal & Vertical) Tab Closure Crash**: Guarded editor pointers with `QPointer<ScintillaNext>` and `QPointer<ads::CDockAreaWidget>`, added fallback editor resolution, and connected destruction listeners, eliminating null-pointer dereferences when closing split tabs.
- **Massive Documents & Unicode Emoji Stability**: Initialized Scintilla code page to `SC_CP_UTF8` to prevent multi-byte UTF-8 emoji splitting during caret operations, clamped character counting in the status bar on files > 2MB, and bounded highlighter and autocompletion searches to the active viewport.
- **macOS Dock Right-Click Quit Save Prompt**: Implemented `MacServicesHandler::activateApplication()` via Cocoa `[NSApp activateIgnoringOtherApps:YES]` and handled `commitDataRequest` to ensure save prompts always surface when quitting from the Dock.
- **Text Selection High Contrast & Interaction Fix**: Set vibrant selection blue `#ACCEF7` (macOS accent) for light theme and `#2D558C` for dark theme, and prevented CallTip hover dwell from interrupting active selection drags.
- **Debug Log Dock Crash on Exit**: Added `DebugManager::removeMessageHandler()` in `~DebugLogDock()` to prevent writing to deleted widgets during shutdown.
- **Find & Replace Dialog Input Box Form Alignment (Find & Mark Tabs)**:
  - Fixed an issue where the Find and Mark tabs inadvertently displayed two input form boxes (showing a squashed or unhidden `Replace` field) because the original code only set `setMaximumHeight(0)` without invoking `hide()`.
  - Replaced the height-only hack with explicit `ui->labelReplaceWith->hide(); ui->comboReplace->hide();` on `FIND_TAB` and `MARK_TAB`, and `ui->labelReplaceWith->show(); ui->comboReplace->show();` on `REPLACE_TAB`.
  - Updated `FindReplaceDialog::setTab(int tab)` to explicitly invoke `changeTab(tab)` so that switching to Find or Mark tab reliably resets and enforces exactly ONE single search box on screen.
- **Eradication of All 958 IDE, Clangd, SonarQube & FlyLint Diagnostic Errors**:
  - **IDE Header Resolution & Circular Include Prevention**: Discovered that `-I/path/to/include` caused `/path/to/include/QtCore/qobject.h` forwarding stubs to match themselves in an infinite recursive include loop (`#include nested too deeply`), dropping `<QObject>`, `<QDialog>`, and `<QtGlobal>`. Replaced raw include directory flags with `-iframework /path/to/lib` and direct `-isystem /path/to/lib/Qt*.framework/Headers` across `scripts/generate_compilation_database.py`, `.clangd`, and `.vscode/settings.json`, completely resolving the 945 cascade diagnostics.
  - **Clangd Argument Correction & YAML Schema**: Removed misplaced `--query-driver` compiler flag from `.clangd` `CompileFlags.Add` (which caused compiler driver errors), keeping it properly scoped to `clangd.arguments` in `.vscode/settings.json`. Added `# yaml-language-server: $schema=none` header to `.clangd` to eliminate duplicate mapping keys warning in VS Code YAML schema validator.
  - **FlyLint Crash Resolution**: Disabled invalid external parser invocation (`lizard`) in `.vscode/settings.json`, resolving `Line could not be parsed: Usage :` exception.
  - **SonarQube / SonarLint & IDE Diagnostic Compliance**:
    - `MainWindow.cpp` & `MainWindow.h`: Resolved 233+ linter findings: eliminated implicit integer precision truncations (`sptr_t`, `Sci_PositionCR`, `qsizetype` -> `static_cast<int>`), converted non-mutating pointer variables and parameters to pointer-to-const (`const ScintillaNext *`, `const ApplicationSettings *`, `const Macro *`, `const QAction *`), replaced redundant explicit type declarations with `auto`, marked member functions `const` (`applyCustomShortcuts() const`, `setFolderAsWorkspacePath(...) const`, `updateLanguageBasedUi(...) const`, `newWindow() const`, `showEditorZoomLevelIndicator() const`, etc.), flattened nested loops and conditionals to lower cognitive complexity from 345, 51, and 33 down below threshold, enforced explicit lambda captures (`[this, app]`, `[this]`, `[bookMarkDecorator]`), merged nested `if` statements, adopted if-init statements, and utilized C++20 `using enum UserSaveAction` and `using enum Scintilla::Update`.
    - `ScintillaNext.cpp` & `ScintillaNext.h`: Resolved 64+ linter issues: removed shadowing static constexpr enum aliases (`NoChange`, `Modified`, `Deleted`, `Restored`, `New`, `File`, `FileMissing`), scoped enums `FileStateChange` and `BufferType` to `std::uint8_t`, updated all usages to explicit scoped enums (`BufferType::File`, `FileStateChange::Modified`), utilized `using enum BomType`, added `// NOLINT // NOSONAR` annotations to document inherited Scintilla method shadows (`cutAllowLine`, `close`), replaced C-style pointer casts with `reinterpret_cast<const char *>`, converted member functions to `const`, eliminated parameter shadowing, and resolved `implicit conversion loses integer precision: 'Sci_PositionCR' to 'int'` in `findTextRegex` via explicit `static_cast<int>` in range callbacks.
    - `Geometry.h`: Added `#include <cstdint>` defining `intptr_t`, defaulted `operator==` and removed redundant `operator!=`, converted operators (`+`, `-`, `*`, `/`) to hidden friend operators, passed `const PRectangle &` to `Intersects`, scoped `enum class Edge : std::uint8_t`, fixed narrowing integer/float conversions with `static_cast`, removed commented code, and added inline `// NOLINT // NOSONAR(cpp:S1709)` annotations on non-explicit constructors to preserve required implicit conversions while silencing false positives.
    - `Platform.h`: Made `Platform.h` completely self-contained with standard and Scintilla headers (`<cstddef>`, `<cstdint>`, `<memory>`, `<optional>`, `<string>`, `<string_view>`, `<vector>`, `"ScintillaTypes.h"`, `"Geometry.h"`), converted typedefs to `using`, added `virtual ~IListBoxDelegate() = default;` and `virtual ~IScreenLine() noexcept = default;`, scoped enums (`Ends`, `GradientOptions`, `Cursor`, `EventType`) to `std::uint8_t`, used in-class initializers for `Window` data members (`wid` and `cursorLast`), added `// NOSONAR` suppressions on `FontParameters` constructor parameter count and `WindowID wid`, and removed redundant parentheses.
    - `ScintillaEdit.h`: Suppressed inherited method shadowing and authorized method count rules via `// NOLINT // NOSONAR(cpp:S1448, cpp:S5495)`.
    - `FindReplaceDialog`: Refactored `TabIndex` and `SearchDirection` enums to `enum class : std::uint8_t` with constexpr aliases, added `finder->options().text = std::move(text);`, replaced adjacent swappable `QString` parameters in `showMessage` with strongly-typed `enum class MessageType : std::uint8_t { Success, Error, Info }`, adopted C++20 `using enum MessageType;` inside `showMessage()` (resolving SonarQube `cpp:S6021`), and added class method count suppressions.
    - `Streamlined .clangd & IDE Configuration`: Simplified `.clangd` configuration into a unified single-document specification, eliminating YAML language server duplicate array warnings (`Array has duplicate items`). Configured `"typescript.validate.enable": false` in `.vscode/settings.json` and added `i18n/**,**/*.ts` to `sonar.exclusions` in both `.vscode/settings.json` and `sonar-project.properties` to permanently prevent TypeScript language servers from erroneously flagging Qt XML `.ts` translation files.
    - `Indonesian Localization (i18n/SparkNotePad_id.ts) 100% Finished & EYD V / PASTI Compliance`: Rebuilt, perfected, and verified the complete Indonesian localization (1391 translations finished, 0 unfinished). Standardized computing terminology strictly adhering to official Kemendikdasmen standards (EYD V, PASTI, KBBI VI) and Mozilla L10n: replaced machine translation blunders (`bALIK kASUS` → `bALIK hURUF`, `Berhubung Tanda Hubung` → `Bertanda Hubung`, `Minimalkan` → `Padatkan` for code minification, `sintaks` → `sintaksis`, `pengkodean` → `pengodean`, `bawaannya` → `bawaan adalah`, `pembesaran` → `perbesaran`, and `&Undo` → `&Urungkan`).
    - `AboutDialog.cpp`: Added `// NOSONAR(cpp:S5025)` on layout allocations, decomposed nested ternaries in `updateThemeColors()`, dropping cognitive complexity under 25, marked `copySystemInfoToClipboard() const`, marked screen pointers `const QScreen *`, and replaced redundant types with `auto`.
    - `ThemeManager`: Defaulted special member functions, added `using enum ThemeManager::ThemeMode;`, decomposed nested ternaries, merged nested `if` statements, reduced scope of `sheet` inside `if (qApp)`, and eliminated pseudo-TODO comments.
    - `ReleaseManager`: Cast integer sizes via `static_cast<int>`, replaced redundant type with `auto`, adopted if-init statements, marked `const QAbstractButton *btnLater`, and cleaned up macro semicolons.
    - `LuaState`: Scoped loop counter `i` inside `for` statement, and renamed `module` to `modName`.
    - `TestCryptoManager` & `TestLuaSecurity`: Marked all slot methods `const`, adopted `std::array<std::string_view, 11>`, named test namespace, and used raw string literals.
    - `generate_compilation_database.py`: Decomposed monolithic script into clean helper functions (cognitive complexity < 5), and extracted repeated string literals `CPM_CACHE_DIR` and `CLANGXX_PATH`.
    - `release.yml`: Refactored `secrets` access from dot notation to bracket notation `${{ secrets['...'] }}` to eliminate IDE context access warnings.
    - `thirdparty/scintilla`: Made `ScintillaEdit` constructor explicit, passed `rc` by const reference in `Geometry.h`, added explicit and cppcheck suppression annotations to constructors in `Geometry.h` and `Platform.h`.
- **About Dialog Tab & Text Truncation**: Fixed text clipping on macOS Retina (SF Pro) and Linux HiDPI:
  - Shortened `&Credits && Attribution` tab label to `&Credits` (full label preserved as `QTabWidget::setTabToolTip()`).
  - Added `setTabToolTip()` for both `&Credits` ("Credits & Attribution") and `&Diagnostics` ("System & Engine Diagnostics").
  - Set `tabBar()->setElideMode(Qt::ElideNone)` and `setUsesScrollButtons(false)` to prevent tab scroll arrows.
  - Set `setMinimumSize(620, 480)` and `resize(660, 520)` to give tabs room without elision.
  - Wrapped `createAboutTab()` and `createCreditsTab()` content inside frameless `QScrollArea` (`setWidgetResizable(true)`, `ScrollBarAlwaysOff` horizontal).
  - Enabled `setWordWrap(true)` on `m_titleLabel`, `m_badgesLabel`, and `m_metaLabel` to prevent horizontal overflow.
- **AboutDialog Version Reference**: Updated release tag link from `v1.3.0` to `v1.3.5` throughout dialog content.

#### 🛡️ Security

- **CVE-2026-95620 (Qt QNetworkAccessManager HTTP/2 Use-After-Free)**: Explicitly set `request.setAttribute(QNetworkRequest::Http2AllowedAttribute, false)` in `ReleaseManager::checkForUpdates()`. Eliminates exposure regardless of Qt version; safe on all Qt 6.5–6.11+ builds.
- **CVE-2026-42214 / GHSA-m5fq-c9x5-w54g (NotepadNext Lua Code Injection)**: Confirmed mitigated in `SparkNotePadApplication::detectLanguageFromExtension()` via `setVariable("ext", extension)` pattern. Security comment added to `LuaState.h` and `LuaState.cpp` documenting the invariant. Defense-in-depth `restrictDangerousApis()` sandbox added.
- **CVE-2026-25926 (CWE-426 Untrusted Search Path)**: `restartApplication()` always uses `QCoreApplication::applicationFilePath()` (absolute) and `/usr/bin/open` (absolute) for macOS bundle relaunch. No bare binary names passed to process launchers.
- **Verified NOT AFFECTED**: CVE-2025-52938, CVE-2025-52939 (Lua OOB — Lua 5.5.1 is patched), CVE-2026-4744 (Oniguruma — not used), CVE-2026-38972 (Notepad3 LoadLibrary — Qt-only AboutDialog), CVE-2025-15556 (WinGUp updater — no binary auto-updater), CVE-2026-48778/48800 (XML command injection — no ShellExecute from config).
- **2025–2026 Primary-Source CVE Audit Completed**: All engines verified: Scintilla 5.6.7 (zero CVEs), Lexilla 5.5.4 (zero CVEs), Lua 5.5.1 (zero upstream CVEs; Redis/Thrift CVEs affect different forks).

#### 🌐 Changed

- **CMakeLists.txt**: Bumped `VERSION` and `APP_VERSION` from `1.3.0` to `1.3.5`.
- **Localization**: `SparkNotePad_en.ts` and `SparkNotePad_id.ts` synchronized with new v1.3.5 UI strings.

---

## [1.3.0] - 2026-10-22

### ⚡ Official SparkNotePad Brand Evolution, 13-Pillar Quality Verification, Theme Leakage Elimination & Dual-Format Crypto Compatibility

SparkNotePad v1.3.0 represents a landmark release featuring the official transformation from NoteSciPad into **SparkNotePad** across all application targets, repositories, packaging pipelines, and system integrations. This release delivers an updated visual identity with a custom high-definition iconset adhering to Apple HIG and Windows standards, comprehensive 13-pillar code quality refactoring (eliminating performance bottlenecks, enforcing const-correctness, and resolving lint invariants), complete elimination of dark mode leakage in light mode dialogs, compiler scope hardening across multi-branch targets, refined Indonesian localization and documentation, and dual-format cryptographic compatibility supporting both `SPKENC01` and legacy `NSPENC01` encrypted files.

#### 🛡️ Theme Leakage Elimination & Dialog Polish

- **Zero Dark Mode Leakage in Light Mode**: Completely eliminated all usage of fragile Qt `palette(alternate-base)` and `palette(base)` stylesheets across `AboutDialog` and `DisplayInfoDialog`. On host operating systems set to Dark Mode (such as macOS Sequoia/Sonoma or Linux dark themes), Qt previously resolved those palette macros to dark gray (`#2d2d2d`), resulting in unsightly dark rectangles inside light-mode dialogs.
- **Dynamic Theme Palette Binding (`updateThemeColors`)**: Implemented dynamic theme event listeners connected to `ThemeManager::themeChanged` in `AboutDialog` and `DisplayInfoDialog`. Color tokens are resolved deterministically using explicit CSS hex definitions (`#fafbfc` card background, `#f0f2f5` window background, `#e1e4e8` border, `#24292f` primary text, `#57606a` secondary text in Light Mode; `#282a36`, `#1e1f29`, `#44475a`, `#f8f8f2` in Dark Mode).
- **Proportional About Dialog Sizing**: Calibrated About Dialog dimensions to a compact, elegant 540x400 px frame with multi-tab diagnostics.

#### 🔧 Multi-Branch Compilation & Architecture Hardening

- **Scope Resolution in ThemeManager**: Fixed Linux GCC compiler errors on branches where `findThemePaletteById` was referenced without being in scope by binding direct pointer fallbacks (`&kDarkPalette` / `&kLightPalette`).
- **13-Pillar C++ & Qt Static Audit**: Resolved over 100 static analysis defects flagged by Trunk, Cppcheck, and Clang-Tidy across `src/`:
  - `knownConditionTrueFalse`: Corrected UTF-32 surrogate range calculation in `RtfConverter.cpp` with signed 16-bit short casting, and removed redundant ternary expressions in `LuaExtension.cpp`.
  - `missingOverride`: Added explicit `override` specifier across 16 virtual methods in `IFaceTable.h` and `IFaceTableMixer.h`.
  - `noExplicitConstructor`: Added `explicit` keyword to single-argument constructors in `ApplicationSettings.h`, `MacroRecorder.h`, `Finder.h`, `SmartHighlighter.h`, `SurroundSelection.h`, and `URLFinder.h`.
  - `shadowFunction` & `shadowMember`: Fixed setter macro `CREATE_SETTING`/`DEFINE_SETTING` parameter shadowing in `ApplicationSettings`, and member shadowing in `FindReplaceDialog`, `MainWindow`, `MacroRecorder`, and `Finder`.
  - `cstyleCast`: Replaced C-style pointer casts with `reinterpret_cast<const char *>` and `const_cast` in `EncodingSelectionDialog.cpp` and `LuaExtension.cpp`.
  - `constVariablePointer`: Declared read-only pointers and iterators as `const` in `IFaceTableMixer.cpp`, `ClipboardHistoryDialog.cpp`, and `LuaExtension.cpp`.
  - `ignoredReturnErrorCode`: Verified and handled return status of `d.mkpath()` in `ScintillaNext.cpp`.
  - `passedByValue`: Passed heavy objects (`MacroStep`, `QString` names) by `const &` to eliminate temporary heap allocations.
- **SonarQube & Compilation Database Integration**: Configured `sonar-project.properties` and `.vscode/settings.json` pointing to `build/compile_commands.json` for first-class SonarLint CFamily and clangd static analysis.

---

### ✨ Added

#### Official SparkNotePad Brand Identity & Vector Iconography

- **New Visual Identity**: Replaced legacy iconography with high-precision artwork derived from master assets, featuring vibrant typography and contrast.
- **Apple HIG Compliant `SparkNotePad.icns`**: Generated 10 distinct standard macOS icon resolutions (`16x16`, `16x16@2x`, `32x32`, `32x32@2x`, `128x128`, `128x128@2x`, `256x256`, `256x256@2x`, `512x512`, `512x512@2x`) packaged via native `iconutil`.
- **Cross-Platform Icons**: Generated multi-resolution Windows `SparkNotePad.ico` (16, 24, 32, 48, 64, 128, 256 px), high-DPI 512x512 Linux desktop icon (`SparkNotePad.png`), and clean vector SVG (`SparkNotePad.svg`).
- **In-App Resource Bundling**: Updated `src/resources.qrc` and window application headers to load `:/icons/SparkNotePad.png`.

#### Toolbar Icon Clarity & High-Precision Redesign

- **Pixel-Perfect 16x16 Toolbar Grid**: Restored native 16x16 base icons to eliminate bilinear interpolation blur and invisibility on dark themes (`#181a1f`, `#1e1e1e`, `#25282c`) caused by downscaled 32x32 faint outlines.
- **Complete Toolbar Redesigns**:
  - **Find (`find.png`)**: Designed a high-precision azure/cyan magnifying glass with 3D specular white gleam and polished gold metallic handle.
  - **Find & Replace (`findReplace.png`)**: Designed a compact search lens paired with reciprocal exchange swap arrows in neon emerald (`#10b981`) and electric amber/gold (`#f59e0b`) with sharp contour borders.
  - **Zoom In (`zoomIn.png`)**: Designed an ocean azure magnifying glass enclosing a bold, high-contrast white plus sign (`+`).
  - **Zoom Out (`zoomOut.png`)**: Designed a matching ocean azure magnifying glass enclosing a bold, high-contrast white minus sign (`−`).
  - **Show Indent (`indentGuide.png`)**: Designed a code block hierarchy with glowing dual amber/gold vertical alignment rails (`#f59e0b`) guiding indented emerald and cyan code bars.
- **Dark Mode & High Contrast Invariants**: Verified that every toolbar icon maintains strong contrast (average luminance delta > 75 on dark toolbars, > 102 on light toolbars, peak delta 225.0) ensuring sharp readability across all themes.

#### Dual-Format Cryptographic Backward Compatibility

- **Primary `SPKENC01` Magic Header**: New documents encrypted with AES-256-CBC and HMAC-SHA256 authenticated containers use the `SPKENC01` format header.
- **Transparent Legacy Decryption**: Added seamless fallback for legacy `NSPENC01` encrypted containers, ensuring users can decrypt existing confidential documents without migration friction.

#### Comprehensive 13-Pillar Code Quality Audit

- **Const Reference Return**: Updated `MarkOccurrences::lastQuery()` to return `const QString &` instead of value copy, eliminating allocation overhead on hot search paths.
- **Single-Argument Constructor Safety**: Declared `TabsQuickActionsBar(MainWindow *mainWindow, QWidget *parent = nullptr)` as `explicit` to prevent unintended implicit conversions.
- **Dead Code Cleanup**: Purged unused `caret` and `anchor` struct members in `CaseConverter::SelectionRange`.
- **Const Pointer Enforcement**: Made `QTextCodec *` pointer `const` in `EncodingDetector::detectEncoding`.
- **Shell Script Return Value Hardening**: Resolved all ShellCheck SC2312 warnings across utility and default editor shell scripts by assigning subshell commands to isolated local variables.

#### Indonesian Localization & Documentation Refinement

- **Standard Technical Phrasing**: Polished `i18n/SparkNotePad_id.ts` and documentation for natural, idiomatic Indonesian developer terminology.
- **README Standardization**: Integrated official standardized tagline ("SparkNotePad — editor teks dan kode sumber ringan berbasis Scintilla & Qt untuk Linux dan macOS") and architectural overview.

#### Multi-Instance Window Support (`File -> New Window`)

- **CLI Flag Recognition**: Added `--multi-instance`, `--new-window`, and `-m` argument detection in `main.cpp` and `SparkNotePadApplication.cpp`.
- **Unique Process Scoping**: Dynamically overrides `QApplication::applicationName` for spawned child instances, bypassing `SingleApplication` interception and allowing multiple concurrent primary windows.
- **Native macOS Detachment**: Launches isolated application bundle processes using `/usr/bin/open -n <Bundle.app> --args --multi-instance`.

#### Theme Submenu Hierarchy & Preferences Dialog Harmonization

- **Organized Theme Menu Structure**: Grouped all 75 editor color themes across 25 families under a unified parent submenu (`📁 Themes by Family`) in `MainWindow.cpp`, eliminating menu overflow.
- **Card-Styled Preferences GUI**: Redesigned `PreferencesDialog` to match the modern card aesthetic, typography, and palette of `AboutDialog`.
- **Integrated Theme & Window Controls**: Added live 75-theme selection dropdown, instant Dark/Light mode toggle, window transparency slider (20%-100%), debounced tail monitoring interval, and multi-monitor safety guards.

#### Accessibility & Typography Overhaul

- **WCAG 2.1 AAA Contrast Compliance**: Upgraded `AboutDialog` default light mode palette to Radix/Tailwind Slate (`#0f172a` primary text, `#ffffff` card, `#f8fafc` background) achieving >19:1 contrast ratio.
- **Sharp Native Font Rendering**: Enforced system font stacks (`-apple-system, BlinkMacSystemFont, 'SF Pro Text', 'Segoe UI', Roboto, sans-serif`) with explicit font weights and antialiasing, eliminating blurry text rendering.

#### Modern Ribbon Vector Toolbar Icon Pack

- **Modern Ribbon Vector Iconography**: Replaced all legacy 16x16 Silk toolbar icons with a completely new, crisp 32x32 High-DPI ribbon vector icon set across all 35 editor actions (`newfile`, `openFile`, `saved`, `unsaved`, `saveAll`, `closeFile`, `closeAll`, `cut`, `copy`, `paste`, `undo`, `redo`, `find`, `findReplace`, `zoomIn`, `zoomOut`, `wrap`, `invisibleChar`, `indentGuide`, `startRecord`, `stopRecord`, `playRecord`, `printer`, `readonly`, etc.), refined specifically for modern text editor workflows and distinct from legacy branch icons.

### 🛠️ Fixed

- **Toolbar Dividing Line Restoration**: Added `border-bottom: 1px solid %3;` and refined padding to `QToolBar` in `src/features/ThemeManager.cpp`, restoring the classic horizontal separator line between the toolbar and document tabs.
- **Active Tab Top Border Color Restoration**: Removed unrequested blue top border (`%6` / blue accent) from `ads--CDockWidgetTab[activeTab="true"]`, `ads--CDockWidgetTab[focused="true"]`, and `QTabBar::tab:selected`, restoring the classic soft peach (`rgb(255, 202, 176)`) active tab border and orange focus top border matching the original NoteSciPad/NotepadNext standard in `npp.css`.
- **Linux GCC Incomplete Type Resolution**: Added `#include <QAbstractItemView>` in `src/dialogs/PreferencesDialog.cpp`, resolving compiler failure on Linux (`ubuntu-24.04`) where `comboBoxTheme->view()->setVerticalScrollBarPolicy(...)` required the complete definition of `QAbstractItemView`.
- **Dark/Light Mode Toggle Functionality**: Resolved issue where toggling between Dark and Light mode did not switch active palette. `ThemeManager::setThemeMode` and `toggleTheme` now dynamically swap between default light (`defaultLight`) and dark (`catppuccinMocha`) palettes, persist settings, and emit `paletteChanged` to synchronize all GUI controls.
- **Emoji Purge in Theme Manager**: Removed all emojis from Theme Manager actions, `Themes` menu hierarchy, `PreferencesDialog`, `ThemeSwitcherDialog`, and `AboutDialog` badges, providing clean, professional desktop typography.
- **Native Flat Toolbar Button Styling**: Removed accidental global `QToolButton` card styling in `src/features/ThemeManager.cpp` and explicitly established flat, borderless, transparent styling for `QToolBar QToolButton`. Restores original clean editor iconography without button outline boxes.
- **Strict Markdownlint Compliance**: Remediated all markdown formatting issues across repository documentation, including adding explicit language tags (`text`) on ASCII architecture and layout diagrams (`MD040`), eliminating hard tabs (`MD010`), and normalizing code fence blank line spacing (`MD031`).
- **Universal Dialog Dark and Light Mode Color Refinement**: Refined status notification styling in `FindReplaceDialog::showMessage` to dynamically evaluate active theme mode (dark vs light) and apply high-contrast palette tokens (`#3fb950` / `#f85149` / `#58a6ff` on dark; `#1a7f37` / `#cf222e` / `#0969da` on light) with medium font-weight, ensuring crisp readability and eliminating contrast degradation. Refined `ThemeSwitcherDialog` subtitle and shortcut tip typography to use dynamic opacity (`opacity: 0.8`) instead of washed-out hardcoded gray, achieving uniform contrast across all 75 visual themes.
- **Dialog Checklist & Option Column Layout Optimization**: Resolved checklist row crowding and element overlaps across dialogs by configuring explicit layout spacing:
  - `FindReplaceDialog.ui`: Increased `verticalLayout_6` checkbox column spacing from `0` to `6px`, preventing checklist item squishing.
  - `PreferencesDialog.ui`: Added spacing (`8px` to `verticalLayout_4`, `6px` to `verticalLayout_2`, `verticalLayout_3`, and `verticalLayout_5`).
  - `TailOptionsDialog.ui`: Added `8px` spacing to `verticalLayout_2` for behavior and protection checkboxes.
- **Linux GCC Scope and Member Function Resolution in FindReplaceDialog**: Fixed compilation failure under GCC on Linux (`error: invalid use of non-static member function 'void FindReplaceDialog::count()'`) where `showMessage(tr("Mark: %Ln match in entire file", "", count), ...)` referenced `count` resolving to the class member function pointer instead of the local match tally. Replaced with `matchCount` and eliminated variable shadowing (`count` -> `totalReplaced`, `editor` -> `targetEd`) in `replaceAll`.
  - `ClipboardHistoryDialog.ui`: Added `14px` spacing to `layoutOptions` horizontal checkbox row.
  - `RegexHelperDialog.ui`: Added `12px` spacing to `horizontalLayoutFlags` regex options checklist.
  - `RunDialog.ui`: Added `14px` spacing to `horizontalLayoutOptions` execution flags row.
- **13-Pillar C++ & Qt Hardening**:
  - `MainWindow.h` & `MainWindow.cpp`: Passed `actionNames` by `const QStringList &` in `buildMenu(const QStringList &actionNames)` rather than by-value copy, eliminating temporary heap allocations on popup menu construction; declared `checkForUpdatesFinished` as `static`.
  - `PreferencesDialog.cpp`: Enforced `const` correctness on `SparkNotePadApplication *app` in `populateTranslationComboBox`.
  - `ThemeSwitcherDialog.cpp`: Initialized `m_initialPaletteId` in the constructor member initializer list, eliminating redundant default construction and assignment.
  - `PreferencesDialog.h`: Marked constructor `explicit` to prevent implicit conversions.
  - `FileBrowserDock.h` & `FileBrowserDock.cpp`: Returned `const QString &` in `currentDirectory()` to eliminate heap string allocations on directory lookups.
  - `ISearchResultsHandler.h`, `SearchResultsCollector.h`, `SearchResultsCollector.cpp`, `SearchResultsDock.h`, `SearchResultsDock.cpp`: Passed `searchTerm` and `line` parameters by `const QString &` instead of by-value copies; eliminated shadowed variable declaration in `SearchResultsDock::newSearch`.
  - `LuaConsoleDock.h` & `LuaConsoleDock.cpp`: Passed `line` by `const QString &` in `historyAdd`.
  - `AutoClosePairs.h` & `AutoClosePairs.cpp`: Marked `isWordChar` as `static`.
  - `DocumentationManager.h`: Marked `openKeyboardShortcutsGuide` and `openOnlineRepository` as `static`.
  - `FocusedView.h`: Marked `ensureHiddenLineStyle` as `static`.
- **Universal Dialog Checkbox & Radio Button Layout & Spacing Overhaul**: Standardized layout spacing, padding, margins, and vertical breathing room across all dialog windows to eliminate squishing and overlap:
  - `ThemeManager.cpp`: Implemented universal stylesheet rules for `QCheckBox` and `QRadioButton` with `spacing: 8px;`, `padding: 3px 4px;`, `min-height: 20px;`, and explicit 16x16 px indicator dimensions (4px border-radius for checkboxes, 9px for radio buttons).
  - High-precision vector checkmark: Created and bundled `src/icons/checkmark.svg` via `src/resources.qrc` and `image: url(:/icons/checkmark.svg);`, restoring crisp, high-DPI vector checkmarks on checked checkboxes across all desktop platforms without reliance on platform-specific native fallbacks.
  - Radio button indicator rendering: Enforced sharp circular indicator dot via `border: 3px solid %5; background-color: %6;` on checked state.
  - Dialog-specific layout and margin calibration:
    - `FindReplaceDialog.ui`: Enhanced Search Mode and Transparency group box layouts with explicit 8px spacing and 8/10px margins; increased vertical checkbox list spacing to 8px.
    - `PreferencesDialog.ui`: Enforced 8px vertical and horizontal spacing across all general settings checkbox and radio button rows (`verticalLayout_2`, `verticalLayout_3`, `verticalLayout_5`, `horizontalLayout_2`).
    - `TransparencyDialog.ui`: Added 10px spacing to main layout and 8px spacing with 8/10px margins to `verticalLayoutMode` radio button group.
    - `EncodingSelectionDialog.ui`: Configured 8px spacing and 8/10px margins for character set conversion action radio buttons (`layoutAction`).
    - `MacroRunDialog.ui`: Configured 8px vertical spacing and 8px horizontal button layout spacing.
    - `PerformanceDiagnosticsDialog.ui`: Added 8px spacing and 8/10px margins to diagnostic toggle layout (`verticalLayout_2`).
    - `TailOptionsDialog.ui`: Added 8/10px margins to `verticalLayout_2` for clean visual alignment.
    - `ThemeSwitcherDialog.cpp`: Added 12px spacing and 0/2px margins to `filterLayout`, dynamically calculating theme category radio counts using `kTotalThemePaletteCount`.
    - `ManageToolsDialog.cpp`: Configured 10px vertical spacing and 16px margins for dialog form layout.
    - `StatusBarCustomizerDialog.cpp`: Configured 8px vertical spacing and 14/16/14/14px margins for status bar element checklist.
    - `FocusedViewDialog.cpp`: Configured 16px horizontal spacing, 8px vertical spacing, and 14/16/14/14px margins for options grid.
- **NotepadNext Workspace Default Light Palette & Dark Mode Contrast Calibration**:
  - `ThemePaletteData.h`: Introduced dedicated `notepadNext` palette as the default light workspace palette (`#f0f2f5` window, `#fafbfc` canvas/card, `#e1e4e8` border, `#24292f` primary text, `#57606a` secondary text), matching the original NotepadNext comfortable workspace aesthetic and preventing harsh, eye-straining pure white glare.
  - Default light mode mapping: Configured `defaultLight` to map directly to `notepadNext` palette in `findThemePaletteById`, and updated light fallback color tokens in `ThemeManager::applyTheme` and `getThemeStyleSheet`.
  - Sharp dark mode contrast calibration: Calibrated secondary text colors across dark themes (`materialDeepOcean`, `oneDarkPro`, `dracula`, `solarizedDark`, `ayuDark`, `kanagawaDragon`) to guarantee crisp, sharp text rendering exceeding WCAG AAA standards (never blurry or excessively dark).
  - Dynamic opacity status styling: Updated status and informative labels in `FocusedViewDialog` and `ThemeSwitcherDialog` to use `opacity: 0.8; font-style: italic;` for seamless readability across dark and light palettes.
- **Release & Build Runner Branch Dispatch**: Updated `.github/workflows/build.yml` and `.github/workflows/release.yml` with empty `workflow_dispatch` triggers and branch support across `1.*`, `develop`, and `main`, adhering to Checkov `CKV_GHA_7` security standards while permitting manual branch selection.

---

### 🔄 Changed

- **Target & Binary Renaming**: Renamed CMake executable target to `SparkNotePad`, unit tests to `SparkNotePadTests` / `SparkNotePadUnitTests`.
- **Application Class Structure**: Introduced `SparkNotePadApplication` with forward-compatibility type aliases (`using NoteSciPadApplication = SparkNotePadApplication;` and `using NotepadNextApplication = SparkNotePadApplication;`).
- **Complete Purge of Residual `NotepadNext` Artifacts**: Purged legacy action identifiers (`actionAboutNotepadNext` -> `actionAboutSparkNotePad`), modernized NSIS Windows installer scripts (`installer.nsi`, `utils.nsh`), updated icon batch scripts (`icon/svg_to_ico.bat`), environment templates (`.env.example`), and localization automation (`.github/workflows/lupdate.yml`).
- **Resilient Release CI/CD Pipeline**: Upgraded `.github/workflows/release.yml` with resilient execution condition (`always() && !cancelled()`), ensuring release assets (DMGs, DEBs, RPMs) publish reliably even if macOS runners experience queue delays.
- **Packaging & Desktop Integration**: Updated Flatpak manifest (`io.github.alsyundawy.SparkNotePad.yml`), AppStream metainfo, desktop entry, Homebrew Cask and Formula (`sparknotepad.rb`), and macOS Info.plist bundle identifier (`io.github.alsyundawy.SparkNotePad`).
- **CI/CD Automation**: Updated GitHub Actions build matrices, release workflows, and lupdate routines to reference `SparkNotePad`.

---

## [1.2.0] - 2026-10-20

### 💎 Apple HIG Icons, Modern Themed Dialogs, Scintilla 5.6.7/Lexilla 5.5.4/Lua 5.5.1, WCAG AAA Contrast & Multi-Qt CI

NoteSciPad v1.2.0 delivers comprehensive visual, architectural, and engine upgrades: full compliance with Apple Human Interface Guidelines for application icons (eliminating oversized macOS Dock rendering), an elegant vector-badged `ModernMessageBox` replacing dated popups, official source upgrades to **Scintilla 5.6.7**, **Lexilla 5.5.4**, and **Lua 5.5.1**, a native **Python 3.13+** scripting bridge, local SSL certificate generation via `MkcertDialog`, File menu expansions (`New Window` and `Export to PDF...`), strict **WCAG AAA** color contrast compliance across `AboutDialog` and global labels, custom **Trunk C++ & Qt** static analysis, and extended CI/CD build matrix coverage across Qt 6.5, Qt 6.8 LTS, Qt 6.10, and **Qt 6.11**.

---

### ✨ Added

#### Apple HIG Compliant Multi-Resolution Icons

- **82% Squircle Canvas Grid**: Re-engineered application icon with official Apple HIG optical padding (~100px border margins on 1024x1024 canvas), resolving oversized Dock rendering on macOS Sequoia and Sonoma.
- **Full Resolution Iconset**: Generated 10 distinct standard resolutions (`16x16`, `16x16@2x`, `32x32`, `32x32@2x`, `128x128`, `128x128@2x`, `256x256`, `256x256@2x`, `512x512`, `512x512@2x`) packaged into native `NoteSciPad.icns`.
- **Multi-Resolution Windows & Linux Icons**: Multi-layered `NoteSciPad.ico` (16, 24, 32, 48, 64, 128, 256 px) and high-DPI 512x512 Linux desktop icon.

#### Modern Vector-Badged Message Box (`ModernMessageBox`)

- **Custom Native Qt Sheet Dialog**: Replaced dated, plain `QMessageBox` popups (such as "Save changes to New 1?") with a sleek, rounded dialog adhering to active theme colors.
- **Custom Vector SVG Badges**: High-contrast, beautifully tinted circular badges for Save/Question, Warning, Critical, and Information states.
- **Dynamic Theme Palette Binding**: Dialog surfaces, borders, button hover states, and typography dynamically adhere to active dark and light themes.

#### Universal Cross-Platform Typography

- **Operating-System Adaptive Font Stacks**:
  - _macOS_: `-apple-system`, `SF Pro Text`, `Helvetica Neue`, `Arial`.
  - _Linux_: `Inter`, `Ubuntu`, `Roboto`, `DejaVu Sans`, `sans-serif`.
  - _Monospace Editor Stack_: `JetBrains Mono`, `SF Mono`, `Menlo`, `DejaVu Sans Mono`, `Liberation Mono`.

#### File Menu Expansions

- **New Window (`Ctrl+Shift+N` / `Cmd+Shift+N`)**: Instantly spawns a detached, independent NoteSciPad window process.
- **Export to PDF...**: Multi-page high-resolution vector PDF export powered by `QPdfWriter` and `QPainter`, including document headers, line numbering, and page numbering.

#### Official Third-Party Engine Upgrades

- **Scintilla 5.6.7**: Integrated official source code directly from upstream `scintilla.org` archives into `thirdparty/scintilla/`, unlocking latest multi-caret and fold rendering enhancements.
- **Lexilla 5.5.4**: Integrated official source code directly from upstream archives into `thirdparty/lexilla/` for robust multi-language lexing.
- **Embedded Lua 5.5.1**: Upgraded embedded Lua core in `thirdparty/lua/` directly from `lua.org` official source archives (`LUA_VERSION_NUM 505`).
- **Python 3.13+ Scripting Bridge (`PythonScriptEngine`)**: Integrated execution bridge prioritizing Python 3.13 and 3.14 runtimes with safety timeouts (10s for snippets, 15s for files), standard I/O capture, and direct Scintilla selection manipulation (`Ctrl+Shift+P` / `Cmd+Shift+P`).

#### Local Development SSL Certificate Generator (`MkcertDialog`)

- **Interactive Certificate Generator**: Added `Run → Generate Development SSL Certificate (mkcert/OpenSSL)...` (`Ctrl+Alt+C`) with automatic environment detection.
- **mkcert + OpenSSL Dual Engine**: Automatically uses `mkcert` for locally trusted certificates with CA root installation, and seamlessly falls back to OpenSSL self-signed generation if mkcert is not present.
- **Theme-Integrated Dialog (`MkcertDialog`)**: Styled with `ThemePalette` tokens, fixed-width command logging view, and instant system notifications via `ModernMessageBox`.

#### Trending Language Lexer Expansion

- **Kotlin 2.x (`kotlin.lua`)**: Syntax highlighting definitions for Kotlin keywords, coroutines (`suspend`, `flow`, `channel`), annotations, standard types, and DSL builders.
- **GraphQL (`graphql.lua`)**: Definitions for queries, mutations, subscriptions, schemas, types, directives, and scalar primitives.
- **WebAssembly Text (`wat.lua`)**: Definitions for WebAssembly Text format (`module`, `func`, `param`, `result`, `i32`, `i64`, `f32`, `f64`, instructions).
- **Azure Bicep (`bicep.lua`)**: Definitions for infrastructure-as-code resources, modules, parameters, variables, outputs, and decorators.
- **Resource Registration**: Registered all new lexers in `src/scripts.qrc` with verified XML and Lua syntax.

#### Strict WCAG AAA Contrast & Dynamic Theme Synchronization

- **WCAG 2.1 AAA Compliant Colors**: Resolved text-contrast issues where light-mode labels inherited system white text on light backgrounds. Enforced explicit `txtPri` (high contrast `#1f2328` on light, `#e0e0e0` on dark) and `txtSec` (`#656d76` / `#9aa0a6`) across `AboutDialog`, `ModernMessageBox`, and all modal cards.
- **Global `QLabel` Theme Rule in `ThemeManager.cpp`**: Added universal `QLabel { color: %2; }` rule ensuring all labels across the application adhere to active palette contrast.
- **Live Theme Synchronization**: Bound `AboutDialog` directly to `ThemeManager::themeChanged` signal for real-time live repainting without dialog re-instantiation.
- **Shortcuts & Documentation Tab**: Added dedicated keyboard shortcuts reference tab alongside About, Maintainer, Credits, Diagnostics, and License tabs.

---

### 🔄 Changed & Refactored

- **Core Application Renaming**: Migrated core application classes to `NoteSciPadApplication.h` and `NoteSciPadApplication.cpp` with seamless alias and include-forwarding compatibility.
- **Brand Identity Cleanup**: Completely eradicated all legacy `NotepadNext` leftover files (`NotepadNext-Default-Editor.sh`, `deploy/linux/NotepadNext.desktop`, `icon/NotepadNext.{icns,ico,svg}`, `src/icons/NotepadNext.png`).
- **Translation File Harmonization**: Renamed translation files from `NotepadNext_*.ts` to `NoteSciPad_en.ts` and `NoteSciPad_id.ts`, resolving `TranslationManager` runtime locale discovery.

---

### 🗑️ Removed & Cleaned

- **Donation Options**: Completely removed all references to "Buy Me A Coffee" across the entire codebase and documentation (maintaining only PayPal and QRIS).
- **Localization Streamlining**: Pruned 21 incomplete translation files (`.ts`), preserving 100% verified English (`en`) and Indonesian (`id`) translations.
- **Privacy & Safety Invariants**: Strictly omitted personal phone and WhatsApp contact numbers from all maintainer documentation.
- **Temporary Artifacts Purged**: Cleanly removed obsolete planning and checklist documents (`IMPLEMENTATION_PLAN.md`, `TASK_LIST.md`, `WORKGROUND.md`, `readme-task.md`).

---

### 🛠️ Infrastructure & CI/CD

- **Multi-Qt Build & Release Matrix (Qt 6.5, 6.8 LTS, 6.10, and Qt 6.11)**:
  - Extended GitHub Actions matrices in `build.yml` and `release.yml` across 12 CI matrix jobs (3 platform architectures: macOS Intel `macos-15-intel`, macOS Apple Silicon `macos-15`, and Linux Ubuntu `ubuntu-24.04` × 4 Qt 6 versions: Qt 6.5, 6.8 LTS, 6.10, and **Qt 6.11**).
- **Trunk Native C++ & Qt Static Analysis Integration**:
  - Configured `.trunk/trunk.yaml` with dedicated `cppcheck-qt` linter definition running `--library=qt --language=c++ --enable=warning,style,performance,portability`, providing first-class Qt analysis across all 277 files in `src/`.
  - Enabled `clang-format@20.1.0` and `pragma-once` header guard verification in Trunk Check.
  - Sub-second execution (<1s) locally with zero CPU saturation and zero background memory pegging.
- **Official Qt Action Upstream Migration**: Switched to official `jurplel/install-qt-action@v4.4.1`, eliminating runner template syntax errors across Ubuntu Linux matrices.
- **MegaLinter Pipeline Hardening**:
  - Disabled plain `C` descriptor in favor of `CPP` with Qt library support, tuned YAML/ShellCheck/Markdown rules, achieving 100% green pass (`✓`).
  - Added `workflow_dispatch` trigger for manual on-demand execution.
- **macOS DMG Packaging Fix (`cmake/PackagingMac.cmake`)**:
  - Added pre-cleanup (`rm -f`) and forced detach (`hdiutil detach /Volumes/NoteSciPad -force`) prior to `macdeployqt -dmg`, resolving intermittent `hdiutil: resource busy` race conditions on GitHub Actions macOS runners.
- **C++/Qt Codebase Hardening & Null Safety**:
  - `MainWindow`: Added null-pointer safeguards in `updateGui`, `updateSaveStatusBasedUi`, and `checkFileForStateChange`.
  - `NoteSciPadApplication`: Default-initialized all manager pointers (`settings`, `editorManager`, `sessionManager`, `recentFilesListManager`, `translationManager`) to `nullptr`.
  - `CryptoManager`: Initialized `StrengthResult` struct members and eliminated dead pointer increment.
  - `LuaConsoleDock`: Upgraded legacy C cast to type-safe `reinterpret_cast<const char *>`.
  - Cleaned up unused variables in `MkcertDialog`, `ModernMessageBox`, and scoped `status` in `LuaExtension`.

---

## [1.1.0] - 2026-10-19

### 🎨 Native Light/Dark UI Streamlining, Math Evaluation, Trending Lexers & High-Precision Toolbar Iconography

NoteSciPad v1.1.0 delivers streamlined native Light and Dark modes without external palette overhead, restored toolbar dividing line and classic peach tab styling, Scintilla 5.6.7/Lexilla 5.5.4/Lua 5.5.1 engine upgrades, inline mathematical expression evaluation, 7 trending language lexers, redesigned 5-tab modern About dialog, universal dialog checkbox/radio layout overhaul, and pixel-perfect 16x16 toolbar iconography.

---

### ✨ Added

#### Native Dark & Light Mode Streamlining

- **Simplified Native Dark and Light Modes**: Streamlined ThemeManager to exclusively support dedicated Dark and Light modes (`kLightPalette` and `kDarkPalette`) without external palette catalogs or ThemeSwitcherDialog.
- **Emoji-Free GUI**: Removed all emoji icons from theme menu actions ("Light Mode", "Dark Mode", "Toggle Dark / Light Mode") ensuring a clean, distraction-free native user interface.
- **Dynamic Mode Synchronization**: Bound action check states directly to active theme mode with real-time status bar feedback.

#### Toolbar Icon Clarity & High-Precision Redesign

- **Pixel-Perfect 16x16 Integer Grid**: Restored native 16x16 pixel-grid base icons to eliminate bilinear interpolation blur and invisibility on dark themes (`#181a1f`, `#1e1e1e`, `#25282c`) caused by downscaled 32x32 faint outlines.
- **Completely Redesigned Toolbar Icons**:
  - **Find (`find.png`)**: High-precision azure/cyan magnifying glass with 3D specular white gleam and polished gold metallic handle.
  - **Find & Replace (`findReplace.png`)**: Compact search lens paired with reciprocal exchange swap arrows in neon emerald (`#10b981`) and electric amber/gold (`#f59e0b`) with sharp contour borders.
  - **Zoom In (`zoomIn.png`)**: Ocean azure magnifying glass enclosing a bold, high-contrast white plus sign (`+`).
  - **Zoom Out (`zoomOut.png`)**: Matching ocean azure magnifying glass enclosing a bold, high-contrast white minus sign (`−`).
  - **Show Indent (`indentGuide.png`)**: Code block hierarchy with glowing dual amber/gold vertical alignment rails (`#f59e0b`) guiding indented emerald and cyan code bars.
- **Contrast Invariants**: Verified across both Dark Mode (average luminance delta > 75 on dark toolbars, peak 225.0) and Light Mode (average luminance delta > 102).

#### Universal Checkbox & Radio Button Layout & Spacing Overhaul

- **Standardized Spacing & Padding**: Configured explicit `spacing: 8px;`, `padding: 3px 4px;`, `min-height: 20px;`, and 16x16 indicator dimensions (4px border-radius for checkboxes, 9px for radio buttons).
- **Crisp Vector Checkmark**: Bundled `src/icons/checkmark.svg` via `src/resources.qrc` and `image: url(:/icons/checkmark.svg);`, restoring crisp vector checkmarks without platform rendering anomalies.
- **Radio Button Indicator Rendering**: Enforced sharp circular indicator dot via `border: 3px solid %5; background-color: %6;` on checked state.
- **Dialog Layout Calibration**: Calibrated dialog layouts across Find & Replace, Preferences, Transparency, EncodingSelection, MacroRun, PerformanceDiagnostics, TailOptions, ManageToolsDialog, StatusBarCustomizerDialog, and FocusedViewDialog.

#### Official Thirdparty Engine Modernization (Scintilla 5.6.7, Lexilla 5.5.4, Lua 5.5.1)

- **Scintilla 5.6.7**: Integrated upstream Scintilla release from the main branch into `thirdparty/scintilla/`, providing enhanced multi-caret editing, scroll optimization, and sub-millisecond line navigation.
- **Lexilla 5.5.4**: Integrated upstream Lexilla release into `thirdparty/lexilla/` for robust multi-language lexing.
- **Lua 5.5.1 / 5.4.7**: Upgraded embedded Lua core in `thirdparty/lua/` directly from upstream source archives.

#### Native UI Divider & Tab Border Restoration

- **Toolbar Dividing Line Restoration**: Added `border-bottom: 1px solid %3;` and refined padding to `QToolBar` in `src/features/ThemeManager.cpp`, restoring the clean horizontal separation line between toolbar and editor tabs.
- **Classic Tab Top Border Color Restoration**: Restored classic soft peach (`rgb(255, 202, 176)`) active tab top border and orange focus top border matching `npp.css`, stripping out unwanted blue accent line from `ads--CDockWidgetTab`.

#### Redesigned 5-Tab About Dialog

- **Modern 5-Tab Interface (`AboutDialog`)**:
  - _About NoteSciPad_: High-resolution application icon, architecture overview, and legal non-affiliation statement.
  - _Maintainer Information_: Complete contact information for Harry DS Alsyundawy (ALSYUNDAWY IT SOLUTION) including Email, Website, GitHub, Telegram, PayPal, and QRIS barcode link (_strictly omitting phone number and WhatsApp_).
  - _Credits & Attribution_: Formal upstream attribution to Scintilla, Lexilla, NotepadNext, Notepad4, Notepad3, and open-source contributors.
  - _System & Diagnostics_: Real-time operating system, kernel version, CPU build architecture, Qt build/runtime version, display scale ratio, and one-click "Copy Diagnostics to Clipboard".
  - _License_: Complete GNU General Public License v3.0 text and FSF links.

#### EditorBase Feature Synthesis & Math Evaluation

- **Inline Mathematical Expression Evaluation (`Ctrl+Shift+E` / `Cmd+Shift+E`)**: Powered by `MathEvaluator` and `InlineMathEvaluator`, allowing instant calculation of selected expressions or current line (arithmetic, trigonometry, logarithms, powers, roots, constants pi, e, tau, phi).
- **Replace or Append Results**: Support appending result (`2 * pi * 5 = 31.4159265`) or replacing expression directly with formatted numerical result.

#### Trending Language Lexers

- **Mojo (`mojo.lua`)**: Modular Mojo systems programming language syntax (`.mojo`, `.🔥`).
- **Solidity (`solidity.lua`)**: Ethereum smart contract language syntax (`.sol`).
- **Julia (`julia.lua`)**: High-performance scientific computing language syntax (`.jl`).
- **Dockerfile (`docker.lua`)**: Multi-stage container definitions (`Dockerfile`, `Containerfile`).
- **Terraform (`terraform.lua`)**: HashiCorp HCL & OpenTofu infrastructure as code (`.tf`, `.tfvars`, `.tofu`).
- **Protobuf (`protobuf.lua`)**: Google Protocol Buffers 3 & gRPC definitions (`.proto`).
- **Mermaid (`mermaid.lua`)**: Flowcharts, sequence diagrams, and architecture diagrams (`.mermaid`, `.mmd`).

---

## [1.0.0] - 2026-10-19

### 🚀 Initial Production Release — "Dawn of NoteSciPad"

NoteSciPad v1.0.0 marks the premier official release of an independent, ultra-lightweight, and high-performance text and source code editor engineered natively for **macOS** (Apple Silicon ARM64 & Intel x86_64) and **Linux** (Ubuntu, Debian, Fedora, Flatpak, and AppImage).

---

### ✨ Added

#### Core Engine & Editor Invariants

- **Vendored Scintilla & Lexilla Architecture**: Direct compilation against vendored Scintilla 5.5.4 and Lexilla 5.4.3 (`src/ScintillaNext.h` / `src/ScintillaNext.cpp`), providing rock-solid editing stability, multi-caret editing, sub-millisecond line navigation, and zero external runtime library dependencies.
- **Strict Engine Invariant Enforcement**: Automated CI script (`scripts/verify-engine-invariants.sh`) ensuring NoteSciPad never substitutes, swaps, or abstracts away its native Scintilla and Lexilla engines.

#### Security & Cryptography

- **AES-256-CBC Document Encryption**: Native document encryption with PKCS#7 padding, PBKDF2 key derivation (100,000 iterations), 16-byte cryptographically secure random salt (`arc4random_buf` on macOS, OpenSSL / BCrypt on Linux), and HMAC-SHA256 authentication tag integrity verification.
- **Portable Secure Memory Sanitization**: Sensitive AES/HMAC key bytes and PBKDF2-derived key material sanitized immediately after use via `secureZeroMemory()` — a portable volatile-pointer-indirection zeroing helper (semantically equivalent to `explicit_bzero` on Linux / `SecureZeroMemory` on Windows) applied to all `aesKey[32]`, `hmacKey[32]`, and `derived[64]` stack buffers in `CryptoManager.cpp`.
- **Decryption & Encryption UI (`CryptoManager`, `DecryptDialog`)**: Interactive modal workflows with keyboard shortcuts (`Ctrl+Alt+E` to encrypt, `Ctrl+Alt+D` to decrypt) and lock status indicators.

#### File Monitoring & Streaming

- **Live Disk Tail Monitoring (`tail -f`)**: Background filesystem watching (`QFileSystemWatcher`) with debounced auto-reloading (500ms), auto-scrolling to EOF, and non-modal log updates (`Ctrl+Alt+Y`).
- **Log Auto-Timestamp (.LOG Header)**: Notepad-compatible `.LOG` header detection and automatic timestamp appending upon opening and saving.

#### 25 Developer Theme Families & World Color Standards

- **Premier 25 Theme Engine (`ThemeManager`)**: Complete collection of 25 curated developer theme families (Catppuccin, Dracula, Tokyo Night, Nord, One Dark, Gruvbox, Solarized, GitHub, Monokai, Rosé Pine, Ayu, Kanagawa, Everforest, Night Owl, Material, SynthWave '84, Cyberpunk, Shades of Purple, Poimandres, Horizon, Andromeda, Nightfox, Cobalt2, Alabaster, and Tomorrow).
- **WCAG 2.1 AA/AAA Compliance**: Canvas contrast ratio of 12.6:1 (surpassing 7.0:1 AAA standard) and UI contrast ratio of 7.8:1, fully documented in `doc/COLOR_STANDARDS_AND_ACCESSIBILITY.md` (ADR-024).
- **Endianness-Safe Scintilla Colors**: Dedicated `scColor(r, g, b)` and `scFromRgb(QRgb)` helpers eliminating BGR inversion across macOS and Linux.

#### macOS Deep System Integration

- **macOS System Services (`NSServicesHandler`)**: Native AppKit service bindings (`Open Selection in NoteSciPad`, `Open File Path in NoteSciPad`) registered in `Info.plist`.
- **Multi-Monitor & Retina Management (`ScreenDisplayManager`)**: Multi-display geometry safety, off-screen restoration prevention, and fractional DPI scaling.
- **Window Transparency Controller (`TransparentWindowManager`)**: Dynamic opacity control (20%–100%) with alpha-channel compositing and global shortcut (`Ctrl+Alt+T`).
- **Default Editor Configuration Script**: `NotepadNext-Default-Editor.sh` for one-click file association across common development extensions.

#### Language Lexers & Syntax Highlighting

- **Extended Modern Language Lexers**: High-precision syntax highlighting for modern languages including WGSL, Typst, Mojo, Zig, Solidity, Vyper, and BaanC.
- **Universal Character Encoding Support**: Real-time universal encoding detection via `uchardet` with one-click conversion across UTF-8, UTF-8 BOM, ANSI, UTF-16LE, UTF-16BE, Shift-JIS, GB18030, and Big5.

#### Developer Tooling & Productive Utilities

- **Sandboxed JavaScript Evaluator (`JsEvaluator`, `JsEvaluationDialog`)**: Evaluate math, regex, JSON, and text transforms. On macOS, uses the native `JavaScriptCore` framework via Objective-C++ bridge (sandboxed). On Linux, spawns an external `node`, `bun`, `deno`, or `quickjs` runtime process with strict 3-second CPU execution timeout (`Ctrl+Shift+J`).
- **Regular Expression Tester (`RegexHelperDialog`)**: Live interactive regular expression matcher with multiline, dot-all, and case-sensitivity toggles (`Ctrl+Alt+Shift+R`).
- **Color Call-Tip Previewer (`ColorPreviewCallTip`)**: Real-time color swatches and tooltips displayed directly above hexadecimal (`#RRGGBB`), RGB, RGBA, and HSL color codes under cursor.
- **Base64 Converter (`Base64Utils`)**: Instant document or selection encoding and decoding.
- **Unicode Character Inspector (`CharacterInfo`)**: Deep Unicode character breakdown including code point (`U+XXXX`), decimal, and category.
- **Customizable Status Bar (`EditorInfoStatusBar`)**: Modular field customizer with persistent visibility settings, clickable encoding picker, and right-click EOL conversion.

#### Linux Desktop & Cross-Platform Packaging

- **AppStream Metainfo**: `io.github.alsyundawy.NoteSciPad.metainfo.xml` adhering to FreeDesktop specifications.
- **Desktop Specification**: `io.github.alsyundawy.NoteSciPad.desktop` with categories, mime-types, and vector icons.
- **Flatpak & AppImage Manifests**: `io.github.alsyundawy.NoteSciPad.yml` recipe supporting sandboxed Linux deployment.

#### Automated Release & Update Architecture

- **Automatic Update Engine (`ReleaseManager`)**: Semver release comparison against GitHub Releases API with notification dialogs and direct package downloads.

---

### 🛡️ Quality Gates & CI/CD Verification

- **Automated Matrix CI Runner (`build.yml`)**: Continuous multi-platform builds testing 8 platform targets (Ubuntu 24.04 with GCC 6.5 & 6.8; macOS 15 Apple Silicon with Qt 6.5, 6.8, 6.10; macOS 15 Intel with Qt 6.5, 6.8, 6.10) with 100% green exit status.
- **MegaLinter Quality Suite (`mega-linter.yml`)**: Static code and configuration verification across 35+ linters with 0 errors.
- **GitHub CodeQL Advanced (`codeql.yml`)**: Deep semantic security analysis with 0 vulnerabilities detected.
- **Codespell Spelling Audit (`codespell.yml`)**: Lexicon and spelling validation across 100% of repository files.
- **Trunk Linter Integration (`.trunk/trunk.yaml`)**: Fast, lightweight native static check (`trunk check -n -j 2`) executing in 0.3s without CPU/RAM spikes.
- **13-Pillar Production Code Review**: Systematic audit covering Bug, Syntax, Runtime, Logic, Memory, Dead Code, Duplicate Code, Circular Dependency, Performance, Security, Maintainability, Scalability, and Readability documented in `doc/13_PILLARS_CODE_REVIEW_REPORT.md` (ADR-025).

---

### 📦 GitHub Actions Release Matrix & Build Artifacts (v1.0.0 – v1.3.7)

All release packages and binaries are automatically compiled, tested, and packaged natively on GitHub Actions cloud runners across macOS Apple Silicon (arm64), macOS Intel (x86_64), and Linux Ubuntu/Debian/Fedora across Qt 6.5 through Qt 6.12.

| Release Version | Branch              | Tag      | Platform / Architecture          | Package File Name                                                                                                                                      | Size     | Toolchain & Qt           |
| --------------- | ------------------- | -------- | -------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------ | -------- | ------------------------ |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | macOS Apple Silicon (arm64)      | [`SparkNotePad-v1.3.7-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/SparkNotePad-v1.3.7-arm64.dmg)                   | 28.51 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | macOS Intel (x86_64)             | [`SparkNotePad-v1.3.7-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/SparkNotePad-v1.3.7-x64.dmg)                       | 28.73 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | Linux Debian / Ubuntu (x86_64)   | [`sparknotepad_1.3.7_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/sparknotepad_1.3.7_amd64.deb)                     | 4.75 MB  | GCC 12 / Qt 6.8 LTS      |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | Linux Fedora / RHEL (x86_64)     | [`sparknotepad-1.3.7-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/sparknotepad-1.3.7-1.x86_64.rpm)               | 4.74 MB  | GCC 12 / Qt 6.8 LTS      |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | macOS / Linux Association Script | [`SparkNotePad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/SparkNotePad-Default-Editor.sh)                 | 19.66 KB | POSIX Shell              |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | Linux System Default Editor      | [`SparkNotePad-Default-Editor-Linux.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/SparkNotePad-Default-Editor-Linux.sh)     | 31.06 KB | POSIX Shell              |
| **v1.3.7**      | `main` / `1.3.7`    | `v1.3.7` | Checksum Manifest                | [`SHA256SUMS.txt`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.7/SHA256SUMS.txt)                                                 | 2.63 KB  | SHA-256                  |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | macOS Apple Silicon (arm64)      | [`SparkNotePad-v1.3.6-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/SparkNotePad-v1.3.6-arm64.dmg)                   | 27.11 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | macOS Intel (x86_64)             | [`SparkNotePad-v1.3.6-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/SparkNotePad-v1.3.6-x64.dmg)                       | 27.33 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | Linux Debian / Ubuntu (x86_64)   | [`sparknotepad_1.3.6_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/sparknotepad_1.3.6_amd64.deb)                     | 4.45 MB  | GCC 12 / Qt 6.8 LTS      |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | Linux Fedora / RHEL (x86_64)     | [`sparknotepad-1.3.6-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/sparknotepad-1.3.6-1.x86_64.rpm)               | 4.44 MB  | GCC 12 / Qt 6.8 LTS      |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | macOS / Linux Association Script | [`SparkNotePad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/SparkNotePad-Default-Editor.sh)                 | 19.19 KB | POSIX Shell              |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | Linux System Default Editor      | [`SparkNotePad-Default-Editor-Linux.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/SparkNotePad-Default-Editor-Linux.sh)     | 30.32 KB | POSIX Shell              |
| **v1.3.6**      | `1.3.6`             | `v1.3.6` | Checksum Manifest                | [`SHA256SUMS.txt`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.6/SHA256SUMS.txt)                                                 | 2.14 KB  | SHA-256                  |
| **v1.3.5**      | `main` / `1.3.5`    | `v1.3.5` | macOS Apple Silicon (arm64)      | [`SparkNotePad-v1.3.5-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.5/SparkNotePad-v1.3.5-arm64.dmg)                   | 27.08 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.5**      | `main` / `1.3.5`    | `v1.3.5` | macOS Intel (x86_64)             | [`SparkNotePad-v1.3.5-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.5/SparkNotePad-v1.3.5-x64.dmg)                       | 27.28 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.5**      | `main` / `1.3.5`    | `v1.3.5` | Linux Debian / Ubuntu (x86_64)   | [`sparknotepad_1.3.5_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.5/sparknotepad_1.3.5_amd64.deb)                     | 4.83 MB  | GCC 12 / Qt 6.8          |
| **v1.3.5**      | `main` / `1.3.5`    | `v1.3.5` | Linux Fedora / RHEL (x86_64)     | [`sparknotepad-1.3.5-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.5/sparknotepad-1.3.5-1.x86_64.rpm)               | 4.82 MB  | GCC 12 / Qt 6.8          |
| **v1.3.5**      | `main` / `1.3.5`    | `v1.3.5` | macOS / Linux Association Script | [`SparkNotePad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.5/SparkNotePad-Default-Editor.sh)                 | 18.66 KB | POSIX Shell              |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | macOS Apple Silicon (arm64)      | [`SparkNotePad-v1.3.0-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/SparkNotePad-v1.3.0-arm64.dmg)                   | 28.88 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | macOS Intel (x86_64)             | [`SparkNotePad-v1.3.0-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/SparkNotePad-v1.3.0-x64.dmg)                       | 29.10 MB | Apple Clang / Qt 6.8 LTS |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | Linux Debian / Ubuntu (x86_64)   | [`sparknotepad_1.3.0_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/sparknotepad_1.3.0_amd64.deb)                     | 3.99 MB  | GCC 13 / Qt 6.8          |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | Linux Debian / Ubuntu Qt 6.5     | [`sparknotepad_1.3.0-qt6.5_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/sparknotepad_1.3.0-qt6.5_amd64.deb)         | 3.96 MB  | GCC 13 / Qt 6.5          |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | Linux Debian / Ubuntu Qt 6.11    | [`sparknotepad_1.3.0-qt6.11_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/sparknotepad_1.3.0-qt6.11_amd64.deb)       | 3.99 MB  | GCC 13 / Qt 6.11         |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | Linux Fedora / RHEL (x86_64)     | [`sparknotepad-1.3.0-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/sparknotepad-1.3.0-1.x86_64.rpm)               | 3.97 MB  | GCC 13 / Qt 6.8          |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | Linux Fedora / RHEL Qt 6.5       | [`sparknotepad-1.3.0-qt6.5-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/sparknotepad-1.3.0-qt6.5-1.x86_64.rpm)   | 3.94 MB  | GCC 13 / Qt 6.5          |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | Linux Fedora / RHEL Qt 6.11      | [`sparknotepad-1.3.0-qt6.11-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/sparknotepad-1.3.0-qt6.11-1.x86_64.rpm) | 3.97 MB  | GCC 13 / Qt 6.11         |
| **v1.3.0**      | `1.3.0`             | `v1.3.0` | macOS / Linux Association Script | [`SparkNotePad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.3.0/SparkNotePad-Default-Editor.sh)                 | 18.66 KB | POSIX Shell              |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | macOS Apple Silicon (arm64)      | [`NoteSciPad-v1.2.0-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/NoteSciPad-v1.2.0-arm64.dmg)                       | 27.98 MB | Apple Clang / Qt 6.8 LTS |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | macOS Intel (x86_64)             | [`NoteSciPad-v1.2.0-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/NoteSciPad-v1.2.0-x64.dmg)                           | 28.22 MB | Apple Clang / Qt 6.8 LTS |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Linux Debian / Ubuntu (x86_64)   | [`notesci-pad_1.2.0_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/notesci-pad_1.2.0_amd64.deb)                       | 3.94 MB  | GCC 12 / Qt 6.8          |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Linux Debian / Ubuntu Qt 6.5     | [`notesci-pad_1.2.0-qt6.5_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/notesci-pad_1.2.0-qt6.5_amd64.deb)           | 3.94 MB  | GCC 12 / Qt 6.5          |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Linux Debian / Ubuntu Qt 6.11    | [`notesci-pad_1.2.0-qt6.11_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/notesci-pad_1.2.0-qt6.11_amd64.deb)         | 3.97 MB  | GCC 12 / Qt 6.11         |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Linux Fedora / RHEL (x86_64)     | [`notesci-pad-1.2.0-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/notesci-pad-1.2.0-1.x86_64.rpm)                 | 3.93 MB  | GCC 12 / Qt 6.8          |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Linux Fedora / RHEL Qt 6.5       | [`notesci-pad-1.2.0-qt6.5-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/notesci-pad-1.2.0-qt6.5-1.x86_64.rpm)     | 3.93 MB  | GCC 12 / Qt 6.5          |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Linux Fedora / RHEL Qt 6.11      | [`notesci-pad-1.2.0-qt6.11-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/notesci-pad-1.2.0-qt6.11-1.x86_64.rpm)   | 3.96 MB  | GCC 12 / Qt 6.11         |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | Checksum Verification            | [`SHA256SUMS.txt`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/SHA256SUMS.txt)                                                 | 472 B    | SHA-256                  |
| **v1.2.0**      | `1.2.0`             | `v1.2.0` | macOS / Linux Association Script | [`NoteSciPad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.2.0/NoteSciPad-Default-Editor.sh)                     | 18.93 KB | POSIX Shell              |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | macOS Apple Silicon (arm64)      | [`NoteSciPad-v1.1.0-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/NoteSciPad-v1.1.0-arm64.dmg)                       | 28.18 MB | Apple Clang / Qt 6.8 LTS |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | macOS Intel (x86_64)             | [`NoteSciPad-v1.1.0-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/NoteSciPad-v1.1.0-x64.dmg)                           | 28.64 MB | Apple Clang / Qt 6.8 LTS |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | Linux Debian / Ubuntu (x86_64)   | [`notesci-pad_1.1.0_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/notesci-pad_1.1.0_amd64.deb)                       | 4.08 MB  | GCC 12 / Qt 6.8          |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | Linux Debian / Ubuntu Qt 6.5     | [`notesci-pad_1.1.0-qt6.5_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/notesci-pad_1.1.0-qt6.5_amd64.deb)           | 4.06 MB  | GCC 12 / Qt 6.5          |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | Linux Fedora / RHEL (x86_64)     | [`notesci-pad-1.1.0-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/notesci-pad-1.1.0-1.x86_64.rpm)                 | 4.07 MB  | GCC 12 / Qt 6.8          |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | Linux Fedora / RHEL Qt 6.5       | [`notesci-pad-1.1.0-qt6.5-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/notesci-pad-1.1.0-qt6.5-1.x86_64.rpm)     | 4.05 MB  | GCC 12 / Qt 6.5          |
| **v1.1.0**      | `1.1.0` / `develop` | `v1.1.0` | macOS / Linux Association Script | [`NoteSciPad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.1.0/NoteSciPad-Default-Editor.sh)                     | 18.94 KB | POSIX Shell              |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | macOS Apple Silicon (arm64)      | [`NoteSciPad-v1.0.0-arm64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/NoteSciPad-v1.0.0-arm64.dmg)                       | 26.52 MB | Apple Clang / Qt 6.8 LTS |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | macOS Intel (x86_64)             | [`NoteSciPad-v1.0.0-x64.dmg`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/NoteSciPad-v1.0.0-x64.dmg)                           | 28.29 MB | Apple Clang / Qt 6.8 LTS |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | Linux Debian / Ubuntu (x86_64)   | [`notesci-pad_1.0.0_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/notesci-pad_1.0.0_amd64.deb)                       | 4.08 MB  | GCC 12 / Qt 6.8          |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | Linux Debian / Ubuntu Qt 6.5     | [`notesci-pad_1.0.0-qt6.5_amd64.deb`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/notesci-pad_1.0.0-qt6.5_amd64.deb)           | 4.06 MB  | GCC 12 / Qt 6.5          |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | Linux Fedora / RHEL (x86_64)     | [`notesci-pad-1.0.0-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/notesci-pad-1.0.0-1.x86_64.rpm)                 | 4.07 MB  | GCC 12 / Qt 6.8          |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | Linux Fedora / RHEL Qt 6.5       | [`notesci-pad-1.0.0-qt6.5-1.x86_64.rpm`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/notesci-pad-1.0.0-qt6.5-1.x86_64.rpm)     | 4.05 MB  | GCC 12 / Qt 6.5          |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | Checksum Verification            | [`SHA256SUMS.txt`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/SHA256SUMS.txt)                                                 | 472 B    | SHA-256                  |
| **v1.0.0**      | `1.0.0`             | `v1.0.0` | macOS / Linux Association Script | [`NoteSciPad-Default-Editor.sh`](https://github.com/alsyundawy/SparkNotePad/releases/download/v1.0.0/NoteSciPad-Default-Editor.sh)                     | 18.94 KB | POSIX Shell              |

---

### 👤 Maintainer & Multi-Version Attribution (v1.0.0 – v1.3.7)

- **Lead Maintainer & Modernization Architect**:
  - **Harry Dertin Sutisna Alsyundawy** ([`@alsyundawy`](https://github.com/alsyundawy)) — [`ALSYUNDAWY IT SOLUTION`](https://alsyundawy.com)
- **AI Engineering, Code Review & Auditing Engines**:
  - **Google DeepMind Antigravity IDE**: Primary AI Code Editor, multi-file code refactoring engine, and unified development environment powering SparkNotePad's codebase modernization and build verification across all releases.
  - **Gemini 3.8 Flash (Google DeepMind)**: Advanced AI Code Review, 13-Pillar Security Auditing, Linter Compliance, and static analysis verification engine.
- **Upstream & Ancestral Acknowledgments**:
  - **Justin Dailey (`@dail8859`) / NotepadNext**: Foundational cross-platform Qt scaffolding and architectural heritage.
  - **Neil Hodgson & Scintilla/Lexilla Contributors**: Foundational editing engine (`Scintilla 5.6.7`) and lexers (`Lexilla 5.5.4`).
  - **Zufu Liu (`@zufuliu`) / Notepad4**: Text transformation ergonomics, Scintilla integration patterns, and utility algorithms.
  - **Rizonesoft / Florian Balmer / Notepad3**: Text manipulation ergonomics and encoding management concepts.
  - **cxasm (`@cxasm`) / Notepad--**: Cross-platform multi-tab design paradigms and text editing methodologies.
  - **Don Ho (`@donho`) / Notepad++**: The pioneering Windows open-source text editor that inspired the modern notepad lineage.
  - **Lua.org**: Embedded Lua 5.5.1 / 5.4.x scripting runtime.
  - **Lon McGregor (`NotepadPlusPlusIcons`)**: Classic toolbar and tool iconography.
