# 02. Feature Overview

SparkNotePad combines the heritage of the Scintilla text editing engine with modern developer ergonomics inspired by KDE Kate, Pluma (MATE), and Notepad--.

---

## 1. Scintilla 5.7.0 Core Editing Canvas

At the heart of SparkNotePad is **Scintilla 5.7.0** paired with **Lexilla 5.6.0**, delivering:

- **Sub-Millisecond Line Rendering**: Zero lag on files containing millions of characters.
- **Multi-Selection & Rectangular Column Editing**: Hold `Alt` (or `Option` on macOS) while dragging to select rectangular text blocks, or hold `Ctrl` (`Cmd` on macOS) while clicking to place multiple independent carets.
- **Multi-Cursor Status Bar Indicator**: The bottom status bar dynamically displays `[N Cursors]` whenever multi-selection is active.
- **Code Folding**: Hierarchical fold margins supporting indent-based, brace-based, and keyword-based folding.
- **100+ Built-In Language Lexers**: Highlighting for C, C++, C#, Python, Java, JavaScript, TypeScript, PHP, Rust, Go, Zig, SQL, HTML, XML, YAML, JSON, Markdown, Bash, Lua, and more.

---

## 2. Omnibar Command Palette & Quick Open

SparkNotePad v1.3.9 provides a floating spotlight modal:

### Quick Open Mode (`Cmd+P` / `Ctrl+P` or Kate `Ctrl+Alt+O`)

- **Tab Switching & Search**: Type keywords to instantly find and switch between any open document buffer or recently opened file.
- **Fuzzy Matching**: Matches fuzzy characters across full paths and file names.
- **Go-To-Line Jumping**: Type `:line` directly in the search bar (e.g., `:150`) to jump directly to line 150 of the active document.

### Command Runner Mode (`Cmd+Shift+P` / `Ctrl+Shift+P` or Kate `Ctrl+Alt+I`)

- Prefix any search with `>` (or launch via `Cmd+Shift+P`) to search and execute any editor action, menu command, transformer, or view toggle without touching the mouse.

---

## 3. Native Side-by-Side Visual Diff & File Compare

Inspired by `cxasm/notepad--` and Kate `DiffWidget`, SparkNotePad includes a native comparison engine:

- **Launch**: Access via `File > Compare / Visual Diff...`.
- **Dual Synchronized Panes**: Two Scintilla editor canvases scroll synchronously in vertical lockstep.
- **Pure C++20 Myers Difference Engine**: Computes shortest edit scripts (LCS) in memory without external diff dependencies.
- **Real-Time Line Highlighting**:
  - 🟢 **Green**: Inserted lines
  - 🔴 **Red**: Deleted lines
  - 🟡 **Yellow**: Modified lines
- **Rapid Keyboard Navigation**:
  - `F7`: Jump to Next Difference
  - `Shift+F7`: Jump to Previous Difference

---

## 4. Upgraded Project & Workspace Tree Dock

Manage codebase files with an integrated file system dock:

- **Live Bottom Filter Bar**: Type glob patterns or substrings in `filterEdit` to filter project tree items in real time.
- **Toolbar Actions**: One-click **Refresh** and **Collapse All** buttons.
- **Right-Click Context Menu**:
  - `Open`: Open file in the editor canvas.
  - `Open with System Application`: Launch file in default OS handler.
  - `Show in File Manager / Finder`: Reveal file location on disk.
  - `Copy Full Path` / `Copy Relative Path`: Copy paths to clipboard.
- **`.sparkproject` JSON Support**: Automatically detects and loads workspace configurations.

---

## 5. Additional Power Utilities

- **Real-Time Log Tail Monitoring (`Cmd+Alt+M` / `Ctrl+Alt+M`)**: Automatically reloads and tails log files as new lines are appended (`tail -f`).
- **Focused View**: Filters canvas lines to isolate only occurrences matching search terms.
- **JavaScript & Math Expression Evaluator (`Cmd+Alt+J` / `Ctrl+Alt+J`)**: Evaluate JavaScript snippets, trigonometric functions, and hexadecimal/binary calculations instantly.
- **Mark All Occurrences**: Real-time indicator highlighting across all matching words with count feedback in the status bar.

---

## 6. Notepad++ Style Tools Menu Suite

SparkNotePad v1.3.9 organizes power developer utilities under a top-level **Tools** menu:

