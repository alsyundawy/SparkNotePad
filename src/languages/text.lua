local L = {}

L.name = "Text"

L.lexer = "null"

L.disableFoldMargin = true

L.extensions = {
    "",
    "txt",
    "text",
    "log",
    "1st",
    "ans",
    "asc",
    "ascii",
    "diz",
    "err",
    "me",
    "msg",
    "readme",
    "sub",
    "srt",
    "vtt",
    "uris",
    "uri",
    "spec",
    "rst",
    "csv",
    "tsv",
    "in",
    "def",
}

L.styles = {
    ["DEFAULT"] = {
        id = 0,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 0,
    },
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Plain text uses null lexer (0 wordListSets)."
L.styleMap = {
	["SCE_STYLE_DEFAULT"] = 0,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexNull.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
