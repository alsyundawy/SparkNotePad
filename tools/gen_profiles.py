#!/usr/bin/env python3
"""Deterministic SparkNotePad Lua language profile synchronizer, enricher, and doc generator."""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any

LEXER_LINE_RE = re.compile(r'^(L\.lexer\s*=\s*)"([^"]+)"', re.MULTILINE)
METADATA_BLOCK_RE = re.compile(
    r"\n*-- BEGIN SPARKNOTEPAD METADATA.*?-- END SPARKNOTEPAD METADATA\n*",
    re.DOTALL,
)
RETURN_L_RE = re.compile(r"\n+return\s+L\s*$")
SCE_RE = re.compile(r"\b(SCE_[A-Z0-9_]+)\b")
MODULE_REF_RE = re.compile(
    r'LexerModule\s+(lm\w+)\s*\(\s*(\w+)\s*,\s*[^,]+,\s*"([^"]+)"',
    re.DOTALL,
)

# Fixes for existing src/languages/*.lua where L.lexer did not match a real Lexilla 5.6.0 name.
BROKEN_LEXER_FIXES: dict[str, str] = {
    "asp": "hypertext",
    "autoit": "au3",
    "baanc": "baan",
    "bibtex": "bib",
    "cobol": "COBOL",
    "crontab": "nncrontab",
    "fortran77": "f77",
    "groovy": "cpp",
    "hex": "ihex",
    "nfo": "null",
    "objc": "cpp",
    "postscript": "ps",
    "racket": "lisp",
    "rc": "cpp",
    "scheme": "lisp",
    "swift": "cpp",
}

# Explicit alias flags for profiles sharing a Lexilla lexer with another primary profile.
EXPLICIT_ALIASES: set[str] = {
    "asp",
    "bicep",
    "c",
    "clojure",
    "cs",
    "docker",
    "elixir",
    "glsl",
    "graphql",
    "groovy",
    "haxe",
    "hex",
    "hlsl",
    "ini",
    "java",
    "javascript",
    "json5",
    "kotlin",
    "mermaid",
    "mojo",
    "nfo",
    "objc",
    "ocaml",
    "php",
    "protobuf",
    "racket",
    "rc",
    "scheme",
    "scss",
    "solidity",
    "swift",
    "systemverilog",
    "terraform",
    "typescript",
    "wat",
    "cangjie",
    "crystal",
    "llvm",
}

