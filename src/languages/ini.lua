local L = {}

L.lexer = "props"

L.singleLineComment = "; "

L.first_line = {
	"^%[.+%][\r\n]",
}

L.extensions = {
	"ini",
	"inf",
	"url",
	"wer",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["SECTION"] = {
		id = 2,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xF2F4FF),
		fontStyle = 9,
	},
	["ASSIGNMENT"] = {
		id = 3,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["DEFVAL"] = {
		id = 4,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEY"] = {
		id = 5,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 2,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "INI format uses key/section delimiters via props lexer (0 wordListSets)."
L.styleMap = {
	["SCE_PROPS_ASSIGNMENT"] = 3,
	["SCE_PROPS_COMMENT"] = 1,
	["SCE_PROPS_DEFAULT"] = 0,
	["SCE_PROPS_DEFVAL"] = 4,
	["SCE_PROPS_KEY"] = 5,
	["SCE_PROPS_SECTION"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexProps.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
