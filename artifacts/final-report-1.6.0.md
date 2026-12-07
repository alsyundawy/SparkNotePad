# SparkNotePad v1.6.0 — Final Engineering & Release Readiness Report

## 1. Release Verdict

**Verdict:** **`PASS — VERIFIED FOR v1.6.0 RELEASE CANDIDATE (PRE-TAG REVIEW)`** (macOS `x86_64` Release, `-DSNP_USE_SIMDUTF=ON`, & `ASan+UBSan` suites, all engine/pin/catalog/i18n/security/linter gates verified locally; multi-OS CI runners including `freebsd-ci` 14.4 triggered on push to `main` / `1.6.0` with no premature release tag).

- **Core `v1.6.0` Scope (`SNP-160-01`..`SNP-160-07` + 38-Pillar Audit Fixes):** Completed multi-threaded `Find in Files` (`1 MiB` oversized-line cap + `cleanupWorker()` `wait()`, `SearchResultsDock` `deleteAll()`/`deleteEntry()` pointer guards) + optional runtime `ripgrep`, hybrid zero-bloat native spell checking (`NSSpellChecker` on macOS + runtime `QLibrary` Hunspell probing on Linux/FreeBSD, `QStringDecoder` malformed UTF-8 offset protection, `0600` newline-sanitized `spell_personal.dic`), removal of dead `QSimpleUpdater` and dead stubs (`MainWindow::checkForUpdatesFinished`, unused SciTE helpers in `LuaExtension.cpp`), opt-in minimal `simdutf` `v8.2.0` (`-DSNP_USE_SIMDUTF=ON`, default `OFF`), OpenSSL `PKCS5_PBKDF2_HMAC` + streaming HMAC + `std::memcpy` + RAII `OPENSSL_cleanse` / `EVP_CIPHER_CTX` ownership guards in `DeveloperToolsEngine`, `SparkTransferManager` ancestor canonicalization, `DeveloperToolsEngine` CSP headers, non-blocking async `PythonScriptEngine` (`python3.15` discovery, `QVersionNumber >= 3.13`, stderr+stdout output, honest failure propagation), bounded `Macro::replayTillEndOfFile()`, decoupled opt-in `LocalMcpServer` (explicit unauthorized HTTP status + socket disconnect cleanup) + `PreferencesDialog` `&Integrations` tab, visibility scoping on `lua`/`uchardet`, automated `freebsd-ci` (`vmactions/freebsd-vm` 14.4 + `IGNORE_OSVERSION=yes` + `git`), `CWE-415`, `UBSan` `vptr`, & `LexModula.cxx` `CWE-835` fixes, expanded `36`-suite test coverage (`257` tests), AppleClang/SDK `.vscode/*` & `generate_compilation_database.py` alignment, and single-source `1.6.0` docs/manifests/SBOM/i18n parity.
- **Preserved Invariants:** Zero regressions across `139` Lexilla `5.6.0` lexers, `181` audited Lua profiles, `Scintilla 5.7.0`, `Lua 5.5.1` (#1–#4), `76` WCAG themes / `69` toolbar icon packs, permanent `#21252b` dark `#mainToolBar`, `SPKENC01`/`NSPENC01`/`.sparkbundle` backward compatibility, and macOS `30–40 MB` DMG ceiling (`38,995,731 bytes`).

---

## 2. Reconciled Baseline vs Upgraded Stack

| Component                        | Baseline (`v1.5.5` + Addendum)                     | Upgraded (`v1.6.0`)                                                      |
| :------------------------------- | :------------------------------------------------- | :----------------------------------------------------------------------- |
| Application Version              | `1.5.5`                                            | `1.6.0` (single-source `VERSION`)                                        |
| Workspace Search                 | Inert `actionFindInFiles` hidden in `1.5.5`        | Full 4th tab + `FindInFilesEngine` + optional `$PATH` `rg`               |
| Spell Checking                   | None                                               | Hybrid viewport `NSSpellChecker` / runtime `QLibrary(hunspell)`          |
| Unused Updater Submodule         | Linked `QSimpleUpdater` (`0` callers)              | Removed completely (`ReleaseManager` native)                             |
| UTF-8 Fast-Path                  | Scalar scan                                        | Optional minimal `simdutf` `v8.2.0` (`-DSNP_USE_SIMDUTF=ON`, def `OFF`)  |
| Linux/FreeBSD KDF & Async        | Pure-Qt PBKDF2 loop, blocking `PythonScriptEngine` | OpenSSL `PKCS5_PBKDF2_HMAC`, streaming HMAC, async `PythonScriptTask`    |
| Local MCP Loopback               | Backend only (`0` UI callers)                      | Signal/slot decoupled + `PreferencesDialog` `&Integrations` (OFF def)    |
| Visibility & 3-OS CI             | Unscoped C libs; macOS + Linux CI only             | Hidden visibility on `lua`/`uchardet`; added `freebsd-ci` (`14.4`)       |
| Automated Unit/Integration Tests | `32` suites (`224` tests)                          | `36` suites (`257` tests, `100%` pass Release, `simdutf`, & `ASan+UBSan`) |
| Localization (`en_US`, `id_ID`)  | `2,536` active entries, `0` unfinished             | `2,589` active entries, `0` unfinished                                   |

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
| `ctest --output-on-failure` (Release)       | `PASS` | `1/1` (`SparkNotePadUnitTests`), `36` suites, `257` passed, `0` failed, `0` skipped                       |
| `flawfinder --quiet --minlevel=4`           | `PASS` | `0` hits at risk level >= 4 (`82,125` lines / `62,807` SLOC analyzed)                                     |
| `trunk check --all --no-fix --ci`           | `PASS` | `684` files checked (`cppcheck-qt`, `clang-format`, `ruff`, `shellcheck`, `actionlint`, etc.), `0` issues |
| `scripts/package-dmg.sh` (`v1.6.0` DMG)     | `PASS` | `38,995,731 bytes` (`37M`), `hdiutil verify` `VALID`, `backgroundImageAlias` + live launch `1.6.0` PASS   |

_Note on host environment limitations:_ Local `/usr/local/opt/llvm/bin/{clangd,clang++,clang-format,clang-tidy}` could not execute due to Homebrew `llvm` `libz3.5.4.dylib` ABI mismatch on `z3 5.5.0`; compiler and static checks relied on AppleClang `17.0.0` (`/usr/bin/clang++`) with `-DSNP_WERROR=ON`, `cppcheck-qt`, `flawfinder`, `trunk check` (with pinned `clang-format`), and AppleClang `ASan+UBSan` (`36` suites + `lexer_probe` + `profile_probe` passing cleanly) plus `-DSNP_USE_SIMDUTF=ON` verification. Live Linux `.deb`/`.rpm` and FreeBSD `14.4` VM (`build (freebsd-14.4)`) execute cleanly on GitHub Actions.

---

## 4. Artifact & Checksum Manifest (`v1.6.0`)

- `dist/SparkNotePad-v1.6.0-x64.dmg`: `45f46cac279d40d9701557315d97c17c6d40a2eb9568b029e2f1a616b54f3aee` (`38,995,731` bytes, `37M`)
- `build/install/SparkNotePad.app/Contents/MacOS/SparkNotePad`: `f217930a2e7e7a7f6180aed397226f2871b2e148161f03099e988e84ba7d1c9d` (`24,692,704` bytes)
- `artifacts/sbom-1.6.0.cdx.json`: `bbb8135218c5a63f616c08b56637006dd52588af61188fe281a1fd14f66f78eb` (`4,016` bytes, `10` components)
- `artifacts/SHA256SUMS-1.6.0`: `45f46cac279d40d9701557315d97c17c6d40a2eb9568b029e2f1a616b54f3aee  SparkNotePad-v1.6.0-x64.dmg`
