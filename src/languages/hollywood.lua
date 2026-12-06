local L = {}

L.lexer = "hollywood"

L.singleLineComment = "; "

L.extensions = {
	"hws",
}

L.mimeTypes = {
	"text/x-hollywood",
}

L.keywords = {
	[0] = "Function EndFunction Local Global Const If ElseIf Else EndIf For Next While Wend Repeat Until Switch Case Default EndSwitch Return",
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
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STDAPI"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PLUGINAPI"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PLUGINMETHOD"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGBLOCK"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CONSTANT"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HEXNUMBER"] = {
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
	["SCE_HOLLYWOOD_COMMENT"] = 1,
	["SCE_HOLLYWOOD_COMMENTBLOCK"] = 2,
	["SCE_HOLLYWOOD_CONSTANT"] = 13,
	["SCE_HOLLYWOOD_DEFAULT"] = 0,
	["SCE_HOLLYWOOD_HEXNUMBER"] = 14,
	["SCE_HOLLYWOOD_IDENTIFIER"] = 12,
	["SCE_HOLLYWOOD_KEYWORD"] = 4,
	["SCE_HOLLYWOOD_NUMBER"] = 3,
	["SCE_HOLLYWOOD_OPERATOR"] = 11,
	["SCE_HOLLYWOOD_PLUGINAPI"] = 6,
	["SCE_HOLLYWOOD_PLUGINMETHOD"] = 7,
	["SCE_HOLLYWOOD_PREPROCESSOR"] = 10,
	["SCE_HOLLYWOOD_STDAPI"] = 5,
	["SCE_HOLLYWOOD_STRING"] = 8,
	["SCE_HOLLYWOOD_STRINGBLOCK"] = 9,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexHollywood.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
