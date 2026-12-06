local L = {}

L.lexer = "ave"

L.singleLineComment = "' "

L.extensions = {
	"ave",
}

L.mimeTypes = {
	"text/x-avenue",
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
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ENUM"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD4"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD5"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD6"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Lexilla ave lexer exposes 0 wordListSets."
L.styleMap = {
	["SCE_AVE_COMMENT"] = 1,
	["SCE_AVE_DEFAULT"] = 0,
	["SCE_AVE_ENUM"] = 7,
	["SCE_AVE_IDENTIFIER"] = 9,
	["SCE_AVE_NUMBER"] = 2,
	["SCE_AVE_OPERATOR"] = 10,
	["SCE_AVE_STRING"] = 6,
	["SCE_AVE_STRINGEOL"] = 8,
	["SCE_AVE_WORD"] = 3,
	["SCE_AVE_WORD2"] = 12,
	["SCE_AVE_WORD3"] = 13,
	["SCE_AVE_WORD4"] = 14,
	["SCE_AVE_WORD5"] = 15,
	["SCE_AVE_WORD6"] = 16,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAVE.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
