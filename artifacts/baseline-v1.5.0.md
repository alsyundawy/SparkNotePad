# SparkNotePad v1.5.0 Reproducible Baseline Snapshot

- **Captured:** 2026-12-06
- **Repository Root:** `/Users/alsyundawy/Downloads/GitHub/SparkNotePad`
- **Branch / Commit / Tag:** `main` / `7db4068752d8b726dcf282d389eaf4960ef91991` / `v1.5.0`
- **Host OS & Hardware:** macOS `15.8.3` (Build `24H241`), `x86_64`, `8` CPUs, `32 GiB` RAM
- **Toolchain:** `CMake 4.5.1` (Unix Makefiles, `-j4` max), `LLVM Clang 23.1.6` (`/usr/local/opt/llvm/bin/clang++`), `Qt 6.12.0` (`/Users/alsyundawy/Qt/6.12.0/macos`), `Python 3.14.10` / `3.15.2`
- **Vendored Baseline Dependencies:**
  - Scintilla: `5.6.9` (`thirdparty/scintilla/version.txt` = `569`)
  - Lexilla: `5.5.5` (`thirdparty/lexilla/version.txt` = `555`, 125 `Lex*.cxx`, 140 `LexerModule`s)
  - Lua: `5.5.1` (`thirdparty/lua/src/lua.h`, upstream patches #1–#4)
  - Language profiles: `129` Lua definitions in `src/languages/*.lua`
  - Theme palettes: `75` variants (`25` families) in `src/features/ThemePaletteData.h`
  - Toolbar icon packs: `69` packs in `src/icons/packs/` (LOCKED)

## Baseline Build & Test Verification (`build-baseline-150/`)

- **Configure & Build:** `cmake -S . -B build-baseline-150 -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTS=ON && cmake --build build-baseline-150 -j4 --target SparkNotePad SparkNotePadTests` -> **EXIT 0**
- **Binary Version Check:** `./build-baseline-150/src/SparkNotePad.app/Contents/MacOS/SparkNotePad --version` -> `SparkNotePad 1.5.0`
- **CTest Result:** `ctest --test-dir build-baseline-150 --output-on-failure` -> **1/1 (`SparkNotePadUnitTests`, all 24 QTest suites) PASSED in 6.31 s** (`exit 0`)