# New profile specs for Lexilla 5.6.0 lexers missing from src/languages/*.lua:
# lexer_name -> (file_stem, display_name, extensions, mime_types, line_comment, clean_room_keywords_or_None)
MISSING_LEXER_SPECS: dict[
    str, tuple[str, str, list[str], list[str], str, dict[int, str] | None]
] = {
    "DMAP": (
        "dmap",
        "DMAP (MSC Nastran)",
        ["dmap"],
        ["text/x-dmap"],
        "$ ",
        {0: "ALTER COMPILE DMAP DO ELSE ENDIF ENDDO IF RETURN SUBDMAP TYPE"},
    ),
    "DMIS": (
        "dmis",
        "DMIS",
        ["dmi", "dmis"],
        ["text/x-dmis"],
        "$$ ",
        {0: "DMISMD ENDFIL FEAT MODE OUTSET UNITS DECALL"},
    ),
    "PL/M": (
        "plm",
        "PL/M",
        ["plm"],
        ["text/x-plm"],
        "/* ",
        {0: "DECLARE DO ELSE END GOTO IF PROCEDURE RETURN THEN WHILE BYTE ADDRESS"},
    ),
    "SML": (
        "sml",
        "Standard ML",
        ["sig", "fun", "mlb"],
        ["text/x-sml"],
        "(* ",
        {
            0: "abstype and andalso as case datatype do else end exception fn fun handle if in infix infixr let local nonfix of op open orelse raise rec sharing sig signature struct structure then type val where while with withtype"
        },
    ),
    "TACL": (
        "tacl",
        "TACL",
        ["tacl"],
        ["text/x-tacl"],
        "== ",
        {0: "?SECTION ?TACL #FRAME #UNFRAME #IF #ELSE #LOOP #OUTPUT #SET #DEF"},
    ),
    "TAL": (
        "tal",
        "TAL (Transaction Application Language)",
        ["tal"],
        ["text/x-tal"],
        "! ",
        {
            0: "BEGIN CALL DO ELSE END FOR IF INT LITERAL PROC RETURN STRING STRUCT WHILE"
        },
    ),
    "a68k": (
        "a68k",
        "Motorola 68k Assembly",
        ["s68", "a68"],
        ["text/x-68k-asm"],
        "; ",
        {
            0: "MOVE MOVEQ LEA ADD SUB CMP BRA BNE BEQ BSR RTS JSR JMP NOP EQU DC DS ORG SECTION"
        },
    ),
    "abl": (
        "abl",
        "OpenEdge ABL (Progress)",
        ["abl", "cls", "w"],
        ["text/x-abl"],
        "// ",
        None,
    ),
    "apdl": (
        "apdl",
        "ANSYS APDL",
        ["apdl", "cdb"],
        ["text/x-apdl"],
        "! ",
        {0: "/PREP7 /SOLU /POST1 /EXIT *DO *ENDDO *IF *ELSE *ENDIF *SET *GET FINISH"},
    ),
    "as": (
        "angelscript_asm",
        "AS / GNU Assembler",
        ["s86"],
        ["text/x-gas"],
        "# ",
        {
            0: ".text .data .bss .globl .section .align .byte .word .long .quad mov add sub jmp call ret"
        },
    ),
    "asy": (
        "asymptote",
        "Asymptote",
        ["asy"],
        ["text/x-asymptote"],
        "// ",
        {
            0: "import include real int pair triple path pen draw fill label shipout struct for if else return"
        },
    ),
    "ave": ("ave", "Avenue (ArcView)", ["ave"], ["text/x-avenue"], "' ", None),
    "bullant": (
        "bullant",
        "Bullant",
        ["ant"],
        ["text/x-bullant"],
        "// ",
        {0: "method class function if else while for return true false null"},
    ),
    "cil": (
        "cil",
        "Common Intermediate Language (CIL)",
        ["il"],
        ["text/x-cil"],
        "// ",
        {
            0: ".assembly .class .method .entrypoint .locals .maxstack ldstr call ret br brtrue brfalse"
        },
    ),
    "clarion": (
        "clarion",
        "Clarion",
        ["clw", "cla"],
        ["text/x-clarion"],
        "! ",
        {
            0: "PROGRAM MAP CODE DATA PROCEDURE FUNCTION MODULE END IF ELSIF ELSE LOOP WHILE CASE OF RETURN"
        },
    ),
    "clarionnocase": (
        "clarionnocase",
        "Clarion (Case-Insensitive)",
        ["clwnocase"],
        ["text/x-clarion"],
        "! ",
        {
            0: "PROGRAM MAP CODE DATA PROCEDURE FUNCTION MODULE END IF ELSIF ELSE LOOP WHILE CASE OF RETURN"
        },
    ),
    "cppnocase": (
        "cppnocase",
        "C/C++ (Case-Insensitive)",
        ["cppnocase"],
        ["text/x-c++src"],
        "// ",
        {
            0: "alignof auto bool break case catch char class const constexpr continue default delete do double else enum explicit extern false float for friend goto if inline int long namespace new noexcept nullptr operator private protected public register return short signed sizeof static struct switch template this throw true try typedef typename union unsigned using virtual void volatile while"
        },
    ),
    "dataflex": (
        "dataflex",
        "DataFlex",
        ["df", "vw", "dg"],
        ["text/x-dataflex"],
        "// ",
        {
            0: "Use Class Object Procedure Function Property Begin End If Else Repeat Loop While For Send Get Set"
        },
    ),
    "ecl": (
        "ecl",
        "ECL (Enterprise Control Language)",
        ["ecl"],
        ["text/x-ecl"],
        "// ",
        {
            0: "IMPORT EXPORT MODULE RECORD DATASET TRANSFORM PROJECT JOIN SORT DEDUP OUTPUT FUNCTION MACRO"
        },
    ),
    "edifact": (
        "edifact",
        "EDIFACT",
        ["edi", "edifact"],
        ["application/edifact"],
        "",
        None,
    ),
    "eiffelkw": (
        "eiffelkw",
        "Eiffel (Keywords Mode)",
        ["eiffelkw"],
        ["text/x-eiffel"],
        "-- ",
        {
            0: "across agent alias all and as assign attribute check class convert create creation current debug deferred do else elseif end ensure expanded export external false feature from frozen if implies indexing inherit inspect invariant is like local loop not note obsolete old once or require rescue result retry select separate then true undefine until variant void when xor"
        },
    ),
    "errorlist": (
        "errorlist",
        "Compiler Error List",
        ["errlist", "buildlog"],
        ["text/x-errorlist"],
        "",
        None,
    ),
    "escseq": (
        "escseq",
        "ANSI Escape Sequences",
        ["ansi", "esc"],
        ["text/x-ansi"],
        "",
        None,
    ),
    "fcST": (
        "fcst",
        "IEC 61131-3 Structured Text",
        ["st", "iecst"],
        ["text/x-iecst"],
        "// ",
        {
            0: "PROGRAM FUNCTION FUNCTION_BLOCK VAR VAR_INPUT VAR_OUTPUT END_VAR BEGIN END_PROGRAM IF THEN ELSIF ELSE END_IF CASE OF END_CASE FOR TO BY DO END_FOR WHILE END_WHILE REPEAT UNTIL END_REPEAT RETURN"
        },
    ),
    "flagship": (
        "flagship",
        "FlagShip / Clipper",
        ["prg", "ch"],
        ["text/x-xbase"],
        "// ",
        {
            0: "FUNCTION PROCEDURE RETURN LOCAL STATIC PRIVATE PUBLIC IF ELSE ENDIF DO WHILE ENDDO FOR NEXT CASE OTHERWISE ENDCASE"
        },
    ),
    "gap": (
        "gap",
        "GAP",
        ["gap", "g", "gd"],
        ["text/x-gap"],
        "# ",
        {
            0: "and do elif else end fi for function if in local mod not od or rec repeat return then until while true false"
        },
    ),
    "hollywood": (
        "hollywood",
        "Hollywood",
        ["hws"],
        ["text/x-hollywood"],
        "; ",
        {
            0: "Function EndFunction Local Global Const If ElseIf Else EndIf For Next While Wend Repeat Until Switch Case Default EndSwitch Return"
        },
    ),
    "indent": (
        "indent",
        "Indentation Folding Text",
        ["indent"],
        ["text/plain"],
        "",
        None,
    ),
    "kvirc": (
        "kvirc",
        "KVIrc Script",
        ["kvs"],
        ["text/x-kvirc"],
        "# ",
        {
            0: "alias class def else for foreach function global if local return switch case break while echo"
        },
    ),
    "literatehaskell": (
        "literatehaskell",
        "Literate Haskell",
        ["lhs"],
        ["text/x-literate-haskell"],
        "-- ",
        {
            0: "case class data default deriving do else forall if import in infix infixl infixr instance let module newtype of then type where"
        },
    ),
    "lot": ("lot", "LOT (Load Output Table)", ["lot"], ["text/plain"], "", None),
    "lout": (
        "lout",
        "Lout Document Formatter",
        ["lout", "lt"],
        ["text/x-lout"],
        "# ",
        {
            0: "@SysInclude @Include @Document @Text @Begin @End @Section @SubSection @PP @Display"
        },
    ),
    "magiksf": (
        "magiksf",
        "Magik",
        ["magik"],
        ["text/x-magik"],
        "# ",
        {
            0: "_package _pragma _method _endmethod _proc _endproc _if _elif _else _endif _loop _endloop _for _over _local _global _return _self _true _false _unset"
        },
    ),
    "maxima": ("maxima", "Maxima", ["mac", "wxm"], ["text/x-maxima"], "/* ", None),
    "metapost": (
        "metapost",
        "MetaPost",
        ["mp", "mpost"],
        ["text/x-metapost"],
        "% ",
        {
            0: "beginfig endfig def vardef enddef for endfor if else fi draw fill pickup pen pencircle path pair numeric picture transform"
        },
    ),
    "mssql": (
        "mssql",
        "Microsoft SQL Server (T-SQL)",
        ["tsql"],
        ["application/x-mssql"],
        "-- ",
        None,
    ),
    "mysql": ("mysql", "MySQL SQL", ["mysql"], ["application/x-mysql"], "-- ", None),
    "nim": (
        "nim",
        "Nim (Lexilla Native)",
        ["nims", "nimble"],
        ["text/x-nim"],
        "# ",
        None,
    ),
    "octave": (
        "octave",
        "GNU Octave",
        ["oct"],
        ["text/x-octave"],
        "# ",
        {
            0: "break case catch classdef continue do else elseif end endfor endfunction endif endswitch endwhile for function global if otherwise persistent return switch try until while"
        },
    ),
    "opal": (
        "opal",
        "Opal",
        ["sign", "impl"],
        ["text/x-opal"],
        "-- ",
        {
            0: "SIGNATURE IMPLEMENTATION IMPORT ONLY COMPLETELY DEF FUN DATA TYPE LAW LET IN IF THEN ELSE FI"
        },
    ),
    "phpscript": (
        "phpscript",
        "PHP Script (Pure)",
        ["phpscript"],
        ["application/x-httpd-php-source"],
        "// ",
        {
            0: "abstract and array as break callable case catch class clone const continue declare default do echo else elseif empty enddeclare endfor endforeach endif endswitch endwhile eval exit extends final finally fn for foreach function global goto if implements include include_once instanceof insteadof interface isset list match namespace new or print private protected public readonly require require_once return static switch throw trait try unset use var while xor yield"
        },
    ),
    "powerbasic": (
        "powerbasic",
        "PowerBASIC",
        ["bas", "pb"],
        ["text/x-powerbasic"],
        "' ",
        {
            0: "FUNCTION SUB END IF THEN ELSE ELSEIF FOR NEXT DO LOOP WHILE WEND SELECT CASE AS INTEGER LONG SINGLE DOUBLE STRING LOCAL GLOBAL DIM STATIC"
        },
    ),
    "powerpro": (
        "powerpro",
        "PowerPro Script",
        ["powerpro"],
        ["text/x-powerpro"],
        "; ",
        {
            0: "if else endif for endfor local static global function quit wait do win exec"
        },
    ),
    "sas": (
        "sas",
        "SAS",
        ["sas"],
        ["text/x-sas"],
        "* ",
        {
            0: "DATA PROC RUN QUIT SET MERGE BY WHERE IF THEN ELSE DO END OUTPUT SORT PRINT MEANS FREQ SQL CREATE SELECT FROM GROUP ORDER"
        },
    ),
    "scriptol": ("scriptol", "Scriptol", ["sol4"], ["text/x-scriptol"], "// ", None),
    "sinex": (
        "sinex",
        "SINEX (Solution Independent Exchange)",
        ["snx"],
        ["text/x-sinex"],
        "* ",
        {
            0: "+FILE/REFERENCE -FILE/REFERENCE +SOLUTION/EPOCHS -SOLUTION/EPOCHS %ENDSNX"
        },
    ),
    "sorcins": (
        "sorcins",
        "Sorcus",
        ["sorc"],
        ["text/x-sorcus"],
        "; ",
        {0: "PROGRAM END DEF SET CALL GOTO IF ELSE RETURN"},
    ),
    "specman": (
        "specman",
        "Specman e",
        ["e_specman"],
        ["text/x-specman"],
        "-- ",
        {
            0: "struct unit extend keep cover when event expect assume on for each in do if else return var type"
        },
    ),
    "tads3": (
        "tads3",
        "TADS 3",
        ["t3", "tads"],
        ["text/x-tads3"],
        "// ",
        {
            0: "class object function method local self inherited return if else for foreach while switch case default break continue try catch throw"
        },
    ),
    "tcmd": (
        "tcmd",
        "Take Command Batch (BTM)",
        ["btm"],
        ["text/x-tcmd"],
        "rem ",
        None,
    ),
    "vbscript": (
        "vbscript",
        "VBScript",
        ["vbe", "wsf", "wsc"],
        ["text/vbscript"],
        "' ",
        {
            0: "Call Class Const Dim Do Loop Else ElseIf End Erase Error Execute Exit Explicit For Each Next Function If Then On Option Private Property Public Randomize ReDim Rem Resume Select Case Set Sub Wend While With True False Nothing Null Empty"
        },
    ),
    "x12": ("x12", "ANSI X12 EDI", ["x12", "edi835"], ["application/x-x12"], "", None),
}

