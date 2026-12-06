local L = {}

L.lexer = "lout"

L.singleLineComment = "# "

L.extensions = {
	"lout",
	"lt",
}

L.mimeTypes = {
	"text/x-lout",
}

L.keywords = {
	[0] = "@SysInclude @Include @Document @Text @Begin @End @Section @SubSection @PP @Display",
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
	["WORD2"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD4"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_LOUT_COMMENT"] = 1,
	["SCE_LOUT_DEFAULT"] = 0,
	["SCE_LOUT_IDENTIFIER"] = 9,
	["SCE_LOUT_NUMBER"] = 2,
	["SCE_LOUT_OPERATOR"] = 8,
	["SCE_LOUT_STRING"] = 7,
	["SCE_LOUT_STRINGEOL"] = 10,
	["SCE_LOUT_WORD"] = 3,
	["SCE_LOUT_WORD2"] = 4,
	["SCE_LOUT_WORD3"] = 5,
	["SCE_LOUT_WORD4"] = 6,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexLout.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
