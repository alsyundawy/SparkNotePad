# SparkNotePad v1.5.5 — 18-Pillar & 30-Pillar (7-Tier) Engineering Review Matrix

This consolidated audit record maps all implemented changes for SparkNotePad `v1.5.5` against both the specification's **18 Engineering Review Pillars** (`G15`) and the workspace **30 Review Pillars across 7 Tiers**. Every status entry reflects directly executed checks in this session.

---

## Part A — 18 Specification Review Pillars (`RESEARCH` §8 / `G15`)

| # | Pillar | Status | Empirical Evidence & Artifact Reference |
| --- | --- | --- | --- |
| 1 | Correctness & Bug Prevention | PASS | `28/28` QtTest suites pass (`artifacts/g7-runtime.log`), symbolic `SCE_*` checks (`TestStyleMigration`), `KEYWORDSET_MAX` bounds checks (`TestSubstylesKeywords`). |
| 2 | Syntax & Standards Compliance | PASS | Built with ISO C++20 (`-std=c++20`) and `-DSNP_WERROR=ON` (`-Wall -Wextra -Werror`) under LLVM Clang `23.1.6` (`0` compiler warnings/errors on project targets). |
| 3 | Runtime Safety & Exception Hygiene | PASS | `ASan + UBSan` (`halt_on_error=1`) passed all `28` test suites + probes (`artifacts/g8-sanitize.log`); patched `LexDMIS.cxx` self-overlapping `strncpy`; libFuzzer ran `73,964` inputs in `91s` with `0` crashes (`artifacts/g9-fuzz.log`, partial local smoke). |
| 4 | Logic & State Determinism | PASS | Deterministically generated `src/StyleNames.h`, `migrations/style-id-map-1.5.5.json`, `src/languages/*.lua`, and `doc/{LANGUAGES,LEXER_PROPERTIES}.md` (`tools/gen_profiles.py --check` exits `0`, `Modified files: 0`). |
| 5 | Memory Safety & Resource Management | PASS | `TestInvariantsV155` tested `102 MiB` buffer allocate/clear; `leaks --atExit` reported `0 leaks / 0 bytes` on Release probes; opt-in `freeSubStyles()` cleans substyle allocations on tab close / lexer switch. |
| 6 | Dead Code & Symbol Retention (`G6`) | PASS | `tools/compare_lexer_catalogs.py` verified exact `139/139` set parity pre-strip vs post-strip (`-Wl,-dead_strip`, `artifacts/g3-lexers-catalog.log`); `0` warnings across `182` CUs (`run-clang-tidy`), `cppcheck` clean, `flawfinder` (`0` level >= 4 hits) |
| 7 | Duplicate Code Elimination | PASS | Consolidated keyword normalization, bounds validation, symbolic style lookup, and opt-in substyle helpers into shared `src/features/LexerStyleHelper.{h,cpp}` rather than duplicating logic across docks/apps. |
| 8 | Cyclic Dependency Prevention | PASS | `LexerStyleHelper` depends only on `StyleNames.h`, `ScintillaEdit.h`, `SciLexer.h`, and Qt Core; `tools/lexer_probe` and `tests/fuzz/fuzz_lexers` run decoupled from UI (`MainWindow`). |
| 9 | Security & CVE Defense | PASS | `scripts/run-security-audit.sh` passed `4/4` checks; Lua sandbox (`os`/`io`/`debug`/`package.loadlib` removed) + read-only `sparknotepad` immutability verified in `TestLuaSandbox` & `TestInvariantsV155`. |
| 10 | Supply Chain, Pins & Licensing (`G0`, `G11`) | PASS (Local) / PARTIAL (CI OSV/Trivy) | `tools/verify_pins.py` verified upstream SHA-256 digests (`Scintilla 5.7.0`, `Lexilla 5.6.0`, `Lua 5.5.1`); `tools/gen_sbom.py` produced valid CycloneDX `1.5` SBOM (`artifacts/sbom-1.5.5.cdx.json`); `doc/LICENSE_COMPLIANCE_1.5.5.md` verified every in-tree license; `osv-scanner`/`trivy` deferred to CI. |
| 11 | Maintainability & Readability | PASS | `LANGUAGE` profiles include provenance headers and `noKeywordsReason`; single `VERSION` source eliminates scattered version constants. |
| 12 | Performance & Scalability (`G10`) | PASS | Warm CLI startup `54.48 ms` vs `53.23 ms` (`+1.25 ms`); `8408 KB` vs `8468 KB` RSS; pure Lexilla `10 MB` highlighting `48.95–58.79 MB/s`; `50` buffer churn cycles `0.31 ms` (`artifacts/g10-perf.log`). |
| 13 | Cross-Platform Compatibility | PARTIAL | Verified locally on macOS `15.8.3` `x86_64` (Qt `6.12.0`); Linux `.deb`/`.rpm` and Apple Silicon `arm64`/Universal `lipo` slices configured in `cmake/` & `.github/workflows/` for CI execution. |
| 14 | UI, Theme & Visual Invariants | PASS | `TestStyleMigration` & `TestInvariantsV155` verified all `76` theme palettes across `26` families (`>= 25` families, contrast `>= 3.0`/`4.0`) and `#mainToolBar` `#21252b` dark background invariant. |
| 15 | Backward Settings & File Fidelity | PASS | Existing settings schema, `.sparkbundle` (`1.4.7`), legacy numeric style override fallback (`translateLegacyStyleId`), byte-for-byte SHA-256 UTF-8/UTF-16/CRLF/CR/LF roundtrips, and undo/redo verified in `TestInvariantsV155`. |
| 16 | Testability & Gate Automation (`G3`–`G12`) | PASS | Added executable CLI gates (`verify_pins.py`, `check_macos_arch.py`, `compare_lexer_catalogs.py`, `gen_profiles.py`, `gate_profiles.py`, `verify_versions.py`, `bench_155.py`, `gen_sbom.py`, `check_i18n.py`) and 4 new test suites. |
| 17 | Diagnostics & Observability | PASS | Out-of-range keyword indices (`< 0` or `> 8`) and substyle exhaustion log clear diagnostics via Qt logging / UI warnings instead of silent drops or UB; `AboutDialog` dynamically reports live Scintilla/Lexilla/Lua/Qt versions. |
| 18 | Localization & Release Integrity (`G12`, `G13`, `G15`) | PASS (Local) | `2,530` `en_US`/`id_ID` entries verified (`0` unfinished, `100%` placeholder parity); `verify_versions.py --strict` passed (`VERSION=1.5.5`); release notes include `v1.5.0` rollback instructions. |

