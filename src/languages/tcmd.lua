local L = {}

L.lexer = "tcmd"

L.singleLineComment = "rem "

L.extensions = {
	"btm",
}

L.mimeTypes = {
	"text/x-tcmd",
}

L.keywords = {
	[0] = "echo else endif endiff endlocal eq goto if iff quit set setlocal then",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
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
	["WORD"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LABEL"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HIDE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ENVIRONMENT"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["EXPANSION"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CLABEL"] = {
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
	["SCE_BAT_DEFAULT"] = 0,
	["SCE_TCMD_CLABEL"] = 10,
	["SCE_TCMD_COMMENT"] = 1,
	["SCE_TCMD_DEFAULT"] = 0,
	["SCE_TCMD_ENVIRONMENT"] = 8,
	["SCE_TCMD_EXPANSION"] = 9,
	["SCE_TCMD_HIDE"] = 4,
	["SCE_TCMD_IDENTIFIER"] = 6,
	["SCE_TCMD_LABEL"] = 3,
	["SCE_TCMD_OPERATOR"] = 7,
	["SCE_TCMD_WORD"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexTCMD.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
