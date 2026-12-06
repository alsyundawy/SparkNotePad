local L = {}

L.lexer = "makefile"

L.singleLineComment = "# "

L.extensions = {
	"mak",
	"mk",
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
	["PREPROCESSOR"] = {
		id = 2,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xC0C0C0),
		fontStyle = 1,
	},
	["IDENTIFIER"] = {
		id = 3,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["TARGET"] = {
		id = 5,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDEOL"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 2,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Makefile uses targets and variables without mandatory fixed keyword set in this profile."
L.styleMap = {
	["SCE_MAKE_COMMENT"] = 1,
	["SCE_MAKE_DEFAULT"] = 0,
	["SCE_MAKE_IDENTIFIER"] = 3,
	["SCE_MAKE_IDEOL"] = 9,
	["SCE_MAKE_OPERATOR"] = 4,
	["SCE_MAKE_PREPROCESSOR"] = 2,
	["SCE_MAKE_TARGET"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMake.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
