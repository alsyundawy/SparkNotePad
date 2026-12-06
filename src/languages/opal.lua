local L = {}

L.lexer = "opal"

L.singleLineComment = "-- "

L.extensions = {
	"sign",
	"impl",
}

L.mimeTypes = {
	"text/x-opal",
}

L.keywords = {
	[0] = "SIGNATURE IMPLEMENTATION IMPORT ONLY COMPLETELY DEF FUN DATA TYPE LAW LET IN IF THEN ELSE FI",
}

L.styles = {
	["SPACE"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT BLOCK"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT LINE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["INTEGER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SORT"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PAR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BOOL CONST"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 32,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_OPAL_BOOL_CONST"] = 8,
	["SCE_OPAL_COMMENT_BLOCK"] = 1,
	["SCE_OPAL_COMMENT_LINE"] = 2,
	["SCE_OPAL_DEFAULT"] = 32,
	["SCE_OPAL_INTEGER"] = 3,
	["SCE_OPAL_KEYWORD"] = 4,
	["SCE_OPAL_PAR"] = 7,
	["SCE_OPAL_SORT"] = 5,
	["SCE_OPAL_SPACE"] = 0,
	["SCE_OPAL_STRING"] = 6,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexOpal.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