# Canonical lexers whose primary extensions are intentionally shared or documented without keywords.
NO_KEYWORDS_REASONS: dict[str, str] = {
    "abaqus": "Abaqus input deck uses card/star section syntax without fixed keyword table in this profile.",
    "ave": "Lexilla ave lexer exposes 0 wordListSets.",
    "diff": "Unified diff format has no reserved keyword sets (0 wordListSets).",
    "edifact": "EDI syntax uses segment tags rather than word lists (0 wordListSets).",
    "errorlist": "Compiler output parser uses pattern rules (0 wordListSets).",
    "escseq": "ANSI escape sequence parser uses control codes (0 wordListSets).",
    "indent": "Indentation-only folding lexer uses 0 wordListSets.",
    "ihex": "Intel HEX record format has no keyword sets (0 wordListSets).",
    "ini": "INI format uses key/section delimiters via props lexer (0 wordListSets).",
    "latex": "LaTeX uses backslash commands tokenized dynamically without fixed word lists (0 wordListSets).",
    "lot": "Load output table lexer defines 0 wordListSets.",
    "makefile": "Makefile uses targets and variables without mandatory fixed keyword set in this profile.",
    "markdown": "Markdown syntax is delimiter-driven (0 wordListSets).",
    "maxima": "Maxima lexer in Lexilla defines 0 wordListSets.",
    "nfo": "Plain DOS ASCII art uses null lexer (0 wordListSets).",
    "props": "Properties format uses key=value pairs (0 wordListSets).",
    "registry": "Windows Registry format uses section/key syntax (0 wordListSets).",
    "scriptol": "Lexilla scriptol lexer defines 0 wordListSets.",
    "srec": "Motorola S-Record format uses checksum record prefixes (0 wordListSets).",
    "tehex": "Tektronix extended HEX format uses record prefixes (0 wordListSets).",
    "tex": "TeX commands are parsed by prefix without fixed keyword set in this profile.",
    "text": "Plain text uses null lexer (0 wordListSets).",
    "txt2tags": "txt2tags markup is delimiter-driven (0 wordListSets).",
    "x12": "ANSI X12 EDI segments are tag-delimited (0 wordListSets).",
    "xml": "XML relies on tag/attribute structure without fixed keywords in this profile.",
}


