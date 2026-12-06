# SparkNotePad v1.5.5 — Stage G Final Engineering & Release Readiness Report

## 1. Release Verdict

**Verdict:** **`PARTIAL — READY FOR LOCAL TEST / CI & MAINTAINER SIGNING AUTHORIZATION`** (not yet ready for public tag/publish until GitHub Actions CI (`G14`, `G11` OSV/Trivy, extended `G9`) and Apple Developer ID signing + notarization (`G13`) complete).

- **Local macOS `x86_64` verification:** **COMPLETE & PASSING** across core engine upgrade (`G0`–`G2`), `139` Lexilla lexers / `181` profiles (`G3`), symbolic `SCE_*` style stability & `76` themes / dark toolbar (`G4`), single-source `VERSION = 1.5.5` (`G5`), static analysis (`G6`: `0` `-Werror` warnings, `0` warnings across `182`-CU `clang-tidy`, `cppcheck`, and `flawfinder >= 4`), `28/28` runtime test suites (`G7`, `ctest 5.46s`), ASan+UBSan+`leaks` (`G8`), bounded 91s libFuzzer smoke (`G9` `PARTIAL`), benchmarks (`G10`), static security + CycloneDX SBOM (`G11` `PARTIAL`), `2,530`-entry `en`/`id` i18n parity (`G12`), `37M` (`38,893,589` B) DMG packaging (`G13` `PARTIAL`), and documentation (`G15`).
- **Git / Tag / Release Guard:** Repository fixes, localized docs, wiki sync, and report artifacts ready for `main` push; no release tag (`v1.5.5`), GitHub Release upload, or live `updates.json` change created until maintainer authorization & notarization.

---

## 2. Reconciled Baseline vs Upgraded Stack

