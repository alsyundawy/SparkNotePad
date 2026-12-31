# SparkNotePad Release DocNote — v1.6.5

```text
================================================================================
Release Version     : 1.6.5 (Security Hardening, Handler Completeness,
                      OpenSSL EVP AES-256-CBC, MCP HTTP/202/405,
                      SVG/Raster/SSRF Guards, Persistent Macro Shortcuts & Dead-Code Cleanup)
Release Date        : 2027-01-01
Lead Maintainer     : Harry Dertin Sutisna Alsyundawy (@alsyundawy)
Organization        : ALSYUNDAWY IT SOLUTION (https://alsyundawy.com)
Repository          : https://github.com/alsyundawy/SparkNotePad
Core Editing Engine : Scintilla 5.7.0 (Vendored) & Lexilla 5.6.0 (Vendored)
Embedded Lua Core   : Sandboxed Lua 5.5.1 (Official Patched Source #1–#4)
Scripting Runtime   : Python 3.13+ Engine Bridge
GUI Framework       : Qt 6.2 LTS / 6.5 / 6.8 LTS / 6.10 / 6.11 / 6.12 (C++20 ISO Standard)
Target Platforms    : macOS, Linux, FreeBSD
License             : GNU General Public License v3.0 (GPL-3.0-or-later)
================================================================================
```

---

## 0. Executive Summary: Changes from v1.6.0 to v1.6.5

SparkNotePad **v1.6.5** completes a repository-wide Qt handler, security, performance, and dead-code audit across all source modules, tests, scripts, deployment manifests, and documentation:

- **OpenSSL EVP AES-256-CBC (`CryptoManager`)**: Replaced non-macOS lookup-table `PortableAes` with OpenSSL `EVP_aes_256_cbc()` and cleansed `passBytes` / `padded` buffers on every return path including `deriveKeys()` failure (`CWE-327`, `CWE-316`).
- **Loopback MCP, Markdown Preview, JS Sandbox & Update Hardening**: Fixed `LocalMcpServer` hardcoded `"1.6.0"` (`APP_VERSION`), `bodyOffset + parsed` overflow (`CWE-190`), `kMaxConcurrentClients = 16` (`CWE-400`), HTTP `405`/`501`, and MCP `202 Accepted` notifications; hardened `MarkdownBrowser` against SVG `<!ENTITY`/depth bombs (`CVE-2026-6210`/`CVE-2026-105925`), raster pixel bombs (`<= 8192px`, `CWE-409`), and link-local SSRF; sandboxed Linux/FreeBSD `JsEvaluator` via `node:vm`; blocked `.app` bundles and symlink executables in `NetworkSecurityPolicy`; stripped AppleScript control characters in `ExternalToolManager`; enforced `https://` URI validation and RichText escaping in `UpdateDialog` / `ReleaseManager`; and guarded `MacServicesHandler.mm` GCD blocks (`QPointer`) and `nil` `NSString`.
- **Completed Handlers, Performance & Dead-Code Removal**: Added persistent recorded-macro shortcuts (`QSettings` `"MacroShortcuts"` with `QUrl::toPercentEncoding` INI-safe keys), duplicate macro name guards, `MacroManager` destructor leak fix, HTML escaping in `MacroEditorDialog`, `QPointer<MainWindow>` + non-stacking copy notice in `PreferencesDialog`, `O(N)` incremental multiline indexing in `FindInFilesEngine`, reverse-order multi-caret edits in `ColumnEditorDialog`, byte-verified cache refresh in `DocumentationManager`, query-aware Rust/Python searches in `ExternalToolManager::webSearch`, segment-level `..` + symlink skip in `SparkTransferManager`, `HtmlConverter.cpp` title update, removed unreferenced modules (`InlineMathEvaluator.{h,cpp}`, `ScrollbarNavigationMarkers.{h,cpp}`, `EditorSelectionIterator.h`), deduplicated CMake sources and `#include`s, added regression unit tests, fixed 4 broken links in `wiki/_Sidebar.md`, and synchronized `1.6.5` + `artifacts/sbom-1.6.5.cdx.json`.
- **Second-Pass Audit Hardening**: Fixed `LexErlang.cxx` `NUMERAL_START` `radix_digits` UBSan signed integer overflow (`CWE-190`, `thirdparty/PATCHES.md`), upgraded `MarkdownBrowser` to case-insensitive `<!entity` checks, IPv4-mapped IPv6 link-local blocking, and `QNetworkReply::redirected` SSRF validation, added `CryptoManager` `plaintext.size()` overflow guards and `decrypted` buffer cleansing on error/padding failures (`CWE-316`), and added a 10-second idle disconnect timer per `LocalMcpServer` client socket.

### Historical Baseline: Changes from v1.5.5 to v1.6.0

SparkNotePad **v1.6.0** builds cleanly on the verified `v1.5.5` (`Scintilla 5.7.0` / `Lexilla 5.6.0` / `139` lexers / `181` profiles) foundation across macOS, Linux, and FreeBSD with **7 feature, security, and verification milestones (`SNP-160-01`..`SNP-160-07`)**:

- **Multi-Threaded `Find in Files` + Optional Runtime `rg` (`SNP-160-01`)**: Implemented the 4th **Find in Files** tab inside `FindReplaceDialog`, wired `actionFindInFiles` (`Cmd+Shift+F` / `Ctrl+Shift+F`), built `FindInFilesEngine` with glob filters, follow-symlinks toggle, canonical directory cycle prevention, binary skip, `1 MiB` oversized-line skipping, `< 100 ms` cancel, optional `$PATH` `rg` acceleration (`--json` + `--`), and `SearchResultsDock` disk jump-to-location entries (with mid-search `deleteAll()` safety).
- **Hybrid Zero-Bloat Native Spell Checking (`SNP-160-02`)**: Viewport-bounded (`±150` visible lines, `180 ms` debounce, `2048`-byte line cap) inline squiggle decorator (`"spell_checker"` indicator) powered by AppKit `NSSpellChecker` (`@autoreleasepool`, main-thread guard) on macOS and runtime `QLibrary` probing (`hunspell-1.7` / `1.6` / `hunspell`) against OS Hunspell directories on Linux & FreeBSD with silent `NullSpellChecker` fallback, personal dictionary (`spell_personal.dic`), context-menu suggestions, and Preferences toggle.
- **Bloat Pruning & Opt-In Minimal `simdutf` (`SNP-160-03`)**: Removed unused `QSimpleUpdater` CPM dependency (reclaiming bundle size headroom under the strict macOS `30–40 MB` DMG cap; `ReleaseManager` owns 3-tier updates) and added opt-in minimal singleheader `simdutf` `v8.2.0` (`thirdparty/simdutf/`, SHA-256 pinned, `-DSNP_USE_SIMDUTF=ON`, default `OFF`, no `-march=native`).
- **Crypto, HTML CSP, Async Python & Bounded Macros (`SNP-160-04`)**: Upgraded Linux/FreeBSD `CryptoManager` KDF to OpenSSL `PKCS5_PBKDF2_HMAC` + `OPENSSL_cleanse`, streaming `QMessageAuthenticationCode`, and `std::memcpy` alignment safety; hardened `SparkTransferManager::isPathContained()` with existing-ancestor canonicalization; added restrictive CSP `<meta>` + `addEventListener` in `DeveloperToolsEngine` HTML viewer; moved `PythonScriptEngine` off the UI thread (`PythonScriptTask` + `QPointer<ScintillaNext>` + cancel/timeout); and bounded `Macro::replayTillEndOfFile()` (`100,000` iterations max).
- **Opt-In `LocalMcpServer` & Preferences `&Integrations` (`SNP-160-05`)**: Decoupled `LocalMcpServer` from `EditorManager` RTTI via signals/slots and exposed OFF-by-default loopback (`127.0.0.1` / `::1`) toggle and Bearer token copy/rotate controls in `PreferencesDialog`.
- **Visibility Hygiene, FreeBSD 14.4 CI, Sanitizer Fixes & Test Coverage (`SNP-160-06`, `SNP-160-07`)**: Scoped `-fvisibility=hidden` onto `lua`/`uchardet`, added automated `freebsd-ci` (`vmactions/freebsd-vm` 14.4) in `.github/workflows/build.yml`, eliminated `CWE-415` double-free in `EncodingDetector::detectUchardet()`, `UBSan` `-fsanitize=vptr` downcast in `TailMonitoringManager`, `CWE-835` hang in `LexModula.cxx`, HTTP `401` `-32001` content false positives in `LocalMcpServer`, key-cleanse early-return leaks in `DeveloperToolsEngine`, malformed UTF-8 offset drift in `SpellCheckDecorator`, and async Python failure masking; expanded `SparkNotePadTests` to `36` suites (`257` tests passing under Release & `ASan+UBSan`), and synchronized `2,589`-entry `0`-unfinished `en`/`id` i18n catalogs + CycloneDX `sbom-1.6.0.cdx.json`.

### Historical Baseline: Summary from v1.5.0 to v1.5.5

SparkNotePad **v1.5.5** delivers core engine upgrades (`Scintilla 5.7.0` / `Lexilla 5.6.0`), `139` verified Lexilla lexers (`181` Lua profiles), symbolic `SCE_*` style stability (`src/StyleNames.h`, `2,211` constants, `0` ID regressions vs `v1.5.0`), bounded multi-set keyword hardening (`0..8`), opt-in substyles, single-source `VERSION` (`1.5.5`) propagation, upstream `LexDMIS.cxx` ASan UB remediation, CWE-674 recursion bounds and CWE-362 descriptor-based `fchmod` hardening, shared `ThemeManager::resolveColor`, uniform `16x16` (`@1x`/`@2x`) menu icon normalization and vertical text column alignment across all menubar dropdowns and context menus (replacing legacy `SparkNotePad.svg` on `File -> New Window` and fixing missing menu resource icon paths), hiding inert `actionFindInFiles` in `1.5.5`, full `clang-tidy`/`cppcheck`/`flawfinder`/`yamllint`/`actionlint`/`ruff`/`trunk` zero-warning compliance, `.vscode/settings.json` + `compile_commands.json` IDE cleanliness, `2,536`-entry `en`/`id` i18n parity, CycloneDX SBOM generation, synchronized `README*.md`/guides/`wiki/` documentation, and strict 30–40 MB macOS DMG validation.