def lua_quote(val: str) -> str:
    """Safely encode a Python string as a single-line Lua double-quoted literal."""
    escaped = (
        val.replace("\\", "\\\\")
        .replace('"', '\\"')
        .replace("\n", "\\n")
        .replace("\r", "\\r")
        .replace("\t", "\\t")
    )
    return f'"{escaped}"'


def extract_lexer_cxx_info(repo_root: Path) -> dict[str, tuple[str, list[str]]]:
    """Map lexerName -> (relative cxx path, sorted SCE_* constants referenced in cxx)."""
    result: dict[str, tuple[str, list[str]]] = {}
    for cxx in sorted(
        (repo_root / "thirdparty" / "lexilla" / "lexers").glob("Lex*.cxx")
    ):
        text = cxx.read_text(encoding="utf-8", errors="ignore")
        sces = sorted(set(SCE_RE.findall(text)))
        rel = str(cxx.relative_to(repo_root))
        for match in MODULE_REF_RE.finditer(text):
            result[match.group(3)] = (rel, sces)
    return result


def extract_scite_keywords(repo_root: Path) -> dict[str, dict[int, str]]:
    """Extract keyword sets from pinned Lexilla test/examples/*/SciTE.properties."""
    out: dict[str, dict[int, str]] = {}
    examples_dir = repo_root / "thirdparty" / "lexilla" / "test" / "examples"
    for d in sorted(examples_dir.iterdir()):
        prop = d / "SciTE.properties"
        if not prop.is_file():
            continue
        text = prop.read_text(encoding="utf-8", errors="ignore")
        kws: dict[int, str] = {}
        for line in text.splitlines():
            km = re.match(r"^keywords(\d*)\.[^=]+=(.*)$", line.strip())
            if km and km.group(2).strip():
                idx = 0 if km.group(1) == "" else int(km.group(1)) - 1
                if 0 <= idx <= 8:
                    prev = kws.get(idx, "")
                    kws[idx] = (prev + " " + km.group(2).strip()).strip()
        if kws:
            out[d.name] = kws
            if d.name == "progress":
                out["abl"] = kws
    return out


