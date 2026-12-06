function rgb(x)
    return ((x & 0xFF) << 16) | (x & 0xFF00) | ((x & 0xFF0000) >> 16)
end

function DetectLanguageFromContents(contents)
    for name, L in pairs(languages) do
        if L.first_line then
            for _, pattern in ipairs(L.first_line) do
                if string.match(contents, pattern) then
                    return name
                end
            end
        end
    end
    return "Text"
end

function FilterForLanguage(name)
    local extensions = {}
    local language_definition = languages[name]

    if not language_definition.extensions then
        return nil
    end

    for _, ext in ipairs(language_definition.extensions) do
        if #ext > 0 then
            extensions[#extensions + 1] = "*." .. ext
        end
    end

    return  name .. " Files (" .. table.concat(extensions, " ") .. ")"
end

function DialogFilters()
    local filters = {}

    for name, L in pairs(languages) do
        local filter = FilterForLanguage(name)
        if filter then
            filters[#filters + 1] = filter
        end
    end

    table.sort(filters, function (a, b) return a:lower() < b:lower() end)
    table.insert(filters, 1, "All Files (*)")

    return table.concat(filters, ";;")
end

local KEYWORDSET_MAX = 8

function SetStyle(L)
    if not L then return end

    if L.styles then
        for _, style in pairs(L.styles) do
            local sid = style.id
            if style.symbol and L.styleMap and L.styleMap[style.symbol] ~= nil then
                sid = L.styleMap[style.symbol]
            end
            if sid ~= nil and sid >= 0 and style.fontStyle then
                editor.StyleBold[sid] = (style.fontStyle & 1 == 1)
                editor.StyleItalic[sid] = (style.fontStyle & 2 == 2)
                editor.StyleUnderline[sid] = (style.fontStyle & 4 == 4)
                editor.StyleEOLFilled[sid] = (style.fontStyle & 8 == 8)
            end
        end
    end

    if L.keywords then
        for id, kw in pairs(L.keywords) do
            if type(id) ~= "number" or id < 0 or id > KEYWORDSET_MAX then
                print(string.format("[SparkNotePad] Warning: ignoring out-of-range keyword set index '%s' (valid 0..%d)",
                    tostring(id), KEYWORDSET_MAX))
            else
                editor.KeyWords[id] = kw
            end
        end
    end

    if L.properties then
        for p, v in pairs(L.properties) do
            editor.Property[p] = v
        end
    end
end

function SetLanguage(languageName)
    local L = languages[languageName]

    if not skip_tabs then
        editor.UseTabs = (L.tabSettings or "tabs") == "tabs"
    end

    if not skip_tabwidth then
        editor.TabWidth = L.tabSize or 4
    end

    editor.MarginWidthN[2] = L.disableFoldMargin and 0 or 16

    SetStyle(L)

    if L.additionalLanguages then
        for _, language in pairs(L.additionalLanguages) do
            SetStyle(languages[language])
        end
    end


    editor.Property["fold"] = "1"
    editor.Property["fold.compact"] = "0"
end

function GetLanguageKeywords(languageName)
    local L = languages[languageName]

    if not L or not L.keywords then
        return {}
    end

    local seen = {}

    local function collectKeywords(lang)
        if not lang then return end
        if lang.keywords then
            for _, kwString in pairs(lang.keywords) do
                for token in kwString:gmatch("%S+") do
                    seen[token] = true
                end
            end
        end
    end

    collectKeywords(L)

    if L.additionalLanguages then
        for _, language in pairs(L.additionalLanguages) do
            collectKeywords(languages[language])
        end
    end

    local result = {}
    for token, _ in pairs(seen) do
        result[#result + 1] = token
    end

    table.sort(result)

    return result
end

languages = {}
languages["ActionScript"] = require("actionscript")
languages["ADA"] = require("ada")
languages["Assembly"] = require("asm")
languages["ASN.1"] = require("asn1")
languages["asp"] = require("asp")
languages["autoIt"] = require("autoit")
languages["AviSynth"] = require("avs")
languages["BaanC"] = require("baanc")
languages["bash"] = require("bash")
languages["Batch"] = require("batch")
languages["BlitzBasic"] = require("blitzbasic")
languages["C"] = require("c")
languages["Caml"] = require("caml")
languages["CMakeFile"] = require("cmake")
languages["COBOL"] = require("cobol")
languages["Csound"] = require("csound")
languages["CoffeeScript"] = require("coffeescript")
languages["C++"] = require("cpp")
languages["C#"] = require("cs")
languages["CSS"] = require("css")
languages["SCSS"] = require("scss")
languages["D"] = require("d")
languages["Dart"] = require("dart")
languages["DIFF"] = require("diff")
languages["Erlang"] = require("erlang")
languages["ESCRIPT"] = require("escript")
languages["Forth"] = require("forth")
languages["Fortran (free form)"] = require("fortran")
languages["Fortran (fixed form)"] = require("fortran77")
languages["FreeBasic"] = require("freebasic")
languages["GUI4CLI"] = require("gui4cli")
languages["Go"] = require("go")
languages["Haskell"] = require("haskell")
languages["HTML"] = require("html")
languages["ini file"] = require("ini")
languages["InnoSetup"] = require("inno")
languages["Intel HEX"] = require("ihex")
languages["Java"] = require("java")
languages["JavaScript"] = require("javascript")
languages["JSON"] = require("json")
languages["KiXtart"] = require("kix")
languages["LISP"] = require("lisp")
languages["LaTeX"] = require("latex")
languages["Lua"] = require("lua")
languages["Less"] = require("less")
languages["Makefile"] = require("makefile")
languages["Markdown"] = require("markdown")
languages["Matlab"] = require("matlab")
languages["MMIXAL"] = require("mmixal")
languages["Nimrod"] = require("nimrod")
languages["Nix"] = require("nix")
languages["extended crontab"] = require("nncrontab")
languages["Dos Style"] = require("nfo")
languages["NSIS"] = require("nsis")
languages["OScript"] = require("oscript")
languages["Objective-C"] = require("objc")
languages["Pascal"] = require("pascal")
languages["Perl"] = require("perl")
languages["PHP"] = require("php")
languages["Postscript"] = require("postscript")
languages["PowerShell"] = require("powershell")
languages["Properties file"] = require("props")
languages["PureBasic"] = require("purebasic")
languages["Python"] = require("python")
languages["R"] = require("r")
languages["REBOL"] = require("rebol")
languages["registry"] = require("registry")
languages["RC"] = require("rc")
languages["Ruby"] = require("ruby")
languages["Rust"] = require("rust")
languages["Scheme"] = require("scheme")
languages["Smalltalk"] = require("smalltalk")
languages["spice"] = require("spice")
languages["SQL"] = require("sql")
languages["S-Record"] = require("srec")
languages["Swift"] = require("swift")
languages["TCL"] = require("tcl")
languages["Tektronix extended HEX"] = require("tehex")
languages["TeX"] = require("tex")
languages["Text"] = require("text")
languages["TOML"] = require("toml")
languages["TypeScript"] = require("typescript")
languages["VB / VBS"] = require("vb")
languages["txt2tags"] = require("txt2tags")
languages["Verilog"] = require("verilog")
languages["VHDL"] = require("vhdl")
languages["Visual Prolog"] = require("visualprolog")
languages["XML"] = require("xml")
languages["YAML"] = require("yaml")
languages["Abaqus"] = require("abaqus")
languages["Zig"] = require("zig")
languages["AsciiDoc"] = require("asciidoc")
languages["BibTeX"] = require("bibtex")
languages["Bicep"] = require("bicep")
languages["Clojure"] = require("clojure")
languages["Configuration File"] = require("conf")
languages["Crontab"] = require("crontab")
languages["Dockerfile"] = require("docker")
languages["Eiffel"] = require("eiffel")
languages["Elixir"] = require("elixir")
languages["F#"] = require("fsharp")
languages["GDScript"] = require("gdscript")
languages["GLSL Shader"] = require("glsl")
languages["GraphQL"] = require("graphql")
languages["Groovy"] = require("groovy")
languages["Haxe"] = require("haxe")
languages["Hex Dump"] = require("hex")
languages["HLSL Shader"] = require("hlsl")
languages["Julia"] = require("julia")
languages["Kotlin"] = require("kotlin")
languages["Mermaid"] = require("mermaid")
languages["Modula"] = require("modula")
languages["Mojo"] = require("mojo")
languages["OCaml"] = require("ocaml")
languages["Gettext PO"] = require("po")
languages["POV-Ray"] = require("pov")
languages["Protocol Buffers"] = require("protobuf")
languages["Racket"] = require("racket")
languages["Raku"] = require("raku")
languages["Solidity"] = require("solidity")
languages["Stata"] = require("stata")
languages["SystemVerilog"] = require("systemverilog")
languages["Terraform"] = require("terraform")
languages["Troff / Roff"] = require("troff")
languages["WebAssembly Text"] = require("wat")
languages["Crystal"] = require("crystal")
languages["Cangjie"] = require("cangjie")
languages["LLVM IR"] = require("llvm")
languages["JSON5"] = require("json5")
languages["DMAP (MSC Nastran)"] = require("dmap")
languages["DMIS"] = require("dmis")
languages["PL/M"] = require("plm")
languages["Standard ML"] = require("sml")
languages["TACL"] = require("tacl")
languages["TAL (Transaction Application Language)"] = require("tal")
languages["Motorola 68k Assembly"] = require("a68k")
languages["OpenEdge ABL (Progress)"] = require("abl")
languages["ANSYS APDL"] = require("apdl")
languages["AS / GNU Assembler"] = require("angelscript_asm")
languages["Asymptote"] = require("asymptote")
languages["Avenue (ArcView)"] = require("ave")
languages["Bullant"] = require("bullant")
languages["Common Intermediate Language (CIL)"] = require("cil")
languages["Clarion"] = require("clarion")
languages["Clarion (Case-Insensitive)"] = require("clarionnocase")
languages["C/C++ (Case-Insensitive)"] = require("cppnocase")
languages["DataFlex"] = require("dataflex")
languages["ECL (Enterprise Control Language)"] = require("ecl")
languages["EDIFACT"] = require("edifact")
languages["Eiffel (Keywords Mode)"] = require("eiffelkw")
languages["Compiler Error List"] = require("errorlist")
languages["ANSI Escape Sequences"] = require("escseq")
languages["IEC 61131-3 Structured Text"] = require("fcst")
languages["FlagShip / Clipper"] = require("flagship")
languages["GAP"] = require("gap")
languages["Hollywood"] = require("hollywood")
languages["Indentation Folding Text"] = require("indent")
languages["KVIrc Script"] = require("kvirc")
languages["Literate Haskell"] = require("literatehaskell")
languages["LOT (Load Output Table)"] = require("lot")
languages["Lout Document Formatter"] = require("lout")
languages["Magik"] = require("magiksf")
languages["Maxima"] = require("maxima")
languages["MetaPost"] = require("metapost")
languages["Microsoft SQL Server (T-SQL)"] = require("mssql")
languages["MySQL SQL"] = require("mysql")
languages["Nim (Lexilla Native)"] = require("nim")
languages["GNU Octave"] = require("octave")
languages["Opal"] = require("opal")
languages["PHP Script (Pure)"] = require("phpscript")
languages["PowerBASIC"] = require("powerbasic")
languages["PowerPro Script"] = require("powerpro")
languages["SAS"] = require("sas")
languages["Scriptol"] = require("scriptol")
languages["SINEX (Solution Independent Exchange)"] = require("sinex")
languages["Sorcus"] = require("sorcins")
languages["Specman e"] = require("specman")
languages["TADS 3"] = require("tads3")
languages["Take Command Batch (BTM)"] = require("tcmd")
languages["VBScript"] = require("vbscript")
languages["ANSI X12 EDI"] = require("x12")