- **Security, Data-Safety & 3-OS Parity Addendum (`v1.5.5`)**:
  - **Lua `5.5.1` Sandbox Closure**: Blocked `require("debug")`, `require("os")`, and `require("io")` cache/preload bypasses (`package.searchers` restricted strictly to `:/languages/*.lua`), eliminated double `luaL_openlibs()` resets inside `LuaExtension::InitGlobalScope()`, enforced 3-argument `lua_newstate` with `32 MiB` memory quota and `lua_sethook` instruction cap, removed `qFatal` aborts, cleaned `LuaConsoleDock` (`QByteArray`/`toUtf8`), and upgraded `TestLuaSecurity`/`TestLuaSandbox` to live VM verification.
  - **Network, External Tools & MCP Hardening**: Enforced `NetworkSecurityPolicy` strict-offline gate, TLS 1.2+, and `10 MiB` cap in `MarkdownBrowser`; replaced hardcoded `/bin/bash` in `ExternalToolManager` with `bash -> /bin/sh` resolution for FreeBSD alongside contextual POSIX quoting (`CWE-78`) and strengthened `ConfigIntegrityGuard`; and enforced constant-time Bearer token authentication, `1 MiB` frame limits, and `1..262144` `max_bytes` clamping on `LocalMcpServer` (kept inactive by default until `v1.6.0` Preferences UI).
  - **Zero Data Loss, `4 MiB` Seam, `O(ND)` Diff & ReDoS**: Added UTF-8/UTF-16 surrogate/UTF-32 tail carry-over across `4 MiB` chunks in `EncodingDetector` & `ScintillaNext::readFromDisk()`, hardened `writeToDisk()` short-write & safe rename target preservation, migrated `AutosaveRecoveryManager` to atomic `QSaveFile` (`0700`/`0600`) with UUID untitled draft isolation, replaced `O(N*M)` diff matrix with bounded linear-space iterative Hirschberg (`MyersDiffEngine`) + truncation banner (`FileDiffDialog`), and wired boolean `FindReplaceDialog` ReDoS abort with overlapping alternation detection `(a|a)+` in `RegexSafetyEngine`.
  - **FreeBSD 3-OS Parity, Watchers & Dark Mode**: Completed `Q_OS_FREEBSD` / `__FreeBSD__` support across 6 files (`main.cpp`, `MainWindow.cpp`, `ReleaseManager.cpp` + `QPointer` + `10 MiB` JSON limit, `UpdateDialog.cpp`, `PerformanceProfiler.cpp` via `sysctlbyname("hw.model")` / `getrusage`), implemented refcounted parent-directory watcher with atomic-save debounced re-arming in `TailMonitoringManager`, and added `qApp` null safety + dark-palette row contrast in `SearchResultsDock`.
  - **Addendum Gate Verification & IDE Cleanliness**: Passed `-DSNP_WERROR=ON`, LLVM Clang 23 `ASan+UBSan`, full `182`-TU `clang-tidy` (`0` issues), strict `cppcheck` (`0` issues), `flawfinder --minlevel=4` (`0` hits), `trunk check --all --no-fix` (`0` issues across 664 files), deduplicated `.vscode/settings.json` exclusions + `764`-entry enriched `compile_commands.json`, added `freebsd*` keys in `updates.json`, passed all `32` `SparkNotePadTests` suites (`224` test cases), and validated the macOS `30–40 MB` DMG bundle.

---

## 1. Previous Release Summary: v1.5.0

SparkNotePad **v1.5.0** delivers major enhancements across developer tooling, Markdown preview fidelity, context menu ergonomics, translations, and macOS packaging:

- **Comprehensive Developer Tools Suite (`DeveloperToolsEngine` & `DeveloperToolsDialog`)**:
  - Full port and modernization of NotepadMac developer utilities into a unified, lightweight, modal dialog accessible via `Ctrl+Alt+T` / `Ctrl+Cmd+T` or `Tools -> Developer Tools -> Developer Tools Hub`.
  - 5 functional tabs: Hash Tools (11 cryptographic hashes & HMAC), MIME Tools (Base64, Quoted-Printable, URL, HTML entities), Converter Tools (Radix 2–16, Hex <-> ASCII, Title/Invert/Sentence Case), Encryption Tools (HTML Protection via JS unescape, Base64, or AES-256-GCM with zxcvbn password evaluation), and Developer Tools (Format/Minify JSON, XML, HTML, CSS, JS; JWT Decoder; UUIDv4; Epoch).
  - Compact typography, zero clipped buttons across all display scales, 100% empty initial input, and 100% localized tooltips.
- **Theme-Aware Seamless Markdown Code Blocks & Mermaid Containers**:
  - Re-engineered fenced code blocks and Mermaid diagram containers as contiguous HTML tables with theme-aware background colors (`#f6f8fa` light mode / `#161b22` dark mode), eliminating Qt rich-text block background horizontal striping / black bars completely.
  - One-click copy buttons copy clean, sanitized terminal commands with pure Unix LF, no smart quotes, no NBSP, and no broken IFS.
- **Zero-Lag Proportional Lockstep Scroll Synchronization**:
  - Replaced timer-based throttling with synchronous recursion guards and proportional ratio tracking, guaranteeing 60fps real-time scroll alignment across hundreds of thousands of lines without lag or desync.
- **Editor Context Menu Ergonomics**:
  - Inserted mandatory visual separator line between `Select All` and `UPPER CASE` / `lowercase` across all menu configurations and dynamic settings.
- **Complete i18n Localization Parity**:
  - Synchronized 2,376 UI strings with 100% completion (0 unfinished) across `i18n/SparkNotePad_id.ts` and `i18n/SparkNotePad_en.ts`, compiled to binary `.qm` packages.
- **macOS Release Packaging Standard (30MB–40MB Standard)**:
  - Pruned unneeded Qt plugins and stripped local symbols (`strip -x`), producing a verified 39MB release DMG via native `hdiutil` with custom background presentation preserved.

---

## SparkNotePad Release DocNote — v1.4.7

```text
================================================================================
Release Version     : 1.4.7 (Core Engine Upgrade [Scintilla 5.6.9, Lexilla 5.5.5, Patched Lua 5.5.1],
                      System Transfer [.sparkbundle], POSIX File Inspector, 3-Point Encoding Detection,
                      Multi-Mode Goto Dialog & 2025–2026 CVE Security Hardening)
Release Date        : 2026-11-14
Lead Maintainer     : Harry Dertin Sutisna Alsyundawy (@alsyundawy)
Organization        : ALSYUNDAWY IT SOLUTION (https://alsyundawy.com)
Repository          : https://github.com/alsyundawy/SparkNotePad
Core Editing Engine : Scintilla 5.6.9 (Vendored) & Lexilla 5.5.5 (Vendored)
Embedded Lua Core   : Sandboxed Lua 5.5.1 (Official Patched Source 1-4)
Scripting Runtime   : Python 3.13+ Engine Bridge
GUI Framework       : Qt 6.5 / 6.8 LTS / 6.10 / 6.11 / 6.12 (C++20 ISO Standard)
Target Platforms    : macOS 11.0–26.0 (Apple Silicon & Intel), Linux (Ubuntu, Debian, Fedora, RHEL, openSUSE), FreeBSD 13–15
License             : GNU General Public License v3.0 (GPL-3.0-or-later)
Architecture        : 100% Additive Safe Enhancements Inspired by Nextpad++, Notepad--, Notepad3 & Notepad++
CI/CD Status        : 100% Passing across all release matrices, MegaLinter & CodeQL
================================================================================
```

---

## 1. Executive Summary: Changes from v1.4.6 to v1.4.7

SparkNotePad **v1.4.7** delivers major enhancements across core text editing engines, cross-platform configuration mobility, system-level file permissions and scripting ergonomics, robust multi-point character encoding detection, and comprehensive security hardening against 2025–2026 CVE vulnerabilities:

