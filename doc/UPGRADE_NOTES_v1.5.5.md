# SparkNotePad 1.5.5 Upgrade Notes & Upstream Compatibility Verification

- **Planning & Verification Date:** 2026-12-06
- **Baseline Release:** SparkNotePad `v1.5.0` (commit `7db4068`, Scintilla `5.6.9`, Lexilla `5.5.5`, Lua `5.5.1`)
- **Target Release:** SparkNotePad `1.5.5` (Scintilla `5.7.0`, Lexilla `5.6.0`, Lua `5.5.1`)

## 1. Upstream Release & Pairing Verification (G0)

| Component     | Version | Release Date | Archive & Verified SHA-256                                                                                         | Compiler & Platform Baseline                                                                           |
| ------------- | ------- | ------------ | ------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------ |
| **Scintilla** | `5.7.0` | 2026-12-04   | `https://www.scintilla.org/scintilla570.tgz`<br>`cc9a20bb7ce9fdd8f4ef32a7ba69fa252fcab47f80a149acaa4f5dd597ea1d01` | C++20 required; upstream Cocoa notes macOS 12+ (`qt/ScintillaEditBase` updated to `CONFIG += c++20`)   |
| **Lexilla**   | `5.6.0` | 2026-12-04   | `https://www.scintilla.org/lexilla560.tgz`<br>`25a093ead6b57eb0babbc0b6726e2b6919b1449441a86c476184ee1d24ecd730`   | C++20 required; 125 `Lex*.cxx` files exposing 140 `LexerModule` entries                                |
| **Lua**       | `5.5.1` | 2026-07-24   | `https://www.lua.org/ftp/lua-5.5.1.tar.gz`<br>`1c4b4068d67061f2a2231ad2b5422e77acea1487ea9890f6320af614f4373dce`   | Already vendored in `thirdparty/lua` with official upstream bugfix patches #1–#4 (`lua.org/bugs.html`) |

## 2. ABI & Header Compatibility Verification (`ILexer5` / `SciLexer.h`)

Direct diffs between `v1.5.0` (`Scintilla 5.6.9` / `Lexilla 5.5.5`) and `1.5.5` (`Scintilla 5.7.0` / `Lexilla 5.6.0`) confirm:

- `ILexer.h`, `Scintilla.h`, `Scintilla.iface`, `ScintillaTypes.h`, `ScintillaCall.h`, `Lexilla.h`, and `SciLexer.h` have **zero ABI or breaking constant diffs**.
- `ILexer5` exposes `GetName()`, `GetIdentifier()`, and `PropertyGet()`, inheriting `ILexer4` (`PropertyNames()`, `PropertyType()`, `DescribeProperty()`, `PropertySet()`, `DescribeWordListSets()`, `WordListSet()`, `AllocateSubStyles()`, `SubStylesStart()`, `SubStylesLength()`, `StyleFromSubStyle()`, `PrimaryStyleFromStyle()`, `FreeSubStyles()`, `SetIdentifiers()`, `GetSubStyleBases()`, `NamedStyles()`, `NameOfStyle()`, `TagsOfStyle()`, `DescriptionOfStyle()`).
- `KEYWORDSET_MAX` remains `8` (valid keyword-set indices `0..8`, 9 sets total).
- Upstream `qt/ScintillaEditBase/ScintillaEditBase.pro` and `qt/ScintillaEdit/ScintillaEdit.pro` preserve the exact same source/header lists, adding `<compare>` and `CONFIG += c++20` (`ScintillaDocument.cpp`, `ScintillaQt.h`), matching SparkNotePad's existing C++20 CMake build.

## 3. Notable Upstream Behavioral Fixes & Intentional Changes (Class B)

- **Scintilla 5.7.0:** Fixes macOS 27 scroll crash before file start, paste into virtual space in `SC_MULTIPASTE_EACH` mode (Notepad++ #18606), extraneous background drawing for hidden escape sequences (#18638), and sub-pixel indicator drawing artifacts.
- **Lexilla 5.6.0:** Replaces `<ctype.h>` calls with safe `CharacterSet.h` helpers (`IsPunctuation`, `IsControl`, `IsASCII`); adds `lexer.cpp.digit.separator` option for Go/C++-family numeric literals; improves R lexer hexadecimal floats, non-ASCII/`.identifier` tokens, and `SCE_R_IDENTIFIER` substyle support.
- **Lua 5.5.1 Bug Review (`lua.org/bugs.html` #5–#10):** Bugs #5–#6 involve emergency GC weak-table resizing and `coroutine.close` inside `__gc`; #7 involves `debug.getinfo` (stripped in SparkNotePad's sandbox); #8–#10 involve OOM error formatting and deep vararg stack overflow. None expose sandbox bypass vectors; recorded for awareness in `G11`.

## 4. Platform Minimum Policy (`[TRACKED-T3]`)

- SparkNotePad embeds Scintilla via its **Qt port** (`thirdparty/scintilla/qt/ScintillaEditBase`), not `scintilla/cocoa/`.
- Upstream Scintilla 5.7.0 notes `Cocoa now requires macOS 12 or later`. On Apple Silicon (`arm64`), SparkNotePad CI already enforces macOS `12.0+` (`Qt 6.2/6.5`) and `14.0+` (`Qt 6.10–6.12`). On canonical macOS `x86_64` (`Qt 6.5`), `11.0` / `12.0` aligns with Qt's supported deployment policy; local host build targets macOS `15.8.3` with Qt `6.12.0` (`>= 13.0`).
