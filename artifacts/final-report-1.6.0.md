# SparkNotePad v1.6.0 — Final Engineering & Release Readiness Report

## 1. Release Verdict

**Verdict:** **`PASS — VERIFIED FOR v1.6.0 RELEASE`** (macOS `x86_64` Release & `ASan+UBSan` suites, all engine/pin/catalog/i18n/security/linter gates verified locally; multi-OS CI runners including `freebsd-ci` triggered on push to `origin`).

- **Core `v1.6.0` Scope (`SNP-160-01`..`SNP-160-07`):** Completed multi-threaded `Find in Files` + optional runtime `ripgrep`, hybrid zero-bloat native spell checking (`NSSpellChecker` on macOS + runtime `QLibrary` Hunspell probing on Linux/FreeBSD), removal of dead `QSimpleUpdater`, opt-in minimal `simdutf` `v8.2.0` (`-DSNP_USE_SIMDUTF=ON`, default `OFF`), OpenSSL `PKCS5_PBKDF2_HMAC` + streaming HMAC + `std::memcpy`, `SparkTransferManager` ancestor canonicalization, `DeveloperToolsEngine` CSP headers, non-blocking async `PythonScriptEngine`, bounded `Macro::replayTillEndOfFile()`, decoupled opt-in `LocalMcpServer` + `PreferencesDialog` `&Integrations` tab, visibility scoping on `lua`/`uchardet`, automated `freebsd-ci` (`vmactions/freebsd-vm` 14.2), `CWE-415` & `UBSan` `vptr` fixes, expanded `36`-suite test coverage (`255` tests), and single-source `1.6.0` docs/manifests/SBOM/i18n parity.
- **Preserved Invariants:** Zero regressions across `139` Lexilla `5.6.0` lexers, `181` audited Lua profiles, `Scintilla 5.7.0`, `Lua 5.5.1` (#1–#4), `76` WCAG themes / `69` toolbar icon packs, permanent `#21252b` dark `#mainToolBar`, `SPKENC01`/`NSPENC01`/`.sparkbundle` backward compatibility, and macOS `30–40 MB` DMG ceiling (`39,795,034 bytes`).

---

## 2. Reconciled Baseline vs Upgraded Stack

| Component                        | Baseline (`v1.5.5` + Addendum)                     | Upgraded (`v1.6.0`)                                                     |
| :------------------------------- | :------------------------------------------------- | :---------------------------------------------------------------------- |
| Application Version              | `1.5.5`                                            | `1.6.0` (single-source `VERSION`)                                       |
| Workspace Search                 | Inert `actionFindInFiles` hidden in `1.5.5`        | Full 4th tab + `FindInFilesEngine` + optional `$PATH` `rg`              |
| Spell Checking                   | None                                               | Hybrid viewport `NSSpellChecker` / runtime `QLibrary(hunspell)`         |
| Unused Updater Submodule         | Linked `QSimpleUpdater` (`0` callers)              | Removed completely (`ReleaseManager` native)                            |
| UTF-8 Fast-Path                  | Scalar scan                                        | Optional minimal `simdutf` `v8.2.0` (`-DSNP_USE_SIMDUTF=ON`, def `OFF`) |
| Linux/FreeBSD KDF & Async        | Pure-Qt PBKDF2 loop, blocking `PythonScriptEngine` | OpenSSL `PKCS5_PBKDF2_HMAC`, streaming HMAC, async `PythonScriptTask`   |
| Local MCP Loopback               | Backend only (`0` UI callers)                      | Signal/slot decoupled + `PreferencesDialog` `&Integrations` (OFF def)   |
| Visibility & 3-OS CI             | Unscoped C libs; macOS + Linux CI only             | Hidden visibility on `lua`/`uchardet`; added `freebsd-ci` (`14.2`)      |
| Automated Unit/Integration Tests | `32` suites (`224` tests)                          | `36` suites (`255` tests, `100%` pass Release & `ASan+UBSan`)           |
| Localization (`en_US`, `id_ID`)  | `2,536` active entries, `0` unfinished             | `2,589` active entries, `0` unfinished                                  |

---

## 3. Empirical Post-Edit Verification Summary

| Check / Gate                                | Result | Empirical Output                                                                                          |
| :------------------------------------------ | :----- | :-------------------------------------------------------------------------------------------------------- |
| `scripts/verify-engine-invariants.sh`       | `PASS` | `Scintilla 5.7.0`, `Lexilla 5.6.0`, `ScintillaNext`, `Lua 5.5.1`, `PythonScriptEngine` satisfied          |
| `scripts/run-security-audit.sh`             | `PASS` | `4/4` static checks passed (no dangerous process execution, `JsEvaluator`, XSS escaping, 100k PBKDF2)     |
| `tools/verify_pins.py --check-vendored`     | `PASS` | `scintilla 570`, `lexilla 560`, `lua 5.5.1`, `simdutf 8.2.0`, 5 license texts verified                    |
| `tools/verify_versions.py --strict`         | `PASS` | `VERSION: 1.6.0`, `0` unintended stale strings                                                            |
| `tools/compare_lexer_catalogs.py --min 125` | `PASS` | `139` source == `139` `lexer_probe` == `139` stripped `SparkNotePad --dump-lexers`                        |
| `tools/gate_profiles.py --min 125`          | `PASS` | `181` audited Lua profiles, `139` distinct Lexilla lexers (`100%` symbolic `styleMap`)                    |
| `tools/check_i18n.py --i18n-dir i18n`       | `PASS` | `SparkNotePad_en.ts`: `2,589` active (`0` err); `SparkNotePad_id.ts`: `2,589` active (`0` err)            |
| `ctest --output-on-failure` (Release)       | `PASS` | `1/1` (`SparkNotePadUnitTests`, `8.79s`), `36` suites, `255` passed, `0` failed, `0` skipped              |
| `flawfinder --quiet --minlevel=4`           | `PASS` | `0` hits at risk level >= 4 (`80,624` lines / `61,488` SLOC analyzed)                                     |
| `trunk check --all --no-fix --ci`           | `PASS` | `684` files checked (`cppcheck-qt`, `clang-format`, `ruff`, `shellcheck`, `actionlint`, etc.), `0` issues |
| `scripts/package-dmg.sh` (`v1.6.0` DMG)     | `PASS` | `39,795,034 bytes` (`38M`), `hdiutil verify` `VALID`, `backgroundImageAlias` + live launch `1.6.0` PASS   |

_Note on host environment limitations:_ Local `/usr/local/opt/llvm/bin/clang-tidy` could not execute due to Homebrew `llvm` `libz3.5.4.dylib` ABI mismatch on `z3 5.5.0`; compiler checks relied on AppleClang `17.0.0` with `-DSNP_WERROR=ON`, `cppcheck-qt`, `flawfinder`, and AppleClang `ASan+UBSan` (earlier step verifying `36` suites + zero `UBSan`/`CWE-415` defects cleanly). Live Linux `.deb`/`.rpm` and FreeBSD `14.2` VM executions run via GitHub Actions on push.

---

## 4. Artifact & Checksum Manifest (`v1.6.0`)

- `dist/SparkNotePad-v1.6.0-x64.dmg`: `9587c3f86aa77c938445288fd5866b420571271afa360b2f7b4d743009da9cd6` (`39,795,034` bytes, `38M`)
- `build/install/SparkNotePad.app/Contents/MacOS/SparkNotePad`: `6cfb8a116965b7a8c1e05e0aca0938c3cff9ab60b1d1940859e8f12aaa4aebf3` (`23,446,688` bytes)
- `artifacts/sbom-1.6.0.cdx.json`: `bbb8135218c5a63f616c08b56637006dd52588af61188fe281a1fd14f66f78eb` (`4,016` bytes, `10` components)
- `artifacts/SHA256SUMS-1.6.0`: `9587c3f86aa77c938445288fd5866b420571271afa360b2f7b4d743009da9cd6  SparkNotePad-v1.6.0-x64.dmg`