- **Core Engine Upgrade to Scintilla 5.6.9, Lexilla 5.5.5 & Patched Lua 5.5.1**:
  - Upgraded Scintilla to **v5.6.9**: Incorporates Unicode 17 character categories and case conversion tables, expands maximum cached lexeme size to 40 bytes, bypasses redundant line layout calculations at line starts for major rendering speedups, fixes a critical change history undo crash, and restores XPM marker/autocompletion colors.
  - Upgraded Lexilla to **v5.5.5**: Adds YAML/TOML/JSON front-matter styling in Markdown (#59), supports HTML/JS nested template literals (#290), regex slash within character classes (#377), JavaScript identifier expansions (#371), PHP `$$variable` styling (#2208), SQL `q-string` performance improvements (#378), and resolves 12 upstream memory safety and OOB issues (#388).
  - Applied official Lua 5.5.1 bug-fix patches: Patches 1 through 4 guarding against negative parameter left-shift, NaN `for` loop limits, negative zero constant folding, and error unwinding preservation during `coroutine.close`.
- **System Transfer & Portable Workspace Bundle (`SparkTransferManager`)**:
  - Cross-platform configuration backup and migration system allowing users to export and import preferences, themes, macros, sessions, and user scripts as `.sparkbundle` packages.
  - Built-in Zip-Slip defense (`CVE-2026-57233`), path traversal rejection (`CVE-2026-52886`), in-memory SHA-256 HMAC integrity verification (`CVE-2026-52885`), and optional AES-256-CBC encryption.
- **POSIX Shell Inspector & Touch Utility (`PosixFileInspector`)**:
  - Real-time shebang dialect detection for Bash, Zsh, Dash, Ksh, POSIX sh, Python, Lua, and FreeBSD `rc.d` scripts.
  - Interactive status bar permission badge (`FieldPosixPerms`) with one-click executable bit toggling (`chmod +x`).
  - Menu actions for toggling executable permissions and enforcing owner-only private mode (`chmod 0600`).
  - Precision file touch utility leveraging POSIX `utimes`.
- **Stateless 3-Point `EncodingDetector` & Atomic Large-File Save Guard**:
  - Tri-point sampling across header (16KB), midpoint (16KB), and tail (16KB) for accurate character set detection in large files.
  - Explicit BOM detection for UTF-32 LE and BE.
  - Atomic saving in `ScintillaNext::writeToDisk` using private sibling temporary files (`.filename.sparktmp`), `0600` permissions, `fsync()`, original permission preservation, and atomic POSIX `rename()`.
- **Multi-Mode `GotoDialog` & Project Tree Safe Rename Preview**:
  - Multi-mode navigation dialog supporting Visual Line:Col, Character Offset (`Line:-Col`), and Document Byte Offset with live target calculation.
  - Interactive folder and file safe rename in `FolderAsWorkspaceDock` with path traversal validation, name collision checks, and dry-run preview.
- **Comprehensive 2025–2026 CVE Security Hardening**:
  - Full immunity and automated regression test coverage against `CVE-2026-42214`, `CVE-2026-48778`, `CVE-2026-52885`, `CVE-2026-52886`, `CVE-2026-57233`, `CVE-2026-54758`, `CVE-2026-77605`, `CVE-2025-14575`, and `CVE-2026-20841`.
  - Added `tests/test_v147_features.h` with 9 automated unit tests verifying all new security and architectural invariants.
- **Localization Synchronization**:
  - 100% translation coverage across English (`SparkNotePad_en.ts`) and Indonesian (`SparkNotePad_id.ts`) with 2,247 strings, 0 unfinished entries, and strict EYD V / PASTI compliance.

- **41 New Modern Toolbar Icon Packs (69 Total Built-in Suites)**: Multiplied the icon library from 28 packs in v1.4.5 to 69 complete built-in suites across all 6 resolutions (16x16, 20x20, 24x24, 32x32, 48x48, 64x64):
  - 11 Thematic Suites: `royal_blue`, `notepad_pro`, `pastel`, `fluent_modern`, `macos_bigsur_modern`, `dark_neon_pro`, `macos_glass`, `modern_flat_colorful`, `glossy_3d_skeuomorphic`, `retro_8bit_pixel`, `sketchy_doodle`.
  - 30 Modern Suites: `01-macos-big-sur`, `02-windows-11-fluent`, `03-arc-browser-glow`, `04-nordic-frost-minimal`, `05-dracula-cyber-neon`, `06-catppuccin-macchiato`, `07-tokyo-night-storm`, `08-synthwave-80s`, `09-monokai-pro-vivid`, `10-solarized-accent`, `11-retro-commodore-64`, `12-retro-win95-classic`, `13-matrix-phosphor-green`, `14-gameboy-nostalgia`, `15-pixel-dungeon-rpg`, `16-claymorphism-3d`, `17-skeuomorphic-leather-brass`, `18-neu-brutalism-bold`, `19-isometric-voxel-3d`, `20-origami-paper-fold`, `21-cyberpunk-2077-yellow`, `22-lofi-aesthetic-grain`, `23-vaporwave-pastel-sunset`, `24-astronomy-deep-space`, `25-botanical-nature-green`, `26-blueprint-schematic`, `27-chalkboard-handdrawn`, `28-gouache-art-paint`, `29-stained-glass-mosaic`, `30-swiss-minimal-3d`.
  - Pristine Notepad++ Classic clean standard: completely eliminated floor drop shadows, halos, gray background tiles, and edge clipping across all packs, with 18% breathing margins preventing clipping on Retina displays.
  - Permanent Dark Toolbar Invariant (`#21252b`) locked across all themes and appearance modes to guarantee icon contrast.
- **Editor Context Menu Ergonomics**: Added **Paste & Match Style** (`pasteAndMatchStyle`, `Cmd+Alt+Shift+V` / `Ctrl+Shift+V`) to strip external formatting and match current editor indentation. Added **Search on Google** (`searchOnGoogle`, `Cmd+Alt+G` / `Ctrl+Alt+G`) to directly query selected text or word under cursor in system browser. Streamlined case conversion to direct **UPPERCASE** and **lowercase** actions without multi-tier submenus, and removed cluttered Run and Base64 actions.
- **General Preferences Options**: Added option to Enable / Disable Character Encoding Auto-detection (`enableEncodingAutoDetection`) and Save All Confirmation dialog (`enableSaveAllConfirmation`) under `Preferences > General`.
- **WCAG 2.1 Contrast Safety & Syntax Highlighting Overhaul**: Integrated WCAG 2.1 relative luminance and contrast calculations (0.2126*R + 0.7152*G + 0.0722*B) guaranteeing minimum 4.0:1 contrast ratio across all 70+ themes. High-visibility Gold Badges (`#FFD700`, bold) for TODO, FIXME, BUG, HACK, NOTE. Warm golden amber for string escape sequences (`\n`, `\t`, `\xHH`). Theme-synchronized rounded border box indicator for SmartHighlighter word occurrences.
- **Standard 30MB–40MB Lightweight macOS DMG Packaging & Qt 6.2 Hardening**: Calibrated release DMG packaging strictly between 30MB and 40MB (36MB–39MB across Qt 6.2–6.12) while retaining universal Qt libraries and core rendering plugins (`libqsvg`, `libqsvgicon`, `libqgif`, `libqico`). Automated verification gate with valid CRC32 checksum, custom retina background, layout preset `.DS_Store` (680x440), and runtime launch test. Implemented `scripts/deploy-mac-bundle.sh` with architecture-aware `otool` header normalization and duplicate-slice deduplication resolving Qt 6.2 `macdeployqt` parsing errors on modern Xcode 15/16 macOS runners, enforced `INSTALL_RPATH "@executable_path/../Frameworks"` (`LC_RPATH`), protected Qt plugins from over-aggressive stripping, and added early headless CLI interceptor for clean verification. Fixed MOC preprocessor `#include <QObject>` in `src/widgets/FadingIndicator.cpp`.
- **Modern Split View Tab Coloring & Zero Theme Clash Architecture**: Eliminated legacy hardcoded peach/orange borders and unsightly dark metallic gradients in split mode by setting `ads::CDockManager::DisableStylesheet, true` and unifying all tab and dock area styling exclusively through `ThemeManager`. Implemented modern, theme-adaptive dual-state visual hierarchy for split editor panes:
  - **Active Tab in Focused Split Pane**: Seamless editor card background (`%5`), vibrant theme accent top border (`2px solid %6`), bold primary text (`%2`, weight 600), and seamless bottom merge into the editor viewport.
  - **Active Tab in Unfocused Split Pane**: Matching editor card background (`%5`), refined subtle indicator line (`2px solid %12`), and legible primary text (`%2`, weight 500), guaranteeing zero theme clash and optimal contrast across all light, dark, and custom palettes.
  - **Inactive Tabs**: Harmonized container background (`%1`), secondary text (`%4`), with smooth hover state (`%3`, text `%2`).
  - **Splitter Separators (`ads--CDockSplitter::handle`)**: Clean 1px theme border (`%3`) with interactive accent hover illumination (`%6`).
  - **Tab Close Button & Tab Bar Plus Button**: Modernized SVG iconography matching theme modes with soft coral hover highlight (`rgba(235, 87, 87, 0.25)`).
- **Auto-Completion UX & Non-Intrusive Defaults**: Auto-completion disabled by default (`autoCompletion = false`) in `ApplicationSettings.cpp` to prevent disruptive popups during normal typing. Cleared aggressive auto-fill triggers (`autoCSetFillUps("")`), preventing accidental candidate insertions when typing spaces or parentheses. Enforced `autoCSetChooseSingle(false)`, `autoCSetAutoHide(true)`, and calibrated word trigger threshold to 3 characters minimum with large-file protection guards.
- **Theme Renaming & Brand Consistency ("NotepadNext" -> "SparkNotepad")**: Harmonized default light theme palette identifier and family to `sparkNotepad` ("SparkNotepad Default") with automatic backward compatibility for legacy `notepadNext` settings keys. Updated toolbar icon pack branding and reset actions across the user interface.
- **Markdown & HTML Live Preview Lifecycle Hardening**: Synchronized dock visibility with active editor lifecycle in `MainWindow`: closing tabs or switching away from Markdown/HTML files automatically hides `markdownSafePreviewDock` when auto-show is enabled. Immediately hides the preview dock when all documents are closed (`editor == nullptr`).
- **Rendering & Memory Performance Optimizations**: Eliminated repetitive Scintilla IPC queries inside `HighlightedScrollBar::paintEvent` by precomputing track geometry, arrow heights, and total line counts outside the tick mark rendering loops. Replaced regular-expression word-splitting allocations (`split(QRegularExpression)`) in `MarkdownSafePreviewDock` with an ultra-fast linear zero-allocation word counter. Added early fast-path detection in `MarkdownPreviewEnhancer` to skip markdown regex pipelines for plain text without special tokens, and guarded against large-file preview memory spikes.
- **14-Pillar Code Quality & Multi-Linter Remediation**: 100% clean passes across `clangd`, `trunk check` (`cppcheck-qt`, `clang-format`, `ruff`, `shellcheck`), and `ctest`. Resolved dynamic linker dependencies (`libz3.5.3.dylib`), refreshed compilation database (`compile_commands.json`), and validated IDE diagnostics. 100% bilingual translation coverage (English & Indonesian).
- **Comprehensive Multi-Build updates.json & Force-Update Delivery Engine**: Upgraded `updates.json` to v1.4.6 covering the full build matrix: macOS Apple Silicon (arm64) and Intel (x86_64) across Qt 6.2–6.12, Linux Debian/Ubuntu (.deb) and RedHat/Fedora (.rpm) packages for both x86_64 and aarch64 architectures, and POSIX default editor scripts. Activated mandatory force update (`force-update: true`, `mandatory: true`, `minimum-supported-version: "1.4.6"`) across all builds to guarantee security, stability, and zero regressions for all previous versions. Upgraded `ReleaseManager` with a 3-tier update check pipeline (Tier 1: unmetered direct `updates.json` with hardware architecture awareness; Tier 2: official GitHub REST API with ETag caching; Tier 3: HTTP redirect location fallback). Enhanced `UpdateDialog` with prominent red/amber mandatory update badge, direct platform-specific package download link, and force update status messaging.
- **Markdown Live Preview & Engine Architecture Overhaul**: Researched and integrated modern best practices from `markedjs/marked`, `markdown-it`, `stackedit`, `editor.md`, `milkdown`, and GitHub Flavored Markdown (GFM). Consolidated and deduplicated callout rendering into `MarkdownPreviewEnhancer::enhanceCallouts`, eliminating duplicate implementations across dock and tab widgets. Implemented GitHub Alert Admonitions (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`) with high-contrast icons, tinted backgrounds, and accent borders in both light and dark themes. Added interactive Table of Contents generator (`[TOC]` / `{:toc}`) with hierarchical navigation and automatic heading slug anchors. Added automated heading slug generation (`<h1 id="...">`) to support deep linking and TOC navigation. Added emoji shortcodes expansion (e.g., `:rocket:`, `:sparkles:`, `:white_check_mark:`, `:fire:`, `:star:`, `:memo:`, `:100:`, etc.) with code block protection. Added keyboard shortcut chips `[[Key]]` -> `<kbd>Key</kbd>`. Harmonized `copyHtml()`, `openInBrowser()`, and `DocumentExportManager::markdownToHtml` to ensure exported HTML and clipboard contents contain full math, mermaid diagrams, task lists, footnotes, and callout enhancements. Fixed compilation database generation (`compile_commands.json`) with 685 synchronized header entries, resolving 945+ IDE linter errors and SonarLint language server issues.

---

## 2. Archive Summary: Release v1.4.5

SparkNotePad **v1.4.5** represents a major architectural milestone delivering 12 foundational feature pillars designed for professional developers, system administrators, and power users:

1. **Closed Tab Stack & Reopen Closed Tab (`Ctrl+Shift+T` / `Cmd+Shift+T`)**:
   - `ClosedTabsManager` maintains a 50-entry FIFO stack preserving caret position, line scroll ratio, encoding, EOL mode, language syntax styling, and tab color tags.
2. **Tab Color Tagging & Grouping**:
   - `TabColorManager` provides 8 high-contrast, accessible color presets (Red, Orange, Yellow, Green, Cyan, Blue, Purple, Magenta) with persistent state.
3. **Autosave & Crash Recovery Manager (10s Interval, Strict 0600 Permissions)**:
   - `AutosaveRecoveryManager` writes background snapshots every 10 seconds for modified documents, enforced with POSIX `0600` permissions and SHA-256 integrity checksums. Interactive `CrashRecoveryDialog` allows selective recovery or discard on application relaunch.
4. **Comprehensive Extended Find/Replace Escape Engine**:
   - `ExtendedSearchParser` parses `\xHH` (hexadecimal byte), `\dDDD` (decimal byte), `\0` (NUL byte), `\b` (backspace), `\f` (form-feed), and `\v` (vertical tab) across Find/Replace and Quick Find.
5. **100+ Lexers Audit & Modern Language Expansion (129 Total Languages)**:
   - Added new native lexers: Crystal (`.cr`), Cangjie (`.cj`), LLVM IR (`.ll`), and JSON5 (`.json5`).
   - Modernized standard keyword sets: C23 (`_BitInt`, `constexpr`, `nullptr`), Rust 2024 (`gen`, `async gen`), Swift 6 (`consuming`, `borrowing`, `sending`), and TypeScript 5.8.
6. **Native Markdown / HTML / PDF Export Pipeline**:
   - `DocumentExportManager` integrated with pure `Qt6::PrintSupport` and Pandoc fallback engine.
   - Interactive `ExportOptionsDialog` supporting custom paper dimensions, orientation, margins, and CSS typography embedding.
7. **Markdown Preview Enhancements (30 Themes, markdown-it Formatting, Mermaid Diagrams & LaTeX Math Formulas)**:
   - Integrated 30 classless CSS preview themes (`GITHUB`, `GITHUB-DARK`, `ALMOND`, `AWSM`, `AXIST`, `BAMBOO`, `BULLFRAME`, `HOLIDAY`, `KACIT`, `LATEX`, `MARX`, `MINI`, `MODEST`, `NEW`, `NO-CLASS`, `PICO`, `RETRO`, `SAKURA`, `SAKURA-VADER`, `SEMANTIC`, `SIMPLE`, `STYLE-SANS`, `STYLE-SERIF`, `STYLIZE`, `SUPERSTYLIN`, `TACIT`, `VANILLA`, `WATER`, `WATER-DARK`, `WRIT`) based on `cleanrmd` / `simov/markdown-viewer`.
   - Comprehensive format detection regex: `\.(?:markdown|mdown|mkdn|md|mkd|mdwn|mdtxt|mdtext|text)(?:#.*|\?.*)?$` for Markdown and `\.(?:html|htm|shtml|xhtml|xht|dhtml)(?:#.*|\?.*)?$` for HTML.
   - Complete `markdown-it` format support: GFM tables, interactive task lists (`- [ ]`, `- [x]`), strikethrough (`~~text~~`), highlight (`==text==`), subscript (`~text~`), superscript (`^text^`), insert (`++text++`), footnotes (`[^1]`), protected code blocks, Mermaid diagrams, and LaTeX math.
   - Two-Way SyncScroll matching Scintilla editor line ratios with Markdown preview viewport.
8. **Developer Tools Suite**:
   - `DeveloperToolsEngine` providing JSON Prettify & Minify, URL Encode & Decode, Unicode Escape & Unescape, UUID v4 generation, and interactive `TimestampConverterDialog` (Epoch to UTC/Local).
9. **Scrollbar Navigation Markers & Corresponding Header/Source Switcher (`F4` / `Alt+O`)**:
   - `CorrespondingFileSwitcher` enables instant bidirectional switching between C/C++ headers and sources, and TypeScript/JavaScript source and test files.
   - `ScrollbarNavigationMarkers` renders visual markers for bookmarks and search matches on the scrollbar track.
10. **Native `.editorconfig` Automatic Parser & Enforcement**:
    - `EditorConfigParser` parses and automatically applies `indent_style`, `indent_size`, `tab_width`, and `end_of_line` with parent directory traversal up to `root = true`.
11. **Clipboard History Dock & Real-Time Character Info Dock**:
    - `ClipboardHistoryDock` maintains a 20-entry FIFO history queue with search filtering and direct editor insertion.
    - `CharacterInfoDock` displays real-time Unicode glyph preview, code point `U+XXXX`, Unicode character name, category, UTF-8/16/32 hex, and HTML entities.
12. **Fuzzy Quick Switcher (`Cmd+P` / `Ctrl+P`) & Document Minimap Dock**:
    - `QuickSwitcherDialog` provides a spotlight-style frameless quick switcher with subsequence fuzzy matching scoring open tabs and recent files.
    - `DocumentMinimapDock` delivers a lightweight overview minimap with viewport tracking and a >50 MB large file safeguard.
    - Native macOS Dock recent documents integration via `MacServicesHandler::updateDockRecentMenu`.
13. **Aksara Toolbar Icon Pack Suite Integration (28 Packs Total) & Menu Ergonomics**:
    - Integrated 10 curated Aksara toolbar icon packs (340 vector SVGs and PNGs) across macOS Big Sur, Windows XP/Vista/10/11, Ubuntu Yaru, Arch Linux, Elementary OS, and modern styles (28 built-in packs total).
    - Relocated Themes menu: Toolbar Icon Size placed prominently above Toolbar Icon Packs, moved Customize Toolbar into the Tools menu, and removed Open Custom Icon Pack from the menubar.
    - Integrated into `toolbar_icons.qrc` and `ToolbarIconManager.cpp` with alias normalization and comprehensive unit test coverage.
14. **SonarLint & Clang-Tidy Static Analysis Eradication**:
    - Resolved all 25 SonarLint/SonarQube and clang-tidy static analysis warnings across `src/` with 0 errors.
15. **Permanent Dark Mode Toolbar Invariant Across All Modes and Themes**:
    - The main toolbar (`#mainToolBar`, `QToolBar`) is permanently locked to a dark background (`#21252b`) across all color themes, light/dark modes, and operating system appearance settings.
    - Prevents pastel and chromatic icons from rendering on light backgrounds, eliminating invalid Qt Style Sheet tokens (`:not()` and `!important`) to ensure 100% clean QSS parsing without Cocoa native bleed-through.
16. **Canonical IANA Media Types Default Editor Integration (100+ Formats)**:
    - Expanded `SparkNotePad-Default-Editor.sh` and Linux default handler scripts to adhere to the official IANA Media Types registry.
    - Seamlessly associates 100+ file extensions across source code, configuration languages, systems programming, and web documents with SparkNotePad.
17. **Permanent Lightweight DMG Packaging Standard (30MB–34MB, < 35MB Ceiling)**:
    - Streamlined macOS release DMG bundling via `scripts/package-dmg.sh`, strictly enforcing a 30MB–34MB footprint (under the 35MB ceiling).
    - Preserves custom `.DS_Store` presentation (`dmg-ds-store`), Retina `@2x` background graphics (`.background/dmg-background@2x.png`), and custom volume icons (`.VolumeIcon.icns`).

---

## 2. Historical Summary: Release v1.4.0

SparkNotePad **v1.4.0** delivers high-impact productivity enhancements inspired by deep analysis of Nextpad++ and contemporary text editors, combined with enterprise-grade 2025–2026 vulnerability mitigations and model context protocol connectivity:

1. **Configurable Font Line Spacing (Extra Ascent & Descent)**:
   - Configurable from Preferences > Margins/Padding (`spinBoxExtraLineAscent` and `spinBoxExtraLineDescent` from 0 to 30 px).
   - Backed by Scintilla's `SCI_SETEXTRAASCENT` and `SCI_SETEXTRADESCENT` via `ScintillaNext::setExtraLineSpacing()`.
   - Real-time application across all active and subsequently opened tabs via `EditorManager`.

2. **Enriched Document Tab Tooltips with Complete Metadata**:
   - Implemented `DockedEditor::buildEnrichedToolTip()` displaying canonical file path, byte/KB size, line count, character length, text encoding name (`encodingName()`), EOL format (`CRLF`, `LF`, `CR`), and file modification timestamp.
   - Live updates triggered on active tab change, file rename, and buffer dirty/clean save point notifications.

3. **Non-Backtracking Fuzzy Subsequence Matching Engine**:
   - `RegexSafetyEngine::buildFuzzySubsequencePattern()` converts input tokens into deterministic linear regex patterns (`[^char]*char...`).
   - Integrated into Find/Replace Dialog (`checkBoxFuzzy`) and Quick Find Bar (`buttonFuzzy` `~`).
   - Resistant to Regular Expression Denial of Service (ReDoS).

4. **Batch Macro Execution Across All Open Documents**:
   - Extended `MacroRunDialog` with execution scope selection: "Current Document" or "All Open Documents".
   - Automatically loops over all managed tabs sequentially.

5. **Loopback Model Context Protocol (MCP) Server (`Opt-In via Preferences -> Integrations`)**:
   - High-integrity loopback backend in `src/features/LocalMcpServer` bound strictly to `127.0.0.1` / `::1` with constant-time Bearer token authentication, copy/rotate UI controls, HTTP/NDJSON framing caps (`1 MiB`), and `max_bytes` clamping (disabled by default in Preferences).
   - Provides standardized tools (`list_open_tabs`, `read_active_tab`).

6. **Enterprise Security Hardening (2025–2026 CVE Mitigations)**:
   - **CVE-2026-20841**: Protocol handler blocking (`NetworkSecurityPolicy::isSafeUriScheme()`) prohibiting dangerous schemes (`ms-office:`, `cmd:`, `powershell:`) and executable binary launches.
   - **CVE-2026-16762**: XML/JSON recursion guard (`ConfigIntegrityGuard::isPayloadStructureSafe()`) capping file size at 10 MB and recursion depth at 32 levels.
   - **CVE-2026-48778 / CVE-2026-48800**: Command injection prevention in external tools and enforcement of `0600` owner-only file permissions.

7. **One-Click Diagnostic Reporting**:
   - Help > Debug Info copies system specs, Scintilla 5.6.9, Lexilla 5.5.5, Lua 5.5.1, Qt version, and display metrics directly to the system clipboard.

8. **Localization Parity**:
   - 12 new translation keys translated in English and Indonesian `.ts` catalogs, producing 1,862 finished translations in compiled `.qm` files.

---

## SparkNotePad Release DocNote — v1.3.9

```text
================================================================================
Release Version     : 1.3.9 (Scintilla 5.6.9, Lexilla 5.5.5, Default Language & 14-Pillar Hardening)
Release Date        : 2026-11-07
Lead Maintainer     : Harry Dertin Sutisna Alsyundawy (@alsyundawy)
Organization        : ALSYUNDAWY IT SOLUTION (https://alsyundawy.com)
Repository          : https://github.com/alsyundawy/SparkNotePad
Core Editing Engine : Scintilla 5.6.9 (Vendored) & Lexilla 5.5.5 (Vendored)
Embedded Lua Core   : Sandboxed Lua 5.5.1 (Official Source)
Scripting Runtime   : Python 3.13+ Engine Bridge
GUI Framework       : Qt 6.5 / 6.8 LTS / 6.10 / 6.11 / 6.12 (C++20 ISO Standard)
Target Platforms    : macOS 11.0–26.0 (Apple Silicon & Intel), Linux (Ubuntu, Debian, Fedora, RHEL, openSUSE), FreeBSD 13–15
License             : GNU General Public License v3.0 (GPL-3.0-or-later)
Architecture        : 100% Additive Safe Enhancements Inspired by KDE Kate, Pluma MATE, Notepad-- & Notepad++
CI/CD Status        : 100% Passing across all release matrices, MegaLinter & CodeQL
================================================================================
```

---

## 1. Executive Summary: Release v1.3.9

SparkNotePad **v1.3.9** is a major foundational milestone encapsulating all technical progressions from v1.3.8 to v1.3.9. It brings official upstream updates for the core Scintilla and Lexilla editing engines, addresses security and algorithmic issues in search and replace, enriches syntax highlighting for Markdown front-matter, adds user-configurable default language preferences, restores full Qt 6.2 LTS backward compatibility (macOS Catalina & Ubuntu 20.04), establishes a 50+ binary release matrix with native Linux ARM64 packaging, and passes complete 14-pillar code review:

1. **Official Upstream Scintilla 5.6.9 & Lexilla 5.5.5 Core Integration**:
   - Upstream upgrade: replaced `thirdparty/scintilla` with official `scintilla569.tgz` and `thirdparty/lexilla` with `lexilla555.tgz` (160 files updated, 3,206 insertions).
   - Regenerated Qt wrapper interface (`ScintillaEdit.cpp` and `ScintillaEdit.h`) using Scintilla's official `WidgetGen.py`.
   - Restored full-color rendering for XPM images.
   - Accelerated line-start position queries by skipping redundant layout calculations during rapid scrolling.
   - Expanded cached lexeme buffer from 30 to 40 bytes to optimize large symbols and query identifiers.
   - Full Unicode 17 standard character category tables and case conversion support.
   - Resolved change history undo crashes during bulk deletion operations.
   - Lexilla memory safety hardening: fixed out-of-bounds writes (CWE-787) and reads (CWE-125) in DMIS, Perl, Raku, Ruby, TCMD, TeX, Visual Prolog, and X12 lexers.

2. **Sandboxed Lua 5.5.1 Engine Integration**:
   - Upgraded embedded Lua runtime to official Lua 5.5.1 in `thirdparty/lua`.
   - Strict sandboxing enforced: disabled unsafe system APIs (`os.execute`, `io.*`, `debug.*`, `package.loadlib`) to prevent arbitrary code execution via untrusted extensions or theme scripts.

3. **Markdown Front-Matter Syntax Highlighting**:
   - Introduces 3 new Lexilla 5.5.5 style IDs in `src/languages/markdown.lua` for YAML, TOML, and JSON front-matter:
     - `SCE_MARKDOWN_FRONT_MARK` (ID 22): Boundary delimiters (`---`, `+++`, `{}`).
     - `SCE_MARKDOWN_FRONT` (ID 23): Front-matter body and value payload.
     - `SCE_MARKDOWN_FRONT_KEY` (ID 24): Front-matter attribute keys.
   - Enhanced lexers for HTML/JavaScript (`$`, `#`, non-ASCII identifiers, nested template literals), PHP (`$$var` variable variables as `SCE_HPHP_VARIABLE`), and SQL Oracle complement quotes (`GetQuoteComplement`).

4. **Selective NotepadNext Feature & Bug Fix Ports**:
   - **Fix Infinite Loop in Replace All (CWE-835 / DoS)**: Resolved an event loop hang in `Finder::replaceAll` (`src/Finder.cpp`) when matching zero-length regular expressions (`^`, `$`, `\b`, lookarounds) by enforcing position advancement via `editor->positionAfter()`.
   - **Search Dialog Direction Invariant**: Automatically unchecks and disables backwards direction search in `FindReplaceDialog.cpp` when Regular Expression mode is selected.
   - **Default Language Setting**: Added a user-configurable `DefaultLanguage` setting in Preferences > Editor for untitled/new documents, with dynamic language selection.

5. **About Dialog Overhaul & Dynamic Metadata Architecture**:
   - In `src/dialogs/AboutDialog.cpp`, dynamically parameterized the Release Tag link with `APP_VERSION` so it always links to `v1.3.9` without stale hardcoded tags.
   - Updated engine attribution to Scintilla 5.6.9 & Lexilla 5.5.5 across About, Maintainer, and Diagnostics cards.
   - Synchronized plain-text system info copy clipboard to reflect Scintilla 5.6.9 and Lexilla 5.5.5.
   - Explicitly preserved attribution to `NotepadNext-MacOS` (`@alsyundawy`) as the foundational macOS port repository.

6. **Full Qt 6.2 LTS Backward Compatibility (macOS Catalina 10.15 & Ubuntu 20.04 LTS)**:
   - In `src/utils/TokenForensicUtils.cpp`, replaced `QTimeZone::UTC` (Qt 6.5+) with universal `QTimeZone::utc()` supported across all Qt 6 releases.
   - In `src/dialogs/MainWindow.cpp`, replaced `QLatin1StringView` (Qt 6.4+) with universal `QLatin1String` (Qt 6.2+).
   - In `src/widgets/TabsQuickActionsBar.cpp` & `.h`, replaced `QLatin1StringView` and cleaned redundant inline specifiers.
   - In `src/features/ThemeManager.cpp`, implemented `parseColor` fallback for Qt < 6.4 where `QColor::fromString` is absent.
   - In `src/utils/HashIntegrityManager.cpp`, guarded Qt 6.4+ cryptographic APIs with `QT_VERSION_CHECK(6, 4, 0)`.

7. **Restored Multi-Architecture CI Matrix & Automated Release Publishing**:
   - Restored and verified Qt 6.2 LTS matrix jobs on macOS Catalina and Ubuntu 20.04 runners.
   - Added native Linux ARM64 (`aarch64`) packaging across Ubuntu, Debian, and RPM distros for Qt 6.8, 6.10, 6.11, and 6.12.
   - Prioritized x64 jobs first, publishing release artifacts immediately upon individual job completion.
   - Pinned canonical default release artifact to Qt 6.5 LTS.
   - Expanded release artifact catalog to 50+ distribution binaries.

8. **Framework Pruning & macOS DMG Aesthetics Enhancement**:
   - Pruned unused Qt frameworks (`QtPdf`, `QtQml`, `QtQuick`, `QtVirtualKeyboard`) from release DMGs, saving ~15MB.
   - Enhanced DMG packaging pipeline with custom background, drag-and-drop indicator, 680x440 window layout, eliminated unstyled fallback `--skip-jenkins` in CI, and validated checksum integrity via `hdiutil`.
   - Verified local DMG generation: `build/SparkNotePad-v1.3.9-x64.dmg` (33 MB) successfully created and verified.

9. **100% Bilingual Localization Parity (i18n)**:
   - Synchronized 1,850 translation strings across Indonesian and English catalogs with 0 unfinished entries.

10. **14-Pillar Code Quality & Zero-Defect Linter Verification**:
    - Zero warnings across `clangd --check`, `cppcheck` (152 `src/` files), `clang-tidy`, and SonarLint.
    - Strict Unix Makefiles compilation enforcement with controlled `-j2` concurrency (Ninja permanently prohibited).
    - 51/51 unit tests passed in `SparkNotePadTests`.
    - 100% parity across Python 3.14 and 3.15 environments (73 identical modules).

---

## 2. Historical Summary: Release v1.3.8

SparkNotePad **v1.3.8** delivers complete toolbar customization, an expansive 21-pack icon theme architecture, dedicated Preferences tabs, desktop menu reorganization, and 100% finished bilingual localization parity:

1. **21 Built-in Toolbar Icon Packs (Multi-DPI & Retina @2x)**:
   - Complete icon pack ecosystem: Modern Ribbon, Microsoft Fluent UI (Win 11), Windows 11 (Fluent 2), Windows 7 (Aero Glass), Windows XP (Luna Classic), Fugue Classic (Silk Suite), Notepad++ Classic, NotepadNext Classic, Monochrome Outline, Vibrant DuoTone, Material Design Sharp, Pixel Design, Monoline Minimal, Notepad++ Green, Notepad3 Warm, Humanity GNOME, Elementary OS Flat, Breeze KDE, Papirus Rounded, macOS Cupertino, and VS Code Codicons.
   - Dynamic icon scaling across 16x16, 20x20, 24x24, 32x32, 48x48, and 64x64.
   - Intelligent Dark Mode HSL luminance tone mapping preventing icon washing-out on dark canvases.

2. **Dedicated Preferences Tabs ("Themes & Toolbar" & "Custom Toolbar Config")**:
   - **Tab 3 ("Themes & Toolbar")**: Relocated Themes styling (Active Theme, Window Opacity, Tail Interval, Display Safety) into a unified tab with Toolbar Icon Packs manager (21 packs, responsive description card layout, size selector, icon previews, custom pack folder launcher, and rescan).
   - **Tab 4 ("Custom Toolbar Config")**: Embedded visual toolbar customizer widget (`CustomizeToolbarWidget`) directly inside Preferences with live search, action adding/removing/reordering, separator insertion, and hot-reload.

3. **Standard Desktop Editor Menu Hierarchy**:
   - Reversible Hex/Binary View relocated directly below Compare in the top-level Tools/View menu (`Ctrl+Alt+H` / `Cmd+Alt+H`).
   - Restart Application relocated to macOS Application menu directly above Quit (`QAction::ApplicationSpecificRole`).
   - Duplicate manual Character Palette removed in favor of native macOS system palette.
   - View menu streamlined without duplicate Side Panels submenu.

4. **100% Bilingual Localization Parity across English & Indonesian**:
   - Complete synchronization of 1,924 UI strings with 0 unfinished entries across `SparkNotePad_en.ts` and `SparkNotePad_id.ts`.

5. **In-Tab Markdown & HTML Live Preview**:
   - Central dock area (`ads::CenterDockWidgetArea`) live preview tabs with GitHub callout styling (`[!NOTE]`, `[!TIP]`, `[!WARNING]`, etc.), zoom controls, reading time metrics badges, and "Preview in Default Browser" for HTML.

6. **14-Pillar Code Quality & Zero-Defect Linter Hardening**:
   - Comprehensive audit across Bug, Syntax, Runtime, Logic, Memory, Dead Code, Duplicate Code, Circular Dependency, Performance Bottleneck, Security Vulnerability, Maintainability, Scalability, Readability, and IDE Linter pillars.
   - 100% test pass rate across all 51 unit tests in `SparkNotePadTests`.

---

## 2. Prior Release: Release v1.3.7

SparkNotePad **v1.3.7** delivers a comprehensive suite of high-velocity developer ergonomics inspired by primary-source research into **KDE Kate**, **Pluma (MATE)**, **Notepad-- (cxasm/ndd)**, and **Notepad++** without breaking or regressing any existing functionality:

0. **Zero-Diagnostic Trunk, Clang-Tidy, SonarQube & Cppcheck Certification**:
   - Established official repository `.clang-tidy` configuration with tailored Qt checks.
   - Wrapped `main()` entrypoint in standard ISO C++ `try-catch` handlers resolving `bugprone-exception-escape`.
   - Applied `std::move` on `ApplicationSetting` constructors eliminating unnecessary copies.
   - Removed redundant `inline` keywords on `ApplicationSetting` getters and refactored `else-after-return` in `main.cpp`.
   - Re-synchronized Qt UIC autogenerated header `build/src/SparkNotePad_autogen/include/ui_MainWindow.h` from `src/dialogs/MainWindow.ui`, ensuring `actionRestart` and `actionTrimTrailingSpace` members resolve cleanly in AST.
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

1. **Notepad++ Style Top-Level `Tools` Menu & 16-Action MIME Tools Suite**:
   - Integrated top-level Tools menu located between View and Settings menus with complete vector icon support.
   - **Hash Submenu**: Complete cryptographic and non-cryptographic checksum suite: MD5, CRC32, XXHASH, SHA-1, SHA-256, SHA-384, SHA-512, SHA3-1 (SHA3-224), SHA3-256, SHA3-384, and SHA3-512, each equipped with `Generate...` (Notepad++ style interactive digest modal with real-time computation and per-line string hashing), Generate From File, Generate From Selection, and Verify / Hash Authenticity Validator actions.
   - **Hash & Authenticity Validator**: Direct standalone launcher for streaming hash validation (`HashIntegrityDialog`) supporting SHA-256, SHA-384, SHA-512, SHA3-1 (SHA3-224), SHA3-256, SHA3-384, SHA3-512, SHA-1, and MD5 (streamlined rename from "Cryptographic Hash & Authenticity Validator").
   - **Full 16-Action MIME Tools Suite (`MimeTools`)**:
     - _Base64_: Encode (unpadded), Encode with padding (`=`), Encode with Unix EOL (`\n` wrapped), Encode by line, Decode, Decode strict (with strict error reporting), Decode by line.
     - _Quoted-Printable_: Encode, Decode.
     - _URL_: Encode RFC1738, Encode RFC1738 by line, Encode Extended, Encode Extended by line, Encode Full (all non-alphanumeric chars), Encode Full by line, URL Decode.
   - **Converter Submenu**: Bidirectional ASCII <-> HEX and Decimal <-> HEX conversion.
   - **Relocated AES-256 Encryption**: Migrated from File menu into Tools for cleaner organization.
2. **Developer Help & Web Documentation Navigation (Run Menu)**:
   - Added instant documentation lookup with auto-selection or word-under-caret:
     - "Get PHP Help" (`Alt+F1` / Mac `Opt+F1`) -> `https://www.php.net/manual-lookup.php?pattern=` (or `https://www.php.net/`).
     - "Rust Documentation" (`Alt+F2` / Mac `Opt+F2`) -> `https://rust-lang.org/learn/`.
     - "Python Documentation" (`Alt+F3` / Mac `Opt+F3`) -> `https://www.w3schools.com/python/`.
     - "Wikipedia Search" (`Alt+Shift+F1` / `Ctrl+Alt+W`) -> `https://en.wikipedia.org/wiki/Special:Search?search=`.
3. **Interactive Shortcut Mapper & Customizer (`ShortcutCustomizerWidget` / `PreferencesDialog`)**:
   - Embedded dedicated **Shortcuts** tab directly inside `PreferencesDialog` (`m_tabWidget`) alongside `General` settings.
   - Streamlined menubar architecture: eliminated the redundant top-level `Settings` navigation menu from the menubar. Preferences and settings are natively consolidated in the platform-standard System / Application Menu (`SparkNotePad -> Preferences...` / `Cmd+,` on macOS, `Edit -> Preferences...` on Linux/Windows, and the primary toolbar). Shortcut mapping is cleanly integrated within `Preferences > Shortcuts`.
   - Real-time search/filter across actions, categories, and current key combinations.
   - Collision detection with visual warning badges to prevent duplicate bindings.
   - Per-action "Reset to Default", global "Reset All to Defaults", and in-tab "Apply Shortcuts".
   - Stored in `QSettings("Shortcuts")` with live application hot-reloading without restart.
   - Updated `AboutDialog` shortcuts reference note with direct pointer to `Preferences > Shortcuts`.
4. **GitHub API Rate Limit Elimination (`ReleaseManager`)**:
   - Resolved 60 requests/hour IP rate limits on update checks.
   - Added HTTP `ETag` / `If-None-Match` caching (`304 Not Modified` on unchanged releases without consuming API quota).
   - Added automatic fallback to unmetered GitHub web redirect endpoint (`https://github.com/alsyundawy/SparkNotePad/releases/latest`) on HTTP 403 or network failure, resolving release tags from the HTTP 302 `Location` header.
5. **Ergonomic Quick Open Placement & Compact Menubar Typography**:
   - Relocated Quick Open (`Ctrl+Alt+O` / `Cmd+Alt+O`) directly adjacent to Open in the File menu, keeping the Help menu clean.
   - Tightened QMenuBar item padding (`3px 6px`) and enforced compact `12px` font size for modern, compact navigation bar spacing without horizontal overflow.
6. **Omnibar Command Palette & Quick Open (`CommandPaletteDialog`)**:
   - Keyboard-driven floating modal (`Cmd+P` / `Ctrl+P` and `Cmd+Shift+P` / `Ctrl+Shift+P`) for fast tab switching, recent file navigation, `:line` jumping, and executing any editor action.
7. **Native Side-by-Side Visual Diff & File Compare Engine (`FileDiffDialog`)**:
   - Pure C++20 Myers/LCS difference algorithm with synchronized vertical scrolling, color-coded line markers, and fast navigation (`F7` / `Shift+F7`).
8. **Upgraded Project & Workspace Tree Dock (`FolderAsWorkspaceDock`)**:
   - Real-time bottom filter bar (`filterEdit`) with wildcard pattern matching, toolbar controls (Refresh, Collapse All), comprehensive context menu (Open, Open with System, Show in Finder, Copy Paths), and `.sparkproject` JSON detection.
9. **Swiss-Army Code Transformer & Forensics Suite (`TokenForensicUtils` & `CodeCompressPretty`)**:
   - Prettify/Minify XML/HTML using native Qt XML streaming engines.
   - SQL query formatting with keyword normalization and clause indentation.
   - JWT (JSON Web Token) decoding, inspection, and expiration timestamp validation.
   - Pluma-style Document Statistics with real-time Shannon Entropy calculation to identify encrypted or obfuscated code.
10. **Multi-Cursor UI Polish**:
    - Real-time active cursor counter in status bar (`[N Cursors]`).
11. **Critical Crash Prevention & Lifecycle Hardening**:
    - Eliminated fatal `Q_ASSERT(isFile())` abort on untitled/new documents in `ScintillaNext::getFilePath()` and `getPath()`.
    - Fixed potential Use-After-Free in `DockedEditor.cpp` destroyed slot.
    - Added null checks in `MainWindow::checkEditorsBeforeClose()`, `closeFile()` (`QPointer`), `isAnyUnsaved()`, and `ModernMessageBox::promptForSave()`.
12. **13-Pillar Production Code Review & 100% Linter Eradication**:
    - Generated 459-entry unified compilation database (`build/compile_commands.json` & root symlink) via `scripts/generate_compilation_database.py`.
    - Unified `.vscode/settings.json`, `.clangd`, and `sonar-project.properties` with uniform build path resolution, completely resolving 1,288 IDE diagnostics and 756 SonarLint C++ warnings.
    - `PreferencesDialog`: Modernized to pure RAII with `std::unique_ptr<Ui::PreferencesDialog>` and `std::make_unique`, eliminated `delete ui`, resolved variable shadowing on `idx`, replaced `std::bind` with `std::invoke`, completed alphabetical translation sorting (keeping system default at top), and un-nested ternary operators.
    - `ShortcutCustomizerDialog`: Decomposed action registration into `registerAction` and `traverseMenu` reducing cognitive complexity from 54 to < 10, added `const` member qualifiers to `onFilterTextChanged` and `saveShortcuts`, enforced pointer-to-const for menu traversals, and un-nested conditional ternary styling.
    - `MimeTools`: Converted `processByLine` to template helper taking arbitrary callable `Func &&func` to eliminate `std::function` heap allocation, fixed 64-bit `qsizetype` integer precision in `quotedPrintableDecode`, and refactored loop jumps into structured branches.
    - `ExternalToolManager` & `ReleaseManager`: Implemented C++17/C++20 if-with-initializer statements (`if (const auto it = ...; it != ...)`), replaced C-style arrays with `std::array` static constexpr tables, and modernized deprecated macros.
    - `MainWindow`: Extracted hash generation and verification helpers to anonymous namespace, keeping all lambda callbacks <= 17 lines, removed unused lambda captures `[this]` across 15 MIME and Hash tool handlers, and replaced legacy search with `std::ranges::find_if`.
    - Corrected all `ScintillaNext::getSelText()` Qt 6 type mismatches (`QByteArray` to `QString::fromUtf8()`).
    - 100% clean check across all translation units in `clangd`, `cppcheck-qt`, and `trunk check`.
13. **Toolbar Tooltip Translucent Floating Pill Styling & Accessibility**:
    - Restored hover tooltips for all 25 actions on `mainToolBar` in `MainWindow.ui`.
    - Implemented programmatic `Qt::WA_AlwaysShowToolTips` and child `QToolButton` tooltip synchronization.
    - Upgraded `QToolTip` CSS to modern floating translucent pill (`rgba(30, 34, 42, 0.94)`, `border-radius: 6px`, white text `#f0f6fc`, 1px subtle border) and installed `ToolTipTranslucentFilter` in `SparkNotePadApplication` enforcing `Qt::WA_TranslucentBackground` on `QEvent::Show`, completely eliminating macOS black square corner artifacts.
14. **Zero-Lag Menu Presentation & Native Icon Rendering**:
    - Eliminated high-overhead global `MenuIconEventFilter` event hook.
    - Enabled native menu icons via `QCoreApplication::setAttribute(Qt::AA_DontShowIconsInMenus, false);` before `QApplication` instantiation, restoring instant menu response.
15. **Cross-Platform Build & Documentation Matrix Expansion**:
    - Expanded project READMEs with direct cross-references to `doc/MACOS_CODESIGN_AND_NOTARIZATION.md`, `doc/BUILD_UBUNTU_DEBIAN.md`, `doc/LINUX_DEB_RPM_PACKAGING.md`, and `doc/DEVELOPER_GUIDE.md`.
    - Added standalone native macOS local DMG packaging guide (`cmake --build build --target dmg`) with verified ad-hoc codesigning and framework dependency bundling.
16. **Dedicated "Select All" Vector Icon & High-DPI Vector Suite**:
    - Designed custom monoline `select_all.svg` matching user design specifications.
    - Upgraded all legacy 16x16 PNG menu icons to crisp vector SVGs.
    - Assigned SVGs to `actionAboutQt`, `actionShowCharacterInfo`, `actionBase64Encode`, `actionBase64Decode`, `actionURLEncode`, `actionURLDecode`.
    - Upgraded `ActionUtils::createSolidIcon` to render 2x anti-aliased rounded rects querying `qApp->devicePixelRatio()`.
17. **Restoration of Main Toolbar Print Action & Menu Icon Sanitization**:
    - Restored `actionPrint` with `printer.svg` directly after `actionCloseAll` on `mainToolBar`.
    - Sanitized 26 spurious menu icons from container `QMenu` dropdown headings in `MainWindow.ui` and `MainWindow.cpp`.
    - Removed duplicate `settings.svg` and `select_all.svg` across ~150 non-toolbar text actions, reserving `settings.svg` strictly for Preferences/Settings and `select_all.svg` strictly for Select All.
18. **Static Analysis, Const-Correctness & Scope Hardening**:
    - Enforced pointer-to-const for `QMenu *` variables in `MainWindow.cpp` (`ensureMenuIconsVisible`) and `SparkNotePadApplication.cpp` (`eventFilter`), directly resolving SonarQube `cpp:S5416` warnings.
    - Scoped variable declaration `isTip` into `if` init-statement in `SparkNotePadApplication.cpp`, resolving SonarQube `cpp:S5418` warnings and restricting variable lifetime.

---

## 2. Architecture & Design Invariants

SparkNotePad maintains strict software architecture invariants across its entire codebase:

```text
+-----------------------------------------------------------------------------+
|                            SparkNotePad Core UI                             |
|  MainWindow  |  CommandPaletteDialog  |  FileDiffDialog  |  Tools Submenus  |
+-----------------------------------------------------------------------------+
                                      |
                                      v
+-----------------------------------------------------------------------------+
|                      Dock & Workspace Management Layer                      |
|      Qt ADS (Advanced Docking System)  |  FolderAsWorkspaceDock             |
+-----------------------------------------------------------------------------+
                                      |
                                      v
+-----------------------------------------------------------------------------+
|                        Text Editing Engine & Buffer                         |
|      ScintillaNext (Scintilla 5.6.9)  |  Lexilla 5.5.5 Syntax Lexers        |
+-----------------------------------------------------------------------------+
                                      |
                                      v
+-----------------------------------------------------------------------------+
|                          Security & Forensic Core                           |
|  Sandboxed Lua  |  TokenForensics  |  CryptoManager (AES-256) | RegexSafety |
+-----------------------------------------------------------------------------+
```

### Non-Negotiable Invariants

1. **Pure C++20 Standard**: All new modules utilize modern C++20 features (concepts, ranges, designated initializers, string_view, `std::span`).
2. **Buffer Safety & UTF-8 Integrity**: Text selections from Scintilla buffers are handled via explicit `QString::fromUtf8()` to prevent binary slicing or encoding corruption under Qt 6.
3. **No Unhandled Pointer Dereferences**: All editor retrieval operations (`currentEditor()`, `editor()`) are guarded against null states; untitled document buffers are safe against filesystem assertion failures.
4. **Sandboxed Scripting**: Lua execution environments are stripped of dangerous OS/IO execution primitives (`os.execute`, `io.popen`, `debug.*`), preventing arbitrary code execution.
5. **Memory Management**: Qt parent-child ownership is strictly enforced for widgets and dialogs; temporary dialogs use `QDialog::setAttribute(Qt::WA_DeleteOnClose)` or scoped stack allocation.

---

## 3. Comprehensive Feature Inventory (v1.3.7)

### 3.1 Notepad++ Tools Menu Suite

- **Hash Generation & Verification**:
  - MD5, CRC32, XXHASH, SHA-1, SHA-256, SHA-384, SHA-512, SHA3-1 (SHA3-224), SHA3-256, SHA3-384, SHA3-512 algorithms.
  - Generate from active document buffer without saving to disk.
  - Generate from highlighted text selection directly.
  - Generate from arbitrary external file via streaming file reader.
  - Checksum verification modal cross-validating computed hash against target string.
- **MIME Tools**:
  - Base64 Encoding & Decoding with RFC 4648 compliance.
  - URL Percent-Encoding & Decoding for web request strings.
  - Quoted-Printable Encoding for email and MIME headers.
- **Conversion Utilities**:
  - Bidirectional ASCII text to hexadecimal byte string.
  - Hexadecimal to plain ASCII text.
  - Decimal integer to Hexadecimal representation and vice versa.
- **Integrated Encryption**:
  - Military-grade AES-256-CBC with PBKDF2 key derivation and random 128-bit salt/IV.

### 3.2 Navigation & Workspace Productivity

- **Omnibar Command Palette**:
  - Spotlight modal overlay activated via `Cmd+P` / `Ctrl+P`.
  - Fuzzy-search switcher across open document buffers and recent files.
  - Direct line jumping using `:line` syntax (e.g. `:42`).
  - Command palette execution mode (`Cmd+Shift+P` / `Ctrl+Shift+P`) exposing all menu actions.
- **Side-by-Side Visual Diff**:
  - Pure C++20 Myers/LCS difference engine.
  - Synchronized vertical scrolling between original and modified panes.
  - Color-coded gutter and line markers (green for insertions, red for deletions, amber for changes).
  - Rapid navigation via `F7` (Next Difference) and `Shift+F7` (Previous Difference).
- **Workspace Project Tree**:
  - Real-time wildcard filter bar at bottom of dock.
  - Refresh and Collapse All toolbar actions.
  - Context menu for direct file opening, system reveal, and path copying.

### 3.3 Digital Forensics & Code Transformations

### 3.4 In-App Plaintext Documentation (`Docnote & Changelog`)

- **Help Menu Submenu (`menuDocnoteAndChangelog`)**:
  - Direct integration into top-level Help menu above About actions.
  - **Docnote** (`actionDocnote`): Instantly loads `DOCNOTE.txt` in a new Scintilla editor tab.
  - **Changelog** (`actionChangelog`): Instantly loads `CHANGELOG.txt` in a new Scintilla editor tab.
  - Plaintext format ensures lightning-fast rendering without external markdown or HTML viewer dependencies.
  - Embedded Qt application resource fallback (`:/doc/DOCNOTE.txt` and `:/doc/CHANGELOG.txt`) ensuring documents are always available even when running standalone binaries.

- **Document Statistics & Shannon Entropy**:
  - Comprehensive character, word, line, and byte metrics.
  - Real-time Shannon Entropy score ($H = -\sum p_i \log_2 p_i$) identifying packed or encrypted data payloads.
- **Structured Code Formatting**:
  - XML and HTML formatting and minification via `QXmlStreamReader`/`QXmlStreamWriter`.
  - SQL statement formatting with keyword uppercasing and clause indentation.
  - JSON Web Token (JWT) inspection decoding headers, payload claims, and expiration validation.

---

## 4. Linter & Static Analysis Zero-Defect Hardening

SparkNotePad v1.3.7 achieves **zero defects** across all static analysis and linting engines:

| Linter / Tool   | Target Files                            | Rules / Standards Enforced                         | Status                          |
| --------------- | --------------------------------------- | -------------------------------------------------- | ------------------------------- |
| **clangd**      | All 149 `src/*.cpp` & `src/*/*.cpp`     | ISO C++20, AppleClang AST validation               | **0 Errors (149/149 Clean)**    |
| **cppcheck-qt** | All C++ translation units in `src/`     | Memory leaks, uninitialized members, Qt best-rules | **0 Issues (Zero Errors)**      |
| **SonarLint**   | All C++ files                           | `cpp:S5416`, `cpp:S5418`, `cpp:S954`               | **0 Warnings / Clean**          |
| **trunk check** | Repository-wide                         | `clang-format`, `markdownlint`, `yamllint`, git    | **0 Issues (100% Clean)**       |
| **Qt Linguist** | `i18n/*.ts` (EN / ID)                   | 1,748 / 1,748 strings translated (0 unfinished)    | **100% Finished**               |
| **Security**    | Full codebase (`run-security-audit.sh`) | OWASP Top 10, CWE Top 25 Security Analysis         | **Passing (0 Vulnerabilities)** |

---

## 5. Security & Invariant Verification

```bash
# Verify Engine Invariants
bash scripts/verify-engine-invariants.sh

# Run Security Audit
bash scripts/run-security-audit.sh
```

- **CVE-2026-42214**: Neutralized via inert Lua variable binding and OS primitive stripping.
- **CVE-2026-48778 / CVE-2026-48800**: Protected via `ConfigIntegrityGuard` and strict `0600` permissions.
- **CVE-2026-20841**: Neutralized via `MarkdownSafePreviewDock` protocol scheme whitelist.
- **CVE-2025-14575**: Mitigated via TLS 1.2+ minimums and CWD certificate search blocking.

---

## 6. Automated Test Suite Metrics

All 49 native Qt unit tests across 10 test suites and 6 standalone utility algorithm suites pass with a 100% success rate:

```text
======================================================================
⚡ SparkNotePad Unit & Integration Test Suite
======================================================================
--- Running SparkNotePad Standalone Utility Algorithm Tests ---
[PASS] Base64 RFC 4648 Test Vectors
[PASS] Radix & Number Conversions (Hex, Bin, Oct, Dec)
[PASS] UUID / GUID v4 Validation
[PASS] JSON Minify and Prettify
[PASS] Math Expressions & Operator Precedence
[PASS] PBKDF2-HMAC-SHA256 (100,000 iterations)

✅ ALL STANDALONE UTILITY ALGORITHM TESTS PASSED SUCCESSFULLY!
Running native Qt test binary...
===================================================
⚡ SparkNotePad Unit & Integration Test Suite
===================================================
********* Start testing of TestBase64 *********
Config: Using QtTest library 6.12.0, Qt 6.12.0 (x86_64-little_endian-lp64 shared (dynamic) release build; by Apple LLVM 17.0.0 (clang-1700.3.19.1)), macos 15.8.1
PASS   : TestBase64::initTestCase()
PASS   : TestBase64::testStandardVectors()
PASS   : TestBase64::testUrlSafe()
PASS   : TestBase64::cleanupTestCase()
Totals: 4 passed, 0 failed, 0 skipped, 0 blacklisted, 2ms
********* Finished testing of TestBase64 *********
********* Start testing of TestMimeTools *********
PASS   : TestMimeTools::initTestCase()
PASS   : TestMimeTools::testBase64Suite()
PASS   : TestMimeTools::testQuotedPrintableSuite()
PASS   : TestMimeTools::testUrlEncodingSuite()
PASS   : TestMimeTools::cleanupTestCase()
Totals: 5 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestMimeTools *********
********* Start testing of TestNumberConverter *********
PASS   : TestNumberConverter::initTestCase()
PASS   : TestNumberConverter::testConversions()
PASS   : TestNumberConverter::cleanupTestCase()
Totals: 3 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestNumberConverter *********
********* Start testing of TestGuidTimestamp *********
PASS   : TestGuidTimestamp::initTestCase()
PASS   : TestGuidTimestamp::testGuidGeneration()
PASS   : TestGuidTimestamp::testIsoTimestamp()
PASS   : TestGuidTimestamp::cleanupTestCase()
Totals: 4 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestGuidTimestamp *********
********* Start testing of TestCaseConverter *********
PASS   : TestCaseConverter::initTestCase()
PASS   : TestCaseConverter::testConversions()
PASS   : TestCaseConverter::cleanupTestCase()
Totals: 3 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestCaseConverter *********
********* Start testing of TestMathEvaluator *********
PASS   : TestMathEvaluator::initTestCase()
PASS   : TestMathEvaluator::testEvaluation()
PASS   : TestMathEvaluator::cleanupTestCase()
Totals: 3 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestMathEvaluator *********
********* Start testing of TestCryptoManager *********
PASS   : TestCryptoManager::initTestCase()
PASS   : TestCryptoManager::testAesRoundtrip()
PASS   : TestCryptoManager::testWrongPassphraseRejection()
PASS   : TestCryptoManager::testTamperedCiphertextHmacRejection()
PASS   : TestCryptoManager::testTamperedMacRejection()
PASS   : TestCryptoManager::testTamperedIvRejection()
PASS   : TestCryptoManager::testTamperedSaltRejection()
PASS   : TestCryptoManager::testMagicHeaderRecognition()
PASS   : TestCryptoManager::testEmptyPassphraseAndCorruptedInput()
PASS   : TestCryptoManager::testPasswordStrengthEvaluator()
PASS   : TestCryptoManager::cleanupTestCase()
Totals: 11 passed, 0 failed, 0 skipped, 0 blacklisted, 1155ms
********* Finished testing of TestCryptoManager *********
********* Start testing of TestCodeCompressPretty *********
PASS   : TestCodeCompressPretty::initTestCase()
PASS   : TestCodeCompressPretty::testJsonMinifyPrettify()
PASS   : TestCodeCompressPretty::testCssMinify()
PASS   : TestCodeCompressPretty::cleanupTestCase()
Totals: 4 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestCodeCompressPretty *********
********* Start testing of TestLuaSecurity *********
PASS   : TestLuaSecurity::initTestCase()
PASS   : TestLuaSecurity::testExtensionPayloadsReturnLiteralResult()
PASS   : TestLuaSecurity::testSetVariableCreatesInertGlobal()
PASS   : TestLuaSecurity::testRestrictDangerousApisRemovesPrimitives()
PASS   : TestLuaSecurity::cleanupTestCase()
Totals: 5 passed, 0 failed, 0 skipped, 0 blacklisted, 1ms
********* Finished testing of TestLuaSecurity *********
********* Start testing of TestLuaSandbox *********
PASS   : TestLuaSandbox::initTestCase()
PASS   : TestLuaSandbox::testOsExecuteBlocked()
PASS   : TestLuaSandbox::testIoBlocked()
PASS   : TestLuaSandbox::testDebugLibraryBlocked()
PASS   : TestLuaSandbox::testDynamicLoadlibBlocked()
PASS   : TestLuaSandbox::testSafeStandardLibrariesWork()
PASS   : TestLuaSandbox::cleanupTestCase()
Totals: 7 passed, 0 failed, 0 skipped, 0 blacklisted, 3ms
********* Finished testing of TestLuaSandbox *********
======================================================================
✅ Unit & integration testing completed: 49/49 Qt tests passed (100%).
======================================================================
```

---

## 7. Verified Release Artifacts & Multi-Platform Matrix (v1.3.7)

All release packages and binaries are automatically compiled, tested, and packaged natively on GitHub Actions cloud runners across macOS Apple Silicon (`arm64`), macOS Intel (`x86_64`), and Linux Ubuntu/Debian/Fedora across Qt 6.5 through Qt 6.12:

| Artifact Name                                | Platform / Architecture                                                 | Size     | SHA-256 Checksum                                                   |
| :------------------------------------------- | :---------------------------------------------------------------------- | :------- | :----------------------------------------------------------------- |
| **`SparkNotePad-v1.3.7-x64.dmg`**            | macOS Intel (`x86_64`) Canonical (macOS 11.0–26.0, Qt 6.8 LTS)          | 28.73 MB | `7f063ac187f06c0e04d06e076cf593f6e46d508a4ee726004933e54a7786aa31` |
| **`SparkNotePad-v1.3.7-arm64.dmg`**          | macOS Apple Silicon (`arm64`) Canonical (macOS 11.0–26.0, Qt 6.8 LTS)   | 28.51 MB | `d9c1764d79861521709487b2331047e17eef71d194ce0f7f931180fc26453eef` |
| **`SparkNotePad-v1.3.7-qt6.5-x64.dmg`**      | macOS Intel (`x86_64`) Legacy Baseline (macOS 11.0+, Qt 6.5)            | 26.52 MB | `bfb10b107a18b9b7ffb06d0509111738b81b92099d6b33f4d263613441e02646` |
| **`SparkNotePad-v1.3.7-qt6.5-arm64.dmg`**    | macOS Apple Silicon (`arm64`) Legacy Baseline (macOS 11.0+, Qt 6.5)     | 27.32 MB | `a39a656c2a4a3f3f4e898310b27ee1a1d96b387e786ec4bbb9866ff4c982eaf2` |
| **`SparkNotePad-v1.3.7-qt6.8-x64.dmg`**      | macOS Intel (`x86_64`) LTS Release (macOS 12.0+, Qt 6.8)                | 28.73 MB | `7f063ac187f06c0e04d06e076cf593f6e46d508a4ee726004933e54a7786aa31` |
| **`SparkNotePad-v1.3.7-qt6.8-arm64.dmg`**    | macOS Apple Silicon (`arm64`) LTS Release (macOS 13.0+, Qt 6.8)         | 28.51 MB | `d9c1764d79861521709487b2331047e17eef71d194ce0f7f931180fc26453eef` |
| **`SparkNotePad-v1.3.7-qt6.10-x64.dmg`**     | macOS Intel (`x86_64`) Modern Release (macOS 13.0+, Qt 6.10)            | 28.96 MB | `2bc9b3dfd83e369cd268ecf050ae8b6b82447387678c441c39881dab8d3f156e` |
| **`SparkNotePad-v1.3.7-qt6.10-arm64.dmg`**   | macOS Apple Silicon (`arm64`) Modern Release (macOS 14.0+, Qt 6.10)     | 28.74 MB | `e539d7071c8a828ac23a7a8bf271f8ea5d165aacd3f86701179cd667d716e1be` |
| **`SparkNotePad-v1.3.7-qt6.11-x64.dmg`**     | macOS Intel (`x86_64`) Modern Release (macOS 13.0+, Qt 6.11)            | 29.38 MB | `e9110fc449cba81b8fb65dc5aa4c2c7dd0632a2c1427e07f783221530249cea9` |
| **`SparkNotePad-v1.3.7-qt6.11-arm64.dmg`**   | macOS Apple Silicon (`arm64`) Modern Release (macOS 14.0+, Qt 6.11)     | 29.16 MB | `f4cd8f5b057f74413311f4b62b97934237591aaf806c5b812e6e955393be8b25` |
| **`SparkNotePad-v1.3.7-qt6.12-x64.dmg`**     | macOS Intel (`x86_64`) Cutting-Edge (macOS 13.0+, Qt 6.12)              | 29.70 MB | `2f1d316cd6d3ca63d21583158f45923ab9ef8ade82279488d9a38e0e50295f84` |
| **`SparkNotePad-v1.3.7-qt6.12-arm64.dmg`**   | macOS Apple Silicon (`arm64`) Cutting-Edge (macOS 14.0+, Qt 6.12)       | 29.48 MB | `6c32d545306bc7715fb9dced4613cb2ba071b5d72c5a4ec5dc25dadf8675baa6` |
| **`sparknotepad_1.3.7_amd64.deb`**           | Linux Debian / Ubuntu x86_64 Canonical (`glibc 2.35+`, Qt 6.8 LTS)      | 4.75 MB  | `4f9a94588cdb6ed60a573e342bd015bf42666ff56da0233769a3511f3f41c713` |
| **`sparknotepad_1.3.7-qt6.5_amd64.deb`**     | Linux Debian / Ubuntu x86_64 (`glibc 2.35+`, Qt 6.5)                    | 4.75 MB  | `5fe80b8aa20573b260fa57d753f57b986aac644b9a8e020f6610f64b06726096` |
| **`sparknotepad_1.3.7-qt6.8_amd64.deb`**     | Linux Debian / Ubuntu x86_64 (`glibc 2.35+`, Qt 6.8 LTS)                | 4.75 MB  | `4f9a94588cdb6ed60a573e342bd015bf42666ff56da0233769a3511f3f41c713` |
| **`sparknotepad_1.3.7-qt6.10_amd64.deb`**    | Linux Debian / Ubuntu x86_64 (`glibc 2.39+`, Qt 6.10)                   | 4.79 MB  | `adb9e0c406486a019b0f5122572cc52b9bcb643ef965eb16bba8131f71867583` |
| **`sparknotepad_1.3.7-qt6.11_amd64.deb`**    | Linux Debian / Ubuntu x86_64 (`glibc 2.39+`, Qt 6.11)                   | 4.79 MB  | `25700826eb9f95ab7cadba1ea9f91ed15e74dbac9c315f4d207e313c86c30525` |
| **`sparknotepad_1.3.7-qt6.12_amd64.deb`**    | Linux Debian / Ubuntu x86_64 (`glibc 2.39+`, Qt 6.12)                   | 4.80 MB  | `109c3a4749641dc68e8414b6046f3ea7974843884636132d1a954f37d400c1e8` |
| **`sparknotepad-1.3.7-1.x86_64.rpm`**        | Linux Fedora / RHEL / SUSE x86_64 Canonical (`glibc 2.35+`, Qt 6.8 LTS) | 4.74 MB  | `82bb62bfd01ff161f391a2bd2e4a78d520021bf9659eb2deead3c0ef5b8d1e0d` |
| **`sparknotepad-1.3.7-qt6.5-1.x86_64.rpm`**  | Linux Fedora / RHEL / SUSE x86_64 (`glibc 2.35+`, Qt 6.5)               | 4.73 MB  | `77772d5df31053c200940e29b5a3673690fda69f071cddce8472f1036d530e2b` |
| **`sparknotepad-1.3.7-qt6.8-1.x86_64.rpm`**  | Linux Fedora / RHEL / SUSE x86_64 (`glibc 2.35+`, Qt 6.8 LTS)           | 4.74 MB  | `82bb62bfd01ff161f391a2bd2e4a78d520021bf9659eb2deead3c0ef5b8d1e0d` |
| **`sparknotepad-1.3.7-qt6.10-1.x86_64.rpm`** | Linux Fedora / RHEL / SUSE x86_64 (`glibc 2.39+`, Qt 6.10)              | 4.78 MB  | `89dae6760488e6772b63f5c2fa01e1e57276a32e8c4294591b9ead5e83f504f0` |
| **`sparknotepad-1.3.7-qt6.11-1.x86_64.rpm`** | Linux Fedora / RHEL / SUSE x86_64 (`glibc 2.39+`, Qt 6.11)              | 4.78 MB  | `28eb6ab3caf724defae55ab7bcad453afe212871881962fab8d4c18176a173cd` |
| **`sparknotepad-1.3.7-qt6.12-1.x86_64.rpm`** | Linux Fedora / RHEL / SUSE x86_64 (`glibc 2.39+`, Qt 6.12)              | 4.78 MB  | `b4e64582a087da4337ea2f42317ec1a487294859beab8d9120d49b9d512d3832` |
| **`SparkNotePad-Default-Editor.sh`**         | macOS Universal & Linux POSIX Association Script                        | 19.66 KB | `719b80f133c0d040a64d4788e9dad08c48ba846910d9bac555e3a629dd571522` |
| **`SparkNotePad-Default-Editor-Linux.sh`**   | Linux Dedicated 5-Layer System Default Editor Engine                    | 31.06 KB | `c6b9efec00d26d7a5e769f2e8730010cef9497e92ef4e3f8fabd272c6be624b3` |
| **`SHA256SUMS.txt`**                         | Cryptographic Release Checksums Manifest                                | 2.63 KB  | `18a863d7be1ba5e35abb08ab3b5c20b81260062ea8ff8bd13c456aabba439206` |

---

## 8. Developer Build & Verification

```bash
# 1. Configure CMake
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

# 2. Compile binaries
cmake --build build -j4

# 3. Run test suites
bash scripts/verify-engine-invariants.sh
bash scripts/run-unit-tests.sh
bash scripts/run-security-audit.sh

# 4. Run trunk linters
trunk check --no-fix
```

---

## 9. Upstream Credits & Attribution

SparkNotePad gratefully acknowledges the foundational contributions of:

- **Neil Hodgson & Scintilla/Lexilla Contributors**: Scintilla editing engine and syntax lexers.
- **Justin Dailey (dail8859)**: Creator of NotepadNext.
- **Zufu Liu (zufuliu)**: Creator of Notepad4.
- **Rizonesoft**: Creators of Notepad3.
- **The Qt Company**: Modern cross-platform Qt GUI framework.
