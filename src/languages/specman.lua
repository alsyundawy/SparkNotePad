local L = {}

L.lexer = "specman"

L.singleLineComment = "-- "

L.extensions = {
	"e_specman",
}

L.mimeTypes = {
	"text/x-specman",
}

L.keywords = {
	[0] = "struct unit extend keep cover when event expect assume on for each in do if else return var type",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CODE"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEBANG"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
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
	["REGEXTAG"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SIGNAL"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_SN_CODE"] = 1,
	["SCE_SN_COMMENTLINE"] = 2,
	["SCE_SN_COMMENTLINEBANG"] = 3,
	["SCE_SN_DEFAULT"] = 0,
	["SCE_SN_IDENTIFIER"] = 11,
	["SCE_SN_NUMBER"] = 4,
	["SCE_SN_OPERATOR"] = 10,
	["SCE_SN_PREPROCESSOR"] = 9,
	["SCE_SN_REGEXTAG"] = 13,
	["SCE_SN_SIGNAL"] = 14,
	["SCE_SN_STRING"] = 6,
	["SCE_SN_STRINGEOL"] = 12,
	["SCE_SN_USER"] = 19,
	["SCE_SN_WORD"] = 5,
	["SCE_SN_WORD2"] = 7,
	["SCE_SN_WORD3"] = 8,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSpecman.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
