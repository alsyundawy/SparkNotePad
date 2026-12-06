local L = {}

L.lexer = "scriptol"

L.singleLineComment = "// "

L.extensions = {
	"sol4",
}

L.mimeTypes = {
	"text/x-scriptol",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PERSISTENT"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CSTYLE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTBLOCK"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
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
	["TRIPLE"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CLASSNAME"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Lexilla scriptol lexer defines 0 wordListSets."
L.styleMap = {
	["SCE_SCRIPTOL_CHARACTER"] = 8,
	["SCE_SCRIPTOL_CLASSNAME"] = 14,
	["SCE_SCRIPTOL_COMMENTBLOCK"] = 5,
	["SCE_SCRIPTOL_COMMENTLINE"] = 2,
	["SCE_SCRIPTOL_CSTYLE"] = 4,
	["SCE_SCRIPTOL_DEFAULT"] = 0,
	["SCE_SCRIPTOL_IDENTIFIER"] = 12,
	["SCE_SCRIPTOL_KEYWORD"] = 10,
	["SCE_SCRIPTOL_NUMBER"] = 6,
	["SCE_SCRIPTOL_OPERATOR"] = 11,
	["SCE_SCRIPTOL_PERSISTENT"] = 3,
	["SCE_SCRIPTOL_STRING"] = 7,
	["SCE_SCRIPTOL_STRINGEOL"] = 9,
	["SCE_SCRIPTOL_TRIPLE"] = 13,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexScriptol.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