def build_style_map_for_lexer(
    lexer_name: str,
    manifest_entry: dict[str, object],
    cxx_sces: list[str],
    all_symbols: dict[str, int],
) -> dict[str, int]:
    """Build deterministic symbolic SCE_* -> numeric ID styleMap for a lexer."""
    style_map: dict[str, int] = {}
    valid_cxx_sces = [s for s in cxx_sces if s in all_symbols]
    if valid_cxx_sces:
        for sym in valid_cxx_sces:
            style_map[sym] = int(all_symbols[sym])
    else:
        named_styles = manifest_entry.get("namedStyles", [])
        if isinstance(named_styles, list) and named_styles:
            for item in named_styles:
                if isinstance(item, dict):
                    raw_name = re.sub(
                        r"[^A-Z0-9]+", "_", str(item.get("name", "STYLE")).upper()
                    ).strip("_")
                    key = f"SCE_NAMED_{raw_name or 'DEFAULT'}"
                    style_map[key] = int(item.get("id", 0))
        else:
            style_map["SCE_STYLE_DEFAULT"] = 0
    if not style_map:
        style_map["SCE_STYLE_DEFAULT"] = 0
    return dict(sorted(style_map.items()))


def render_new_profile_lua(
    lexer_name: str,
    exts: list[str],
    mime_types: list[str],
    line_comment: str,
    keywords: dict[int, str] | None,
    style_map: dict[str, int],
) -> str:
    """Create a complete Lua profile file for a newly covered Lexilla 5.6.0 lexer."""
    lines = [
        "local L = {}",
        "",
        f"L.lexer = {lua_quote(lexer_name)}",
        "",
    ]
    if line_comment:
        lines.extend([f"L.singleLineComment = {lua_quote(line_comment)}", ""])
    lines.append("L.extensions = {")
    for ext in exts:
        lines.append(f"\t{lua_quote(ext)},")
    lines.append("}")
    lines.append("")
    if mime_types:
        lines.append("L.mimeTypes = {")
        for mt in mime_types:
            lines.append(f"\t{lua_quote(mt)},")
        lines.append("}")
        lines.append("")
    lines.append("L.keywords = {")
    if keywords:
        for k_idx in sorted(keywords):
            lines.append(f"\t[{k_idx}] = {lua_quote(keywords[k_idx])},")
    lines.append("}")
    lines.append("")
    lines.append("L.styles = {")
    for sym, sid in sorted(style_map.items(), key=lambda item: (item[1], item[0])):
        label = sym.split("_", 2)[-1].replace("_", " ")
        lines.append(f"\t[{lua_quote(label)}] = {{")
        lines.append(f"\t\tid = {sid},")
        lines.append("\t\tfgColor = rgb(0x000000),")
        lines.append("\t\tbgColor = rgb(0xFFFFFF),")
        lines.append("\t},")
    lines.append("}")
    lines.append("")
    lines.append("return L")
    lines.append("")
    return "\n".join(lines)