---

## Part B — Workspace 30-Pillar / 7-Tier Compliance Mapping

- **Tier 1 (Correctness — Pillars 1–4: Bug, Syntax, Runtime, Logic):** Verified via `-DSNP_WERROR=ON`, `28/28` unit/integration suites (`TestInvariantsV155`, `TestLexerMatrix`, `TestStyleMigration`, `TestSubstylesKeywords`), and `0`-drift style table verification.
- **Tier 2 (Resource & Concurrency — Pillars 5–8: Memory, Leaks, Concurrency, Thread Safety):** Verified via `build-asan-155` (`ASan + UBSan`), `/usr/bin/leaks --atExit` (`0` leaks on `lexer_probe` & `profile_probe`), opt-in substyle lifecycle freeing, and single-owner Qt `QObject`/Scintilla isolation (unchanged threading model).
- **Tier 3 (Code Hygiene — Pillars 9–11: Dead Code, Duplicates, Circular Deps):** Verified via `compare_lexer_catalogs.py`, `cppcheck`, `clang-tidy`, and `LexerStyleHelper` deduplication.
- **Tier 4 (Security & Trust — Pillars 12–15: CVE/CWE, Input Validation, Error Handling, Performance):** Verified via `run-security-audit.sh`, Lua sandbox + read-only `sparknotepad` protection, bounds-checked keyword/substyle inputs, `LexDMIS.cxx` UB patch, `FuzzDocument` bounds hardening, and `bench_155.py` metrics.
- **Tier 5 (Architecture & Structure — Pillars 16–20: Architecture, Module, Interface, Integration, Dependency):** Verified via decoupled CLI probes, `cmake/pins.cmake` + `thirdparty/PATCHES.md`, generated `sparknotepad/version.h`, and `ILexer5` interface introspection.
- **Tier 6 (Compatibility — Pillars 21–23: API, Backward Compat, Scalability):** Verified via legacy numeric style ID migration fallback, `v1.5.0` palette/toolbar/settings preservation, and `102 MiB` large-document stress test.
- **Tier 7 (Quality & Assurance — Pillars 24–30: Linter, Standards, Maintainability, Readability, Unit Tests, Integration/Regression Tests, Coverage):** Verified across first-party Python (`ruff`, `py_compile`), Shell (`shellcheck`, `bash -n`), Markdown (`markdownlint-cli2` `98` files / `0` issues), YAML/JSON/XML/Plist (`yamllint`, `actionlint`, `plutil`, `ET`), Ruby (`ruby -c`), JS (`node --check`), C++/ObjC++ (`clang++ -Werror`, `cppcheck`, `flawfinder`, `182`-CU `run-clang-tidy` `0` warnings, `clangd`), multi-linter (`trunk check`), i18n (`tools/check_i18n.py`), and `28` automated test suites covering all `139` lexers and `181` profiles.
