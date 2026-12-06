local L = {}

L.lexer = "kvirc"

L.singleLineComment = "# "

L.extensions = {
	"kvs",
}

L.mimeTypes = {
	"text/x-kvirc",
}

L.keywords = {
	[0] = "alias class def else for foreach function global if local return switch case break while echo",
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
	["COMMENTBLOCK"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION KEYWORD"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VARIABLE"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING FUNCTION"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING VARIABLE"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_KVIRC_COMMENT"] = 1,
	["SCE_KVIRC_COMMENTBLOCK"] = 2,
	["SCE_KVIRC_DEFAULT"] = 0,
	["SCE_KVIRC_FUNCTION"] = 7,
	["SCE_KVIRC_FUNCTION_KEYWORD"] = 6,
	["SCE_KVIRC_KEYWORD"] = 5,
	["SCE_KVIRC_NUMBER"] = 9,
	["SCE_KVIRC_OPERATOR"] = 10,
	["SCE_KVIRC_STRING"] = 3,
	["SCE_KVIRC_STRING_FUNCTION"] = 11,
	["SCE_KVIRC_STRING_VARIABLE"] = 12,
	["SCE_KVIRC_VARIABLE"] = 8,
	["SCE_KVIRC_WORD"] = 4,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexKVIrc.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