| Component | Baseline (`v1.5.0`, `7db4068`) | Upgraded (`1.5.5`) | Verification Reference |
| --- | --- | --- | --- |
| Application Version | `1.5.0` (scattered `1.3.9`/`1.4.7`/`1.5.0`) | `1.5.5` (single-source `VERSION`) | `artifacts/g5-version.log` |
| Vendored Scintilla | `5.6.9` | `5.7.0` (`cc9a20bb...`) | `artifacts/g0-pins.log` |
| Vendored Lexilla | `5.5.5` | `5.6.0` (`25a093ea...` + `LexDMIS.cxx` UB patch) | `thirdparty/PATCHES.md` |
| Vendored Lua | `5.5.1` (patches #1–#4) | `5.5.1` (patches #1–#4 + read-only `sparknotepad.*`) | `artifacts/g0-pins.log` |
| Verified Lexilla Lexers / Profiles | `129` Lua files (16 broken `L.lexer`) | `139` distinct Lexilla lexers / `181` audited Lua profiles | `artifacts/g3-lexers.log` |
| Symbolic Style Table | Numeric IDs only | `2,211` `SCE_*` symbols (`0` drift vs `v1.5.0`) | `artifacts/g4-styles-drift.log` |
| Translations (`en_US`, `id_ID`) | `2,511` active, `135` unfinished | `2,530` active, `0` unfinished | `artifacts/g12-i18n.log` |

---

## 3. Verification Gate Summary (`G0`–`G15`)

| Gate | Status | Key Metric & Observed Output | Evidence File |
| --- | --- | --- | --- |
| `G0` | `PASS` | Primary archive SHA-256 + license texts + `thirdparty/PATCHES.md` verified | `artifacts/g0-pins.log` |
| `G1` | `PASS` | Clean `Unix Makefiles` build (`-j4`, `-DSNP_WERROR=ON`) with LLVM Clang `23.1.6` & Qt `6.12.0` | `artifacts/g1-build.log` |
| `G2` | `PASS` | `16` Mach-O binaries inspected (`x86_64`) via `check_macos_arch.py` | `artifacts/g2-arch.log` |
| `G3` | `PASS` | `139` Lexilla lexers pre/post dead-strip parity + `181` valid profiles | `artifacts/g3-lexers.log`, `artifacts/g3-lexers-catalog.log` |
| `G4` | `PASS` | `2,211` `SCE_*` symbols (`0` renumbered), `76` themes + `#21252b` dark toolbar intact | `artifacts/g4-styles.log`, `artifacts/g4-styles-drift.log` |
| `G5` | `PASS` | `VERSION = 1.5.5`, `--version == SparkNotePad 1.5.5`, `0` unintended stale strings | `artifacts/g5-version.log` |
| `G6` | `PASS` | `0` warnings under `-Werror`; `0` warnings across `182` CUs (`run-clang-tidy`), `cppcheck`, `flawfinder` (`0` level >= 4 hits), `clangd`, & `0` project UB/leaks | `artifacts/g6-deadcode.log` |
| `G7` | `PASS` | `28/28` QtTest suites (`1/1 ctest`, `5.46s`, `0` fail, `0` skip) + 139 lexers + 60 example dirs + `102 MiB` buffer | `artifacts/g7-runtime.log` |
| `G8` | `PASS` | `28/28` suites pass under ASan+UBSan (`halt_on_error=1`); `leaks --atExit`: `0` leaks on probes | `artifacts/g8-sanitize.log` |
| `G9` | `PARTIAL` | `73,964` libFuzzer mutations in `91s` across `139` lexers (`0` crashes; 30m run in CI) | `artifacts/g9-fuzz.log` |
| `G10` | `PASS` | CLI warm startup `+1.25 ms` (`54.48 ms` vs `53.23 ms`), RSS `8408 KB`, Lexilla `48.95–58.79 MB/s` | `artifacts/g10-perf.log`, `artifacts/g10-perf.json` |
| `G11` | `PARTIAL` | Static audit `4/4` PASS; `sbom-1.5.5.cdx.json` (`10` components); `osv-scanner`/`trivy` deferred to CI | `artifacts/g11-security.log`, `artifacts/sbom-1.5.5.cdx.json` |
| `G12` | `PASS` | `2,530` active entries (`en_US` & `id_ID`), `0` unfinished, `100%` placeholder parity | `artifacts/g12-i18n.log` |
| `G13` | `PARTIAL` | `build/SparkNotePad-v1.5.5-x64.dmg` (`37M`, `38,893,589` B), `hdiutil verify` + `backgroundImageAlias` + live mount launch PASS; Developer ID signing/notarization `BLOCKED` locally (`0` keychain identities) | `artifacts/g13-package.log` |
| `G14` | `BLOCKED` | `actionlint` PASS on updated `.github/workflows/{build,release}.yml`; Linux `.deb`/`.rpm` & `arm64` require CI runners | `artifacts/g14-ci.log` |
| `G15` | `PASS` | `markdownlint-cli2` `0` issues across `98` docs; `trunk check`, `ruff`, `shellcheck`, `build_localized_docs.py`, 18+30 pillar review PASS | `artifacts/g15-docs.log`, `artifacts/pillar-review-1.5.5.md` |

---

## 4. Defects Discovered & Fixed During Verification

1. **Upstream Lexilla `5.6.0` `LexDMIS.cxx` `strncpy-param-overlap` UB (`G8`):** `LexerDMIS::Lex()` copied `UpperCase(tmpStr)` back onto `tmpStr` via `strncpy`, failing immediately under AddressSanitizer. Fixed by invoking `this->UpperCase(tmpStr);` cleanly (matching `LexerDMIS::Fold()`) and logged in `thirdparty/PATCHES.md`.
2. **Stale Version Placeholders Across C++/Deploy/CI (`G5`, `G14`):** Replaced `#define APP_VERSION "1.3.9"` fallbacks (`main.cpp`, `MainWindow.cpp`), hardcoded `5.6.9`/`5.5.5` (`AboutDialog.cpp`, `MarkdownBrowser.cpp`), unexpanded `${QMAKE_FULL_VERSION}`/`${MACOSX_DEPLOYMENT_TARGET}` in `deploy/macos/info.plist`, missing patch digit in `deploy/windows/version.rc.in`, and `.github/workflows/release.yml` regex matching removed `set(APP_VERSION` in `CMakeLists.txt`.
3. **16 Broken Lexer Mappings & Missing Extensions (`G3`):** Repaired 16 pre-existing `src/languages/*.lua` `L.lexer` mismatches and added 52 missing Lexilla `5.6.0` profiles.
4. **135 Pre-Existing Unfinished Localization Entries + 23 New (`G12`):** Completed all `158` unfinished translations in `SparkNotePad_en.ts` and `SparkNotePad_id.ts` to reach `2,530/2,530` (`0` unfinished).
5. **Test Harness / Build Hygiene:** Fixed pre-existing `-Wcomment` in `tests/test_extended_search_parser.h`, unused capture under `UNIT_TESTING` in `DocumentMinimapDock.cpp`, missing `QRegexSearch.cpp` in `SparkNotePadTests`, and `SC2337` pipefail grep races in `scripts/package-dmg.sh`.

---

## 5. Exact Non-Destructive Rollback Plan (`1.5.5 -> 1.5.0`)

1. Preserve user settings (`~/Library/Preferences/` / INI config), open session files, `.sparkbundle` (`1.4.7`) archives, and custom palettes/scripts (`v1.5.5` introduces zero destructive schema migrations).
2. Reinstall `/Applications/SparkNotePad.app` from archived `SparkNotePad-v1.5.0-x64.dmg` (or `v1.5.0` Linux `.deb`/`.rpm` package).
3. Launch `v1.5.0` normally; existing tabs, preferences, dark toolbar (`#21252b`), and `69` toolbar icon packs operate cleanly without manual cleanup.

---

## 6. Artifact & Checksum Manifest (`artifacts/SHA256SUMS-1.5.5`)

- `build/SparkNotePad-v1.5.5-x64.dmg`: `be2295556df86a58145eb9a4f12543ba968c492014ce0fee7b92e75e133183c5` (`38,893,589` bytes, `37M`)
- `build/install/SparkNotePad.app/Contents/MacOS/SparkNotePad`: `11afa678eda7fc4998a50a8a1e0ea4bc45178068dacbad89d3f0c5b5ced6b7ad` (`23,410,336` bytes)
- `artifacts/sbom-1.5.5.cdx.json`: `32fcc6680575f39af001af1e75b7bdf6837fb9644680c09c45f6dd7f2fbbd1c6`
- `migrations/style-id-map-1.5.5.json`: `7b8d391225d7666bc4dd67128226b0d4678a97086475b1396d8ac5553cfb6857`

---

## 7. Next Steps Requiring Maintainer Authorization

1. Review diff & verification logs under `artifacts/`, then push commit(s) to trigger full GitHub Actions matrix (`ubuntu-*`, `macos-15 arm64`, `verify-gates`, `verify-sanitizers-fuzz`, OSV/Trivy).
2. Provide Apple Developer ID & `AC_PROFILE` secrets (`T4`) in CI or local keychain to sign & notarize final `SparkNotePad-v1.5.5-*.dmg`.
3. Only after CI + notarization green: authorize `git tag v1.5.5`, GitHub Release publication, and `updates.json` / Homebrew cask URL update.
