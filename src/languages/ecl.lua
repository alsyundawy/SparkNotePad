local L = {}

L.lexer = "ecl"

L.singleLineComment = "// "

L.extensions = {
	"ecl",
}

L.mimeTypes = {
	"text/x-ecl",
}

L.keywords = {
	[0] = "IMPORT EXPORT MODULE RECORD DATASET TRANSFORM PROJECT JOIN SORT DEDUP OUTPUT FUNCTION MACRO",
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
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD0"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UUID"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VERBATIM"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGEX"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEDOC"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD1"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOCKEYWORD"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOCKEYWORDERROR"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD4"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD5"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOC"] = {
		id = 23,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ADDED"] = {
		id = 24,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DELETED"] = {
		id = 25,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHANGED"] = {
		id = 26,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MOVED"] = {
		id = 27,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_ECL_ADDED"] = 24,
	["SCE_ECL_CHANGED"] = 26,
	["SCE_ECL_CHARACTER"] = 7,
	["SCE_ECL_COMMENT"] = 1,
	["SCE_ECL_COMMENTDOC"] = 23,
	["SCE_ECL_COMMENTDOCKEYWORD"] = 17,
	["SCE_ECL_COMMENTDOCKEYWORDERROR"] = 18,
	["SCE_ECL_COMMENTLINE"] = 2,
	["SCE_ECL_COMMENTLINEDOC"] = 15,
	["SCE_ECL_DEFAULT"] = 0,
	["SCE_ECL_DELETED"] = 25,
	["SCE_ECL_IDENTIFIER"] = 11,
	["SCE_ECL_MOVED"] = 27,
	["SCE_ECL_NUMBER"] = 3,
	["SCE_ECL_OPERATOR"] = 6,
	["SCE_ECL_PREPROCESSOR"] = 9,
	["SCE_ECL_REGEX"] = 14,
	["SCE_ECL_STRING"] = 4,
	["SCE_ECL_STRINGEOL"] = 12,
	["SCE_ECL_UUID"] = 8,
	["SCE_ECL_VERBATIM"] = 13,
	["SCE_ECL_WORD0"] = 5,
	["SCE_ECL_WORD1"] = 16,
	["SCE_ECL_WORD2"] = 19,
	["SCE_ECL_WORD3"] = 20,
	["SCE_ECL_WORD4"] = 21,
	["SCE_ECL_WORD5"] = 22,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexECL.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