def build_metadata_block(
    stem: str,
    lexer_name: str,
    is_alias: bool,
    has_nonempty_keywords: bool,
    style_map: dict[str, int],
    cxx_source: str,
) -> str:
    """Build deterministic idempotent metadata block inserted before `return L`."""
    lines = [
        "-- BEGIN SPARKNOTEPAD METADATA",
        f"L.isAlias = {'true' if is_alias else 'false'}",
        "L.substyles = false",
    ]
    if not has_nonempty_keywords:
        reason = NO_KEYWORDS_REASONS.get(
            stem,
            f"Lexilla {lexer_name} lexer operates structurally without mandatory fixed keyword list.",
        )
        lines.append("L.noKeywords = true")
        lines.append(f"L.noKeywordsReason = {lua_quote(reason)}")
    else:
        lines.append("L.noKeywords = false")

    lines.append("L.styleMap = {")
    for sym, sid in style_map.items():
        lines.append(f"\t[{lua_quote(sym)}] = {sid},")
    lines.append("}")
    lines.append("L.provenance = {")
    lines.append(f"\tsource = {lua_quote(cxx_source)},")
    lines.append('\tlicense = "HPND/MIT (Lexilla License.txt)",')
    lines.append('\tversion = "5.6.0",')
    lines.append("}")
    lines.append("-- END SPARKNOTEPAD METADATA")
    return "\n".join(lines)


def has_nonempty_lua_keywords(text: str) -> bool:
    """Determine if a Lua profile defines at least one non-empty [idx] = '...' keyword entry."""
    m = re.search(r"L\.keywords\s*=\s*\{(.*?)\}", text, re.DOTALL)
    if not m:
        return False
    for km in re.finditer(r'\[\d+\]\s*=\s*"([^"]*)"', m.group(1)):
        if km.group(1).strip() and km.group(1).strip() != "None":
            return True
    return False


def update_init_lua_and_qrc(
    repo_root: Path,
    new_registrations: list[tuple[str, str]],
    all_stems: list[str],
    check_only: bool,
) -> list[str]:
    """Ensure every src/languages/*.lua is registered in init.lua and src/scripts.qrc."""
    changed: list[str] = []
    init_path = repo_root / "src" / "scripts" / "init.lua"
    init_text = init_path.read_text(encoding="utf-8")
    existing_reqs = set(re.findall(r'require\(["\']([^"\']+)["\']\)', init_text))
    missing_inits = [
        (dname, stem) for dname, stem in new_registrations if stem not in existing_reqs
    ]
    if missing_inits:
        additions = "\n".join(
            f"languages[{lua_quote(dname)}] = require({lua_quote(stem)})"
            for dname, stem in missing_inits
        )
        new_init = init_text.rstrip() + "\n" + additions + "\n"
        if not check_only:
            init_path.write_text(new_init, encoding="utf-8")
        changed.append("src/scripts/init.lua")

    qrc_path = repo_root / "src" / "scripts.qrc"
    qrc_text = qrc_path.read_text(encoding="utf-8")
    existing_qrc = set(re.findall(r"<file>languages/([^<]+)\.lua</file>", qrc_text))
    missing_qrc = [s for s in all_stems if s not in existing_qrc]
    if missing_qrc:
        insert_block = "".join(
            f"        <file>languages/{s}.lua</file>\n" for s in sorted(missing_qrc)
        )
        new_qrc = re.sub(
            r"([ \t]*)</qresource>", insert_block + r"\1</qresource>", qrc_text, count=1
        )
        if not check_only:
            qrc_path.write_text(new_qrc, encoding="utf-8")
        changed.append("src/scripts.qrc")
    return changed


