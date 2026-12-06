local L = {}

L.lexer = "SML"

L.singleLineComment = "(* "

L.extensions = {
	"sig",
	"fun",
	"mlb",
}

L.mimeTypes = {
	"text/x-sml",
}

L.keywords = {
	[0] = "abstype and andalso as case datatype do else end exception fn fun handle if in infix infixr let local nonfix of op open orelse raise rec sharing sig signature struct structure then type val where while with withtype",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TAGNAME"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD2"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD3"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LINENUM"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHAR"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT1"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT2"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT3"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_SML_CHAR"] = 9,
	["SCE_SML_COMMENT"] = 12,
	["SCE_SML_COMMENT1"] = 13,
	["SCE_SML_COMMENT2"] = 14,
	["SCE_SML_COMMENT3"] = 15,
	["SCE_SML_DEFAULT"] = 0,
	["SCE_SML_IDENTIFIER"] = 1,
	["SCE_SML_KEYWORD"] = 3,
	["SCE_SML_KEYWORD2"] = 4,
	["SCE_SML_KEYWORD3"] = 5,
	["SCE_SML_LINENUM"] = 6,
	["SCE_SML_NUMBER"] = 8,
	["SCE_SML_OPERATOR"] = 7,
	["SCE_SML_STRING"] = 11,
	["SCE_SML_TAGNAME"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSML.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
