local L = {}

L.lexer = "gap"

L.singleLineComment = "# "

L.extensions = {
	"gap",
	"g",
	"gd",
}

L.mimeTypes = {
	"text/x-gap",
}

L.keywords = {
	[0] = "and do elif else end fi for function if in local mod not od or rec repeat return then until while true false",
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
	["KEYWORD"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD2"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD3"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD4"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHAR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_GAP_CHAR"] = 7,
	["SCE_GAP_COMMENT"] = 9,
	["SCE_GAP_DEFAULT"] = 0,
	["SCE_GAP_IDENTIFIER"] = 1,
	["SCE_GAP_KEYWORD"] = 2,
	["SCE_GAP_KEYWORD2"] = 3,
	["SCE_GAP_KEYWORD3"] = 4,
	["SCE_GAP_KEYWORD4"] = 5,
	["SCE_GAP_NUMBER"] = 10,
	["SCE_GAP_OPERATOR"] = 8,
	["SCE_GAP_STRING"] = 6,
	["SCE_GAP_STRINGEOL"] = 11,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexGAP.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