def write_generated_docs(
    repo_root: Path,
    manifest: dict[str, Any],
    profiles_summary: list[dict[str, Any]],
    check_only: bool,
) -> list[str]:
    """Deterministically generate doc/LANGUAGES.md and doc/LEXER_PROPERTIES.md."""
    changed: list[str] = []
    distinct_lexers = sorted({str(p["lexer"]) for p in profiles_summary})

    lang_lines = [
        "# SparkNotePad 1.5.5 — Verified Lexer & Language Catalog",
        "",
        "<!-- AUTOGENERATED BY tools/gen_profiles.py FROM lexer_probe MANIFEST. DO NOT EDIT MANUALLY. -->",
        "",
        f"- **Lexilla Version:** `5.6.0` (`{manifest['count']}` runtime-verified lexers)",
        f"- **Total Language Profiles:** `{len(profiles_summary)}`",
        f"- **Distinct Lexilla Lexers Covered:** `{len(distinct_lexers)}`",
        "",
        "| Profile (`stem`) | Lexilla Lexer | Alias | Extensions | Keyword Sets | Symbolic Styles |",
        "| --- | --- | --- | --- | --- | --- |",
    ]
    for p in sorted(profiles_summary, key=lambda x: str(x["stem"])):
        exts = ", ".join(str(e) for e in p["extensions"]) or "-"
        lang_lines.append(
            f"| `{p['stem']}` | `{p['lexer']}` | {'yes' if p['isAlias'] else 'no'} | `{exts}` | {p['keywordCount']} | {p['styleCount']} |"
        )
    lang_doc = "\n".join(lang_lines) + "\n"
    lang_path = repo_root / "doc" / "LANGUAGES.md"
    if not lang_path.is_file() or lang_path.read_text(encoding="utf-8") != lang_doc:
        if not check_only:
            lang_path.write_text(lang_doc, encoding="utf-8")
        changed.append("doc/LANGUAGES.md")

    prop_lines = [
        "# SparkNotePad 1.5.5 — Lexer Introspection & Properties Reference",
        "",
        "<!-- AUTOGENERATED BY tools/gen_profiles.py FROM lexer_probe MANIFEST. DO NOT EDIT MANUALLY. -->",
        "",
        "All properties, word-list descriptors, and substyle bases below are extracted directly from `ILexer5` via `tools/lexer_probe`.",
        "",
    ]
    for lex in manifest["lexers"]:
        if not isinstance(lex, dict):
            continue
        props = lex.get("properties", [])
        wls = lex.get("wordListSets", [])
        bases = lex.get("subStyleBases", [])
        if not props and not wls and not bases:
            continue
        prop_lines.append(f"## `{lex['name']}` (ID `{lex['identifier']}`)")
        if bases or wls:
            prop_lines.append("")
        if bases:
            prop_lines.append(
                f"- **Substyle Bases:** `{bases}` (opt-in default: `false`)"
            )
        if wls:
            prop_lines.append("- **Word List Sets:**")
            for idx, desc in enumerate(wls):
                clean_wls = str(desc).strip().replace("`", "'")
                prop_lines.append(f"  - `[{idx}]`: {clean_wls}")
        if props:
            prop_lines.append("")
            prop_lines.append("| Property | Type | Default | Description |")
            prop_lines.append("| --- | --- | --- | --- |")
            for pr in props:
                desc = (
                    " ".join(str(pr["description"]).split())
                    .replace("|", "\\|")
                    .replace("`", "'")
                )
                if not desc:
                    desc = "-"
                raw_default = (
                    str(pr["defaultValue"])
                    .strip()
                    .replace("|", "\\|")
                    .replace("`", "'")
                )
                default_val = f"`{raw_default}`" if raw_default else "`(empty)`"
                prop_lines.append(
                    f"| `{pr['name']}` | `{pr['typeName']}` | {default_val} | {desc} |"
                )
        prop_lines.append("")
    prop_doc = "\n".join(line.rstrip() for line in prop_lines).rstrip() + "\n"
    prop_path = repo_root / "doc" / "LEXER_PROPERTIES.md"
    if not prop_path.is_file() or prop_path.read_text(encoding="utf-8") != prop_doc:
        if not check_only:
            prop_path.write_text(prop_doc, encoding="utf-8")
        changed.append("doc/LEXER_PROPERTIES.md")

    return changed