- **Cryptographic Hash Submenu**: MD5, CRC32, XXHASH, SHA-1, SHA-256, SHA-512 with Generate (entire file), Generate From File, Generate From Selection, and Verify actions.
- **Cryptographic Hash & Authenticity Validator**: Direct launcher for streaming 64 KB chunk hash validation.
- **MIME Tools Submenu**: Base64 Encode/Decode, URL Percent Encode/Decode, and Quoted-Printable Encode.
- **Converter Submenu**: Bidirectional ASCII <-> HEX and Decimal <-> HEX conversion.
- **Relocated AES-256 Encryption**: High-assurance document encryption with PBKDF2 (100,000 rounds) organized cleanly under Tools.

---

## 7. Tab Bar Plus (+) Button & In-Tab Previews (v1.3.9)

- **Tab Bar Plus Button**: An integrated `+` button positioned at the end of the tab strip allows spawning new editor documents with one click.
- **In-Tab Markdown Preview**: Right-clicking `.md` tabs provides an in-tab preview pane rendered with GitHub styling, keeping workflows clean without opening external windows.
- **File Commander Explorer**: Upgraded explorer dock featuring two-pane ergonomics, quick bookmark paths, breadcrumb navigation, and metrics bars.
- **Hex/Binary View Toggle**: Switch instantly between normal text and hex memory dumps via `Tools > Toggle Hex / Binary View` (positioned directly beneath Compare, `Ctrl+Alt+H` / `Cmd+Alt+H`).

---

## 8. Universal High-DPI, Retina & Multi-Monitor Scaling (v1.3.9)

- **LCD-Optimized Font Rendering**: Enabled `SC_EFF_QUALITY_LCD_OPTIMIZED` and double-buffered drawing (`setBufferedDraw(true)`) for razor-sharp text on Apple Silicon Retina MacBooks, Intel Retina, 4K/5K/6K external monitors, and standard 1366×768 / 1080p displays.
- **Scale Factor Adaptation**: Dynamically recalculates font metric geometry and canvas repaint upon display scale changes (`DevicePixelRatioChange` and `ScreenChangeInternal`).

---

## 9. Complete Lexilla 5.6.0 Lexer Suite (139 Lexers / 181 Profiles)

SparkNotePad includes all **139 Lexilla 5.6.0 lexers** mapped across **181 verified Lua language profiles**, covering modern and legacy languages including AsciiDoc, BibTeX, Bicep, Cangjie, Clojure, Crystal, Elixir, GDScript, GLSL, HLSL, JSON5, LLVM IR, Mojo, Nix, OCaml, Raku, Solidity, SystemVerilog, Typst, WebAssembly, WGSL, and Zig.

---

## 10. Dedicated Preferences Tabs & Desktop Menu Ergonomics

- **Themes & Toolbar Tab (Tab 3)**: Relocates visual theme configuration, window opacity slider, tail -f reload interval, and multi-DPI display placement guard alongside the Toolbar Icon Packs manager (28 packs, responsive description card layout, size selector 16x16 to 64x64, live icon preview, custom folder loader, and rescan).
- **Custom Toolbar Config Tab (Tab 4)**: Embedded visual toolbar customizer widget (`CustomizeToolbarWidget`) directly inside Preferences with search filtering, action adding/removing/reordering, separator insertion, and live hot-reload.
- **Desktop Standard Menu Hierarchy**: Toggle Hex/Binary view below Compare, Restart Application in macOS Application menu directly above Quit (`QAction::ApplicationSpecificRole`), redundant Character Palette deduplicated, and clean View menu without duplicate Side Panels submenu.

---

## 11. Upstream Engine v1.3.9 Enhancements & Robust Packaging

- **Official Scintilla 5.6.9 & Lexilla 5.5.5 Core**: Accelerated line-start position queries, increased 40-byte cached lexeme capacity, Unicode 17 category maps, and memory safety hardening across all lexers.
- **Markdown Front-Matter Syntax Highlighting**: Native styling support for metadata delimiters (`---`, `+++`, `{}`), keys, and payload in `src/languages/markdown.lua`.
- **Default Document Language Preference**: Added configurable `DefaultLanguage` in `Preferences > Editor` applied automatically to all new untitled documents.
- **Search & Replace Regex Invariants**: Fixed zero-length regex infinite loops in Replace All and automatically disabled backwards search under Regular Expression mode.
- **Lean Bloatware-Free DMG**: Pruned unused Qt frameworks reducing installer footprint to ~31–33 MB, coupled with bulletproof `.DS_Store` styling guaranteeing branded backgrounds and icon placement across both local and CI environments.

