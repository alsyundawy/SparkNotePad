local L = {}

L.lexer = "tads3"

L.singleLineComment = "// "

L.extensions = {
	"t3",
	"tads",
}

L.mimeTypes = {
	"text/x-tads3",
}

L.keywords = {
	[0] = "class object function method local self inherited return if else for foreach while switch case default break continue try catch throw",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["X DEFAULT"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BLOCK COMMENT"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LINE COMMENT"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["S STRING"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["D STRING"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["X STRING"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LIB DIRECTIVE"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MSG PARAM"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HTML TAG"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HTML DEFAULT"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HTML STRING"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER1"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER2"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER3"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BRACE"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_T3_BLOCK_COMMENT"] = 3,
	["SCE_T3_BRACE"] = 20,
	["SCE_T3_DEFAULT"] = 0,
	["SCE_T3_D_STRING"] = 10,
	["SCE_T3_HTML_DEFAULT"] = 15,
	["SCE_T3_HTML_STRING"] = 16,
	["SCE_T3_HTML_TAG"] = 14,
	["SCE_T3_IDENTIFIER"] = 8,
	["SCE_T3_KEYWORD"] = 6,
	["SCE_T3_LIB_DIRECTIVE"] = 12,
	["SCE_T3_LINE_COMMENT"] = 4,
	["SCE_T3_MSG_PARAM"] = 13,
	["SCE_T3_NUMBER"] = 7,
	["SCE_T3_OPERATOR"] = 5,
	["SCE_T3_PREPROCESSOR"] = 2,
	["SCE_T3_S_STRING"] = 9,
	["SCE_T3_USER1"] = 17,
	["SCE_T3_USER2"] = 18,
	["SCE_T3_USER3"] = 19,
	["SCE_T3_X_DEFAULT"] = 1,
	["SCE_T3_X_STRING"] = 11,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexTADS3.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
