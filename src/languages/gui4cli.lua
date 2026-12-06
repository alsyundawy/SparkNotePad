local L = {}

L.lexer = "gui4cli"

L.singleLineComment = "// "

L.extensions = {
	"gui",
	"gc",
}

L.keywords = {
	[0] = "G4C WINDOW XBUTTON",
	[1] = "XONCLOSE XONLVDIR XONLOAD",
	[2] = "ATTR",
	[3] = "IF ELSE ENDIF GOSUB",
	[4] = "GUIOPEN GUIQUIT INPUT MSGBOX SETWINTITLE",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT LINE"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 2,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["GLOBAL"] = {
		id = 5,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["EVENT"] = {
		id = 5,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["ATTRIBUTE"] = {
		id = 16,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["CONTROL"] = {
		id = 16,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 16,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_GC_ATTRIBUTE"] = 5,
	["SCE_GC_COMMAND"] = 7,
	["SCE_GC_COMMENTBLOCK"] = 2,
	["SCE_GC_COMMENTLINE"] = 1,
	["SCE_GC_CONTROL"] = 6,
	["SCE_GC_DEFAULT"] = 0,
	["SCE_GC_EVENT"] = 4,
	["SCE_GC_GLOBAL"] = 3,
	["SCE_GC_OPERATOR"] = 9,
	["SCE_GC_STRING"] = 8,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexGui4Cli.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