---

## 12. Major v1.4.5 Enhancements & Productivity Suite

SparkNotePad v1.4.5 introduces 12 major foundational features:

- **Closed Tab Stack & Reopen Closed Tab (`Ctrl+Shift+T` / `Cmd+Shift+T`)**: Resilient 50-tab history stack restoring cursor positions, scroll ratios, text encoding, language, and tab colors.
- **Tab Color Tagging & Grouping**: 8 accessible color presets with visual tab borders and persistent storage.
- **Autosave & Crash Recovery (10s Interval, 0600 POSIX Permissions)**: Periodic snapshots with SHA-256 integrity and interactive recovery dialog.
- **Extended Search Escape Sequence Engine**: Linear tokenization supporting `\xHH`, `\dDDD`, `\0`, `\b`, `\f`, and `\v` in Find/Replace and Quick Find.
- **129 Syntax Lexers Expansion**: Added Crystal (`.cr`), Cangjie (`.cj`), LLVM IR (`.ll`), and JSON5 (`.json5`); updated C23, Rust 2024, Swift 6, and TypeScript 5.8 standards.
- **Native Markdown / HTML / PDF Export Pipeline**: Pure `Qt6::PrintSupport` and Pandoc fallback engine with custom page layout and typography options.
- **Markdown Preview Enhancements**: Mermaid diagram rendering containers, LaTeX math formulas (`$$...$$` block and `$...$` inline), and Two-Way SyncScroll.
- **Developer Tools Suite**: JSON Prettify/Minify, URL Encode/Decode, Unicode Escape/Unescape, UUID v4 generator, and Unix Epoch Timestamp converter.
- **Corresponding Header/Source Switcher (`F4` / `Alt+O`)**: Bidirectional switching for C/C++ (`.h` <-> `.cpp`) and TS/JS (`.ts` <-> `.test.ts`) with scrollbar navigation markers.
- **Native `.editorconfig` Automatic Parser & Enforcement**: Automatic indentation and newline enforcement traversing parent directories up to `root = true`.
- **Clipboard History Dock & Real-Time Character Info Dock**: Dockable FIFO clipboard history queue (20 items) and live Unicode code point inspector (`U+XXXX`, UTF-8/16/32, HTML entity).
- **Fuzzy Quick Switcher (`Cmd+P` / `Ctrl+P`) & Document Minimap Dock**: Spotlight-style frameless subsequence file/tab finder, and lightweight Scintilla minimap dock with a >50 MB large file safeguard.

---

## 13. v1.4.6 Iconography, Context Menu Ergonomics, Syntax Highlighting & Packaging Standard

