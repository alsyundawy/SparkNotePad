local L = {}

L.lexer = "dataflex"

L.singleLineComment = "// "

L.extensions = {
	"df",
	"vw",
	"dg",
}

L.mimeTypes = {
	"text/x-dataflex",
}

L.keywords = {
	[0] = "Use Class Object Procedure Function Property Begin End If Else Repeat Loop While For Send Get Set",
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
	["METATAG"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IMAGE"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR2"] = {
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
	["WORD"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SCOPEWORD"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ICODE"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_DF_COMMENTLINE"] = 4,
	["SCE_DF_DEFAULT"] = 0,
	["SCE_DF_HEXNUMBER"] = 8,
	["SCE_DF_ICODE"] = 14,
	["SCE_DF_IDENTIFIER"] = 1,
	["SCE_DF_IMAGE"] = 3,
	["SCE_DF_METATAG"] = 2,
	["SCE_DF_NUMBER"] = 7,
	["SCE_DF_OPERATOR"] = 13,
	["SCE_DF_PREPROCESSOR"] = 5,
	["SCE_DF_PREPROCESSOR2"] = 6,
	["SCE_DF_SCOPEWORD"] = 12,
	["SCE_DF_STRING"] = 10,
	["SCE_DF_STRINGEOL"] = 11,
	["SCE_DF_WORD"] = 9,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexDataflex.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
