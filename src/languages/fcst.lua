local L = {}

L.lexer = "fcST"

L.singleLineComment = "// "

L.extensions = {
	"st",
	"iecst",
}

L.mimeTypes = {
	"text/x-iecst",
}

L.keywords = {
	[0] = "PROGRAM FUNCTION FUNCTION_BLOCK VAR VAR_INPUT VAR_OUTPUT END_VAR BEGIN END_PROGRAM IF THEN ELSIF ELSE END_IF CASE OF END_CASE FOR TO BY DO END_FOR WHILE END_WHILE REPEAT UNTIL END_REPEAT RETURN",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TYPE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FB"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HEXNUMBER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PRAGMA"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING1"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING2"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATETIME"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VARS"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PRAGMAS"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_STTXT_CHARACTER"] = 11,
	["SCE_STTXT_COMMENT"] = 1,
	["SCE_STTXT_COMMENTLINE"] = 2,
	["SCE_STTXT_DATETIME"] = 16,
	["SCE_STTXT_DEFAULT"] = 0,
	["SCE_STTXT_FB"] = 6,
	["SCE_STTXT_FUNCTION"] = 5,
	["SCE_STTXT_HEXNUMBER"] = 8,
	["SCE_STTXT_IDENTIFIER"] = 15,
	["SCE_STTXT_KEYWORD"] = 3,
	["SCE_STTXT_NUMBER"] = 7,
	["SCE_STTXT_OPERATOR"] = 10,
	["SCE_STTXT_PRAGMA"] = 9,
	["SCE_STTXT_PRAGMAS"] = 18,
	["SCE_STTXT_STRING1"] = 12,
	["SCE_STTXT_STRING2"] = 13,
	["SCE_STTXT_STRINGEOL"] = 14,
	["SCE_STTXT_TYPE"] = 4,
	["SCE_STTXT_VARS"] = 17,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSTTXT.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