- **30 New Modern Toolbar Icon Packs (69 Built-in Suites Total)**: Added 30 modern icon packs (16x16 to 64x64): `01-macos-big-sur`, `02-windows-11-fluent`, `03-arc-browser-glow`, `04-nordic-frost-minimal`, `05-dracula-cyber-neon`, `06-catppuccin-macchiato`, `07-tokyo-night-storm`, `08-synthwave-80s`, `09-monokai-pro-vivid`, `10-solarized-accent`, `11-retro-commodore-64`, `12-retro-win95-classic`, `13-matrix-phosphor-green`, `14-gameboy-nostalgia`, `15-pixel-dungeon-rpg`, `16-claymorphism-3d`, `17-skeuomorphic-leather-brass`, `18-neu-brutalism-bold`, `19-isometric-voxel-3d`, `20-origami-paper-fold`, `21-cyberpunk-2077-yellow`, `22-lofi-aesthetic-grain`, `23-vaporwave-pastel-sunset`, `24-astronomy-deep-space`, `25-botanical-nature-green`, `26-blueprint-schematic`, `27-chalkboard-handdrawn`, `28-gouache-art-paint`, `29-stained-glass-mosaic`, `30-swiss-minimal-3d`.
- **Editor Context Menu Ergonomics**: Added **Paste & Match Style** (`pasteAndMatchStyle`) and **Search on Google** (`searchOnGoogle`). Streamlined case conversions directly to **UPPERCASE** and **lowercase**.
- **General Preferences Additions**: Toggles for Character Encoding Auto-detection (`enableEncodingAutoDetection`) and Save All Confirmation dialog (`enableSaveAllConfirmation`).
- **WCAG 2.1 Contrast Safety & Syntax Highlighting Overhaul**: Mathematical luminance calculations guaranteeing 4.0:1 primary text contrast across all 70+ themes. High-visibility Gold Badges (`#FFD700`) for TODO/FIXME markers, warm golden amber escape sequences, and theme-synchronized rounded border box indicator.
- **Canonical 30MB–40MB Lightweight macOS DMG Standard**: Calibrated release DMG packaging to 38MB–39MB while retaining universal Qt libraries and standard image format plugins.
- **Pristine Notepad++ Classic Clean Standard**: Eliminated drop shadows, ambient halos, gray background tiles, and edge clipping across all packs.
- **Permanent Dark Toolbar Invariant**: Dark `#21252b` background enforced across all themes to preserve icon contrast.
- **Zero-Defect Linter Hardening & 14-Pillar Code Quality Gate**: 100% clean passes on `cppcheck`, `clangd`, `clang-tidy`, `trunk check`, `lint-check.sh`, and `ctest`.
- **Modern Split View Tab Coloring & Zero Theme Clash Architecture**: Eliminated legacy hardcoded peach/orange borders and unsightly dark metallic gradients in split mode by setting `ads::CDockManager::DisableStylesheet, true` and unifying all tab and dock area styling exclusively through `ThemeManager`. Implemented modern, theme-adaptive dual-state visual hierarchy for split editor panes:
  - **Active Tab in Focused Split Pane**: Seamless editor card background (`%5`), vibrant theme accent top border (`2px solid %6`), bold primary text (`%2`, weight 600), and seamless bottom merge into the editor viewport.
  - **Active Tab in Unfocused Split Pane**: Matching editor card background (`%5`), refined subtle indicator line (`2px solid %12`), and legible primary text (`%2`, weight 500), guaranteeing zero theme clash and optimal contrast across all light, dark, and custom palettes.
  - **Inactive Tabs**: Harmonized container background (`%1`), secondary text (`%4`), with smooth hover state (`%3`, text `%2`).
  - **Splitter Separators (`ads--CDockSplitter::handle`)**: Clean 1px theme border (`%3`) with interactive accent hover illumination (`%6`).
  - **Tab Close Button & Plus Button**: Modernized SVG iconography matching theme modes with soft coral hover highlight (`rgba(235, 87, 87, 0.25)`).
