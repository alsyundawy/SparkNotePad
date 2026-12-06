local L = {}

L.lexer = "flagship"

L.singleLineComment = "// "

L.extensions = {
	"prg",
	"ch",
}

L.mimeTypes = {
	"text/x-xbase",
}

L.keywords = {
	[0] = "FUNCTION PROCEDURE RETURN LOCAL STATIC PRIVATE PUBLIC IF ELSE ENDIF DO WHILE ENDDO FOR NEXT CASE OTHERWISE ENDCASE",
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
	["COMMENTDOC"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEDOC"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOCKEYWORD"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOCKEYWORDERROR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD2"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD3"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD4"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATE"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CONSTANT"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORDOPERATOR"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DISABLEDCODE"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT C"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOC C"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEDOC C"] = {
		id = 23,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD C"] = {
		id = 24,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD2 C"] = {
		id = 25,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER C"] = {
		id = 26,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING C"] = {
		id = 27,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR C"] = {
		id = 28,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR C"] = {
		id = 29,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER C"] = {
		id = 30,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL C"] = {
		id = 31,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_FS_COMMENT"] = 1,
	["SCE_FS_COMMENTDOC"] = 3,
	["SCE_FS_COMMENTDOCKEYWORD"] = 5,
	["SCE_FS_COMMENTDOCKEYWORDERROR"] = 6,
	["SCE_FS_COMMENTDOC_C"] = 22,
	["SCE_FS_COMMENTLINE"] = 2,
	["SCE_FS_COMMENTLINEDOC"] = 4,
	["SCE_FS_COMMENTLINEDOC_C"] = 23,
	["SCE_FS_CONSTANT"] = 18,
	["SCE_FS_DATE"] = 16,
	["SCE_FS_DEFAULT"] = 0,
	["SCE_FS_DEFAULT_C"] = 21,
	["SCE_FS_DISABLEDCODE"] = 20,
	["SCE_FS_IDENTIFIER"] = 15,
	["SCE_FS_IDENTIFIER_C"] = 30,
	["SCE_FS_KEYWORD"] = 7,
	["SCE_FS_KEYWORD2"] = 8,
	["SCE_FS_KEYWORD2_C"] = 25,
	["SCE_FS_KEYWORD3"] = 9,
	["SCE_FS_KEYWORD4"] = 10,
	["SCE_FS_KEYWORD_C"] = 24,
	["SCE_FS_NUMBER"] = 11,
	["SCE_FS_NUMBER_C"] = 26,
	["SCE_FS_OPERATOR"] = 14,
	["SCE_FS_OPERATOR_C"] = 29,
	["SCE_FS_PREPROCESSOR"] = 13,
	["SCE_FS_PREPROCESSOR_C"] = 28,
	["SCE_FS_STRING"] = 12,
	["SCE_FS_STRINGEOL"] = 17,
	["SCE_FS_STRINGEOL_C"] = 31,
	["SCE_FS_STRING_C"] = 27,
	["SCE_FS_WORDOPERATOR"] = 19,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexFlagship.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
