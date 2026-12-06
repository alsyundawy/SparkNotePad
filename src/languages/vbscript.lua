local L = {}

L.lexer = "vbscript"

L.singleLineComment = "' "

L.extensions = {
	"vbe",
	"wsf",
	"wsc",
}

L.mimeTypes = {
	"text/vbscript",
}

L.keywords = {
	[0] = "Call Class Const Dim Do Loop Else ElseIf End Erase Error Execute Exit Explicit For Each Next Function If Then On Option Private Property Public Randomize ReDim Rem Resume Select Case Set Sub Wend While With True False Nothing Null Empty",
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
	["KEYWORD"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATE"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD2"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD3"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD4"] = {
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
	["SCE_B_COMMENT"] = 1,
	["SCE_B_DATE"] = 8,
	["SCE_B_DEFAULT"] = 0,
	["SCE_B_IDENTIFIER"] = 7,
	["SCE_B_KEYWORD"] = 3,
	["SCE_B_KEYWORD2"] = 10,
	["SCE_B_KEYWORD3"] = 11,
	["SCE_B_KEYWORD4"] = 12,
	["SCE_B_NUMBER"] = 2,
	["SCE_B_OPERATOR"] = 6,
	["SCE_B_PREPROCESSOR"] = 5,
	["SCE_B_STRING"] = 4,
	["SCE_B_STRINGEOL"] = 9,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexVB.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