- **Auto-Completion UX & Non-Intrusive Defaults**: Auto-completion disabled by default (`autoCompletion = false`) in `ApplicationSettings.cpp` to prevent disruptive popups during normal typing. Cleared aggressive auto-fill triggers (`autoCSetFillUps("")`), preventing accidental candidate insertions when typing spaces or parentheses. Enforced `autoCSetChooseSingle(false)`, `autoCSetAutoHide(true)`, and calibrated word trigger threshold to 3 characters minimum with large-file protection guards.
- **Theme Renaming & Brand Consistency ("NotepadNext" -> "SparkNotepad")**: Harmonized default light theme palette identifier and family to `sparkNotepad` ("SparkNotepad Default") with automatic backward compatibility for legacy `notepadNext` settings keys.
- **Markdown Live Preview Dedicated Engine & Lifecycle Hardening**: Synchronized dock visibility with active editor lifecycle in `MainWindow`. Integrated GitHub Alert Admonitions (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`), automated Table of Contents generator (`[TOC]` / `{:toc}`), heading slug IDs (`<h1 id="...">`), emoji shortcodes (`:rocket:`, `:sparkles:`, etc.), keyboard shortcut chips (`[[Key]]`), and unified HTML/PDF export pipeline. Dedicated Markdown rendering with asynchronous image queuing ensures online badges and SVGs load seamlessly.
- **Rendering & Memory Performance Optimizations**: Eliminated repetitive Scintilla IPC queries inside `HighlightedScrollBar::paintEvent` by precomputing track geometry outside rendering loops. Replaced regex word-splitting allocations in `MarkdownSafePreviewDock` with an ultra-fast linear zero-allocation counter.
- **Comprehensive Multi-Build updates.json & Force-Update Delivery Engine**: Upgraded `updates.json` to v1.4.6 covering the full build matrix: macOS Apple Silicon (arm64) and Intel (x86_64) across Qt 6.2–6.12, Linux Debian/Ubuntu (.deb) and RedHat/Fedora (.rpm) packages for both x86_64 and aarch64, and POSIX default editor helper scripts. Enforces mandatory force-update across all builds, with an unmetered 3-tier update pipeline in `ReleaseManager` and direct platform package routing in `UpdateDialog`.

---

## 14. v1.4.7 Core Engine Upgrade, System Transfer, POSIX Inspector & 2026 CVE Security Hardening

- **Core Engine Upgrade to Scintilla 5.6.9 & Lexilla 5.5.5**:
  - Scintilla 5.6.9 brings Unicode 17 character categories, 40-byte lexeme caching, line-start layout bypass accelerating rendering, change history undo crash resolution, and restored XPM autocompletion/marker colors.
  - Lexilla 5.5.5 adds Markdown YAML/TOML/JSON front-matter styling, nested HTML/JS template literals, regex slash within character classes, PHP `$$variable` styling, SQL `q-string` speedups, and 12 upstream memory safety/OOB fixes (#388).
  - Applied the 4 official Lua 5.5.1 bug-fix patches.
- **System Transfer & Portable Workspace Bundle (`SparkTransferManager`)**:
  - Cross-platform export/import of preferences, custom themes (QSS), macros, sessions, and user scripts as `.sparkbundle` packages.
  - Hardened with Zip-Slip defense (`CVE-2026-57233`), traversal rejection (`CVE-2026-52886`), in-memory SHA-256 HMAC verification (`CVE-2026-52885`), and optional AES-256-CBC encryption.
- **POSIX Shell Inspector & Touch Utility (`PosixFileInspector`)**:
  - Real-time shebang dialect detection for Bash, Zsh, Dash, Ksh, POSIX sh, Python, Lua, and FreeBSD `rc.d` scripts.
  - Interactive status bar permission badge (`FieldPosixPerms`) with one-click `chmod +x` toggle.
  - Menu actions for toggling executable permissions and enforcing owner-only private mode (`chmod 0600`).
  - Precision file touch utility via POSIX `utimes`.
- **Stateless 3-Point `EncodingDetector` & Atomic Large-File Save Guard**:
  - 3-point sampling (header 16KB, midpoint 16KB, tail 16KB) for robust large-file character set detection via `uchardet`.
  - UTF-32 LE/BE BOM support.
  - Atomic file saving in `ScintillaNext::writeToDisk` using private sibling temporary files (`.filename.sparktmp`), `0600` permissions, `fsync()`, and atomic POSIX `rename()`.
- **Multi-Mode `GotoDialog` & Project Tree Safe Rename Preview**:
  - Multi-mode navigation supporting Visual Line:Col, Character Offset (`Line:-Col`), and Document Byte Offset with live target calculation.
  - Interactive safe rename dialog in `FolderAsWorkspaceDock` with traversal validation, collision checks, and dry-run preview.
- **Comprehensive 2025–2026 CVE Security Hardening**:
  - Automated regression test suite `tests/test_v147_features.h` verifying immunity against `CVE-2026-42214`, `CVE-2026-48778`, `CVE-2026-52885`, `CVE-2026-52886`, `CVE-2026-57233`, `CVE-2026-54758`, and `CVE-2026-77605`.
- **Complete Localization Synchronization**:
  - Updated translation catalogs `SparkNotePad_en.ts` and `SparkNotePad_id.ts` with 2,247 strings, 100% completion, 0 unfinished entries, and strict EYD V / PASTI compliance.

## 15. v1.5.0 Developer Tools Suite, GitHub Primer Markdown Safe Preview & Ergonomic Menus

- **Comprehensive Developer Tools Suite (`DeveloperToolsEngine` & `DeveloperToolsDialog`)**:
  - Interactive multi-tab Developer Tools Hub dialog (`Ctrl+Alt+T` / `Ctrl+Cmd+T`) with 5 dedicated functional tabs:
    - **Hash Tools**: 11 cryptographic hash algorithms (MD5, SHA-1, SHA-224, SHA-256, SHA-384, SHA-512, SHA3-224, SHA3-256, SHA3-384, SHA3-512, Keccak-256), file integrity hashing, and side-by-side verification comparison.
    - **MIME Tools**: Base64 line-by-line encode/decode, Quoted-Printable (RFC 2045), URL percent-encoding/decoding, and HTML entity encode/decode.
    - **Converter Tools**: Radix base converter (bases 2, 8, 10, 16), ASCII <-> Hexadecimal converter with configurable delimiters, and advanced Case Conversion.
    - **Encryption Tools**: HTML Document Protection with 3 distinct operational modes (JavaScript unescape, Base64 `atob()`, and Password AES-256-GCM with embedded CryptoJS runtime decryption harness) plus real-time password strength evaluation.
    - **Developer Tools**: Format and minify for JSON, XML, HTML, CSS, and JavaScript; RFC 7519 JWT Token Inspector; UUID v4 generator; and Unix Epoch / ISO-8601 bidirectional converter.
- **GitHub Primer Markdown Safe Live Preview (`mjbvz/vscode-github-markdown-preview-style`)**:
  - Re-engineered preview renderer conforming strictly to GitHub Markdown CSS specifications.
  - Eliminated Qt rich text formatting artifacts to preserve GitHub typography, borders, table zebra striping, and code styling.
  - Modernized fenced code block containers with GitHub Primer `#0d1117` dark container, file header pill (`#161b22`, `#30363d` border), rounded pill badges (`#21262d`), clean copy action button (`[ ❐ ]` / `[ ⎘ Copy ]`), and pure monospace typography.
  - Guaranteed 100% terminal-safe bash execution when copying: normalized multiline strict mode `IFS=$'[\r\n\t ]*'` to `IFS=$'\n\t'`, converted curly quotes to ASCII, enforced pure Unix LF, stripped trailing whitespace, and removed redundant copy labels (`[📋 Salin Perintah / Copy Code Block]`, etc.), guaranteeing copied bash commands paste and run without syntax errors.
  - Integrated SVG normalizer automatically rectifying Shields.io SVG scaling anomalies (replaces `font-size="100"` with `10`, strips `transform="scale(.1)"`, rescales textLength coordinates, and sets strict canvas clipping), eliminating giant, stretched, overlapping stacked badges.
  - Stripped Qt-unsupported `width="100%"` attributes that collapsed images to -2px, dynamically constrained images to viewport boundaries (capped at 850px), and implemented debounced asynchronous relayout (`performDeferredRelayout()`) once network images finish downloading to preserve exact document heights and eliminate visual overlaps.
  - Sub-Pixel Anchor-Bracketed Scroll Synchronization: replaced naive linear line ratios with anchor-bracketed sub-pixel scroll interpolation (`findAnchorBracket`), eliminating scroll drift and preview lag so the preview stays perfectly aligned with the editor in real-time.
  - Massive document resilience: validated on massive technical documents (such as Zimbra 10.1.21 Complete Production Guide with 6,000+ lines) without memory spikes, lag, or rendering limits.
  - Eliminated 3.1-second macOS font database rebuild lag on every preview refresh by replacing non-existent `-apple-system` font references with standard `'Helvetica Neue', Helvetica, Arial, sans-serif` across all 30 markdown themes.
  - Added native GitHub Alert Callout rendering (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`).
  - Completely removed "Open in Default Browser" buttons and actions for a self-contained, secure preview experience.
- **Top-Level Menu Restructuring**:
  - Top-level **Format** menu grouping character set encodings and newline conversions.
  - Relocated **Run & External Execution** to `Tools -> Run & External Execution` (`Ctrl+Alt+R` / `F5`).
  - Dedicated **Developer Tools** submenu inside `Tools`.
- **View & Window Management Enhancements**:
  - Full Window menu controls (Zoom, Tile Left/Right, Bring All to Front, Tab Navigation).
  - Toggles for Line Numbers, Code Folding, Indent Guides, Caret Line Highlight, and Read-Only mode.
- **Redesigned & Theme-Aware Tab Color System (`TabColorManager` & `DockedEditor`)**:
  - Re-engineered tab coloring with a complete ADS tab stylesheet preserving rounded corners, background gradients, and hover/active states.
  - Crisp 3px top accent bar (`border-top: 3px solid <color>`) with subtle background tinting (28% active, 14% inactive).
  - Extended color persistence to untitled buffers (`new 1`, `new 2`) with auto-migration upon file save/rename.
  - Added `Custom Color...` picker (`QColorDialog`) and dedicated `Clear Tab Color` action with visual icons.
  - Dynamic palette synchronization across Light and Dark theme switches without losing tab color tags.
- **Editor Context Menu Ergonomic Separator**:
  - Added dedicated visual separator between `Select All` and `UPPER CASE` / `lowercase` in the editor right-click context menu, cleanly isolating selection commands from case transformation tools.
- **Developer Tools Hub Layout & Universal Tooltip Overhaul**:
  - Standardized compact button geometry (`font-size: 10px`, `padding: 2px 6px`, `min-height: 24px`, base font `9.5pt`) to eliminate all button label truncation across resolutions and languages.
  - Removed restrictive minimum width constraints and split crowded utility controls into two spacious, balanced rows (`rowJwt` and `rowUuid`).
  - Added comprehensive, informative tooltips (`setToolTip(...)`) across 100% of dialog widgets without exception (buttons, tabs, inputs, checkboxes, spinboxes, and comboboxes).
- **Shields.io Badge Spacing & Paragraph Layout**:
  - Enforced 34px vertical line height and proper margins for paragraphs containing badges and inline images, completely eliminating vertical clipping and overlapping in documents like `SparkleSFTP/README.md`.
- **Complete i18n Localization**:
  - 100% translation coverage for Indonesian (`SparkNotePad_id.ts`, 2,347 strings) and English (`SparkNotePad_en.ts`, 2,376 strings) with 0 unfinished entries, compiled to binary `.qm` packages.

## 16. v1.5.5 Core Engine Upgrade (`Scintilla 5.7.0` / `Lexilla 5.6.0`), 139 Lexers & Addendum Hardening

- **Pinned Core Engines**: Synchronized vendored `Scintilla 5.7.0` and `Lexilla 5.6.0` (with SHA-256 verification via `cmake/pins.cmake`), retaining patched `Lua 5.5.1` (#1–#4) plus upstream `LexDMIS.cxx` self-overlapping `strncpy` UB remediation (`thirdparty/PATCHES.md`).
- **139 Lexers & 181 Audited Profiles**: Fixed 16 legacy `L.lexer` mismatches and added 52 missing profiles (`tools/gate_profiles.py --min 125`), with bounded keyword sets (`0..8`) and opt-in substyle lifecycle support.
- **Symbolic Style Stability (`SCE_*`)**: Added `src/StyleNames.h` (`2,211` constants) and `migrations/style-id-map-1.5.5.json` (`0` numeric ID regressions vs `v1.5.0`) alongside `LexerStyleHelper`.
- **v1.5.5 Addendum Security, Cross-OS & Stability Hardening (`ADD-155-01`..`ADD-155-10`)**:
  - **Sealed Lua `5.5.1` Sandbox & Non-Fatal Panic**: Restricted `package.searchers` to QRC resources, blocked `require("debug")` / `os.*` / `io.*` even across `LuaExtension` re-init, added a `32 MiB` bounded allocator + instruction limit hook, and eliminated `qFatal` aborts.
  - **Strict Offline `MarkdownBrowser` & FreeBSD Parity**: Blocked outbound `http`/`https` requests in Offline Mode, enforced TLS 1.2+ and `10 MiB` image/SVG size caps, replaced `/bin/bash` hardcoding with POSIX `/bin/sh` fallback and safe quoting, and implemented `Q_OS_FREEBSD` / `__FreeBSD__` parity across 6 files.
  - **Large-File Encoding Seam, Atomic Recovery & Bounded Compute**: Added UTF-8/UTF-16/UTF-32 carry-over across `4 MiB` disk read boundaries, hardened `writeToDisk()` for writable symlinks and short writes, converted `AutosaveRecoveryManager` to `QSaveFile` (`0600` + unique tab UUIDs), replaced the `O(N*M)` diff matrix with bounded iterative Hirschberg LCS, enforced ReDoS guard aborts across all `FindReplaceDialog` operations, added refcounted `TailMonitoringManager` watching, and applied theme-adaptive row contrast in `SearchResultsDock`.
- **Single-Source Versioning & QA Gates**: Consolidated version metadata in root `VERSION` (`1.5.5`), synchronized `2,536`-entry `0`-unfinished `en`/`id` i18n parity, passed all `32` `SparkNotePadTests` suites (`224` test cases across Release & `ASan+UBSan` + libFuzzer smoke), and achieved `0` issues across `clang-tidy`, `cppcheck`, `flawfinder`, and `trunk check`.

## 18. v1.6.5 Security Hardening, Completed Macro Shortcuts & Dead-Code Cleanup

- **CryptoManager (`CWE-327`, `CWE-316`)**: Replaced non-macOS lookup-table `PortableAes` with OpenSSL `EVP_aes_256_cbc()` and cleansed `passBytes` / `padded` buffers on every return path.
- **MCP, Preview, JS Sandbox & Update Hardening**: Hardened `LocalMcpServer` (`APP_VERSION`, `CWE-190`, `16`-client cap, HTTP `405`/`501`, MCP `202 Accepted` notifications), `MarkdownBrowser` (SVG `<!ENTITY`/depth guard, `<= 8192px` raster limit, SSRF link-local block), `JsEvaluator` (`node:vm`), `NetworkSecurityPolicy` (`.app` bundle & symlink target check), `ExternalToolManager`, `SparkTransferManager`, `UpdateDialog`/`ReleaseManager`, and `MacServicesHandler.mm`.
- **Handlers, Performance & Cleanup**: Persistent macro shortcuts (`QSettings` `"MacroShortcuts"`), duplicate-name guard, `MacroManager` destructor leak fix, `O(N)` `FindInFilesEngine` multiline indexing, reverse-order multi-caret `ColumnEditorDialog` edits, byte-verified `DocumentationManager` cache refresh, and removal of unused modules (`InlineMathEvaluator`, `ScrollbarNavigationMarkers`, `EditorSelectionIterator`).

## 17. v1.6.0 Workspace Search, Hybrid Spell Checking, MCP UI, Crypto/Async Modernization & FreeBSD CI

- **Multi-Threaded Find in Files + Optional Runtime `ripgrep` (`SNP-160-01`)**: Implemented the 4th **Find in Files** tab in `FindReplaceDialog`, wired `actionFindInFiles` (`Cmd+Shift+F`/`Ctrl+Shift+F`), added streaming `FindInFilesEngine` with filter globs, canonical symlink-loop cycle guard, binary skip, `1 MiB` oversized-line skipping, `< 100 ms` cancel, optional `$PATH` `rg --json --` acceleration, and disk jump-to-line entries in `SearchResultsDock`.
- **Hybrid Zero-Bloat Native Spell Checking (`SNP-160-02`)**: Viewport-bounded (`±150` visible lines, `180 ms` debounce) inline squiggle decorator (`"spell_checker"` indicator) powered by AppKit `NSSpellChecker` on macOS and runtime `QLibrary` probing (`hunspell-1.7`/`1.6`/`hunspell`) on Linux & FreeBSD with silent `NullSpellChecker` fallback, personal dictionary (`spell_personal.dic`), context-menu suggestions, and Preferences toggle.
- **Bloat Pruning & Opt-In Minimal `simdutf` (`SNP-160-03`)**: Pruned obsolete `QSimpleUpdater` dependency (`ReleaseManager` natively manages updates) and added opt-in minimal singleheader `simdutf` `v8.2.0` (`-DSNP_USE_SIMDUTF=ON`, default `OFF`, SHA-256 pinned, zero `-march=native`).
- **OpenSSL PBKDF2, HTML CSP, Async Python & Bounded Macros (`SNP-160-04`)**: Upgraded Linux/FreeBSD `CryptoManager` KDF to OpenSSL `PKCS5_PBKDF2_HMAC`, streaming `QMessageAuthenticationCode`, and `std::memcpy`; hardened `.sparkbundle` ancestor canonicalization; added restrictive CSP `<meta>` + `addEventListener` in `DeveloperToolsEngine` HTML output; converted `PythonScriptEngine` to non-blocking async `PythonScriptTask`; and capped `Macro::replayTillEndOfFile()` (`100,000` max iterations).
- **Opt-In `LocalMcpServer` & `&Integrations` Tab (`SNP-160-05`)**: Signal/slot decoupled loopback MCP integration (`127.0.0.1`/`::1`, disabled by default) with Bearer token copy/rotate controls in `PreferencesDialog`.
- **Visibility Hygiene, FreeBSD 14.4 CI & Test Expansion (`SNP-160-06`, `SNP-160-07`)**: Scoped hidden visibility onto `lua`/`uchardet`, added automated `freebsd-ci` (`vmactions/freebsd-vm` 14.4), resolved `CWE-415` double-free in `EncodingDetector::detectUchardet()`, `UBSan` `vptr` downcast in `TailMonitoringManager`, `CWE-835` hang in `LexModula.cxx`, HTTP `401` `-32001` content false positives in `LocalMcpServer`, RAII key cleansing in `DeveloperToolsEngine`, malformed UTF-8 offset safety in `SpellCheckDecorator`, and async Python failure masking; passed `36` `SparkNotePadTests` suites (`257` tests under Release & `ASan+UBSan`), and synchronized `2,589` EN/ID translation strings (`0` unfinished) + `artifacts/sbom-1.6.0.cdx.json`.

---

Next Chapter: **[[03. User Interface & Themes|03-User-Interface-and-Themes]]**