def main() -> int:
    """CLI entrypoint for profile generation and metadata synchronization."""
    parser = argparse.ArgumentParser(
        description="Generate and enrich SparkNotePad Lua language profiles."
    )
    parser.add_argument(
        "--repo-root", type=Path, default=Path(__file__).resolve().parent.parent
    )
    parser.add_argument("--manifest", type=Path, required=True)
    parser.add_argument(
        "--style-map", type=Path, default=Path("migrations/style-id-map-1.5.5.json")
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify files are up-to-date without writing.",
    )
    args = parser.parse_args()

    repo_root = args.repo_root
    manifest_path = (
        args.manifest if args.manifest.is_absolute() else repo_root / args.manifest
    )
    style_map_path = (
        args.style_map if args.style_map.is_absolute() else repo_root / args.style_map
    )

    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    style_data = json.loads(style_map_path.read_text(encoding="utf-8"))
    all_symbols: dict[str, int] = {k: int(v) for k, v in style_data["symbols"].items()}
    manifest_by_name: dict[str, dict[str, object]] = {
        x["name"]: x for x in manifest["lexers"]
    }
    cxx_info = extract_lexer_cxx_info(repo_root)
    scite_kws = extract_scite_keywords(repo_root)

    lang_dir = repo_root / "src" / "languages"
    changed_files: list[str] = []
    new_registrations: list[tuple[str, str]] = []

    # 1. Create missing Lexilla 5.6.0 lexer profiles cleanly.
    for lexer_name, (stem, display_name, exts, mimes, comment, fallback_kw) in sorted(
        MISSING_LEXER_SPECS.items()
    ):
        target_lua = lang_dir / f"{stem}.lua"
        if not target_lua.is_file():
            cxx_rel, sces = cxx_info.get(
                lexer_name, ("thirdparty/lexilla/src/Lexilla.cxx", [])
            )
            smap = build_style_map_for_lexer(
                lexer_name, manifest_by_name[lexer_name], sces, all_symbols
            )
            kws = scite_kws.get(lexer_name.lower(), scite_kws.get(stem, fallback_kw))
            content = render_new_profile_lua(
                lexer_name, exts, mimes, comment, kws, smap
            )
            if not args.check:
                target_lua.write_text(content, encoding="utf-8")
            changed_files.append(f"src/languages/{stem}.lua")
        new_registrations.append((display_name, stem))

    # 2. Repair broken L.lexer values, gui4cli missing extensions, and inject metadata block.
    profiles_summary: list[dict[str, Any]] = []
    all_lua_paths = sorted(lang_dir.glob("*.lua"))
    for lua_path in all_lua_paths:
        stem = lua_path.stem
        orig_text = lua_path.read_text(encoding="utf-8")
        text = METADATA_BLOCK_RE.sub("\n", orig_text)

        # Fix broken L.lexer name if listed
        m_lex = LEXER_LINE_RE.search(text)
        if not m_lex:
            print(f"[FAIL] Missing L.lexer in {lua_path}", file=sys.stderr)
            return 1
        lexer_name = m_lex.group(2)
        if stem in BROKEN_LEXER_FIXES:
            lexer_name = BROKEN_LEXER_FIXES[stem]
            text = LEXER_LINE_RE.sub(rf"\1{lua_quote(lexer_name)}", text, count=1)

        if lexer_name not in manifest_by_name:
            print(f"[FAIL] Unknown lexer {lexer_name!r} in {lua_path}", file=sys.stderr)
            return 1

        # Fix gui4cli missing extensions & placeholder "None" keywords
        if stem == "gui4cli":
            if "L.extensions" not in text:
                text = text.replace(
                    'L.singleLineComment = "// "',
                    'L.singleLineComment = "// "\n\nL.extensions = {\n\t"gui",\n\t"gc",\n}',
                    1,
                )
            if '"None"' in text and "gui4cli" in scite_kws:
                kw_block = (
                    "L.keywords = {\n"
                    + "".join(
                        f"\t[{k}] = {lua_quote(v)},\n"
                        for k, v in sorted(scite_kws["gui4cli"].items())
                    )
                    + "}"
                )
                text = re.sub(
                    r"L\.keywords\s*=\s*\{.*?\}",
                    kw_block,
                    text,
                    count=1,
                    flags=re.DOTALL,
                )

        cxx_rel, sces = cxx_info.get(
            lexer_name, ("thirdparty/lexilla/src/Lexilla.cxx", [])
        )
        smap = build_style_map_for_lexer(
            lexer_name, manifest_by_name[lexer_name], sces, all_symbols
        )
        is_alias = stem in EXPLICIT_ALIASES
        has_kw = has_nonempty_lua_keywords(text)
        meta_block = build_metadata_block(
            stem, lexer_name, is_alias, has_kw, smap, cxx_rel
        )

        if RETURN_L_RE.search(text):
            new_text = RETURN_L_RE.sub(f"\n\n{meta_block}\n\nreturn L\n", text)
        else:
            new_text = text.rstrip() + f"\n\n{meta_block}\n\nreturn L\n"

        if new_text != orig_text:
            if not args.check:
                lua_path.write_text(new_text, encoding="utf-8")
            changed_files.append(f"src/languages/{lua_path.name}")

        exts_m = re.search(r"L\.extensions\s*=\s*\{(.*?)\}", new_text, re.DOTALL)
        exts = (
            [e for e in re.findall(r'"([^"]*)"', exts_m.group(1)) if e]
            if exts_m
            else []
        )
        kw_count = len(re.findall(r"\[\d+\]\s*=", new_text)) if has_kw else 0
        profiles_summary.append(
            {
                "stem": stem,
                "lexer": lexer_name,
                "isAlias": is_alias,
                "extensions": exts,
                "keywordCount": kw_count,
                "styleCount": len(smap),
            }
        )

    all_lua_paths = sorted(lang_dir.glob("*.lua"))
    changed_files.extend(
        update_init_lua_and_qrc(
            repo_root, new_registrations, [p.stem for p in all_lua_paths], args.check
        )
    )
    changed_files.extend(
        write_generated_docs(repo_root, manifest, profiles_summary, args.check)
    )

    if args.check and changed_files:
        print(
            f"[FAIL] Profiles or generated docs are out of date: {changed_files}",
            file=sys.stderr,
        )
        return 1

    print(
        f"[PASS] Synchronized {len(profiles_summary)} Lua language profiles "
        f"({len({p['lexer'] for p in profiles_summary})} distinct Lexilla lexers). "
        f"Modified files: {len(changed_files)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
