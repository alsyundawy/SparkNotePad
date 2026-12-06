local L = {}

L.lexer = "registry"

L.singleLineComment = "; "

L.extensions = {
	"reg",
}

L.keywords = {
}

L.styles = {
	["DEFAULT STYLE"] = {
		id = 32,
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
		fgColor = rgb(0x007F00),
		bgColor = rgb(0xFFFFFF),
	},
	["VALUE NAME"] = {
		id = 2,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 3,
		fgColor = rgb(0x7F007F),
		bgColor = rgb(0xFFFFFF),
	},
	["HEX DIGIT"] = {
		id = 4,
		fgColor = rgb(0x7F0B0C),
		bgColor = rgb(0xFFFFFF),
	},
	["VALUE TYPE"] = {
		id = 5,
		fgColor = rgb(0x00007F),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["ADDED KEY"] = {
		id = 6,
		fgColor = rgb(0x530155),
		bgColor = rgb(0xFFFFFF),
	},
	["REMOVED KEY"] = {
		id = 7,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
	},
	["ESCAPED CHARACTERS IN STRINGS"] = {
		id = 8,
		fgColor = rgb(0x7D8187),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["GUID IN KEY PATH"] = {
		id = 9,
		fgColor = rgb(0x7B5F15),
		bgColor = rgb(0xFFFFFF),
	},
	["GUID IN STRING"] = {
		id = 10,
		fgColor = rgb(0x7B5F15),
		bgColor = rgb(0xFFFFFF),
	},
	["PARAMETER"] = {
		id = 11,
		fgColor = rgb(0x0B6561),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATORS"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Windows Registry format uses section/key syntax (0 wordListSets)."
L.styleMap = {
	["SCE_REG_ADDEDKEY"] = 6,
	["SCE_REG_COMMENT"] = 1,
	["SCE_REG_DEFAULT"] = 0,
	["SCE_REG_DELETEDKEY"] = 7,
	["SCE_REG_ESCAPED"] = 8,
	["SCE_REG_HEXDIGIT"] = 4,
	["SCE_REG_KEYPATH_GUID"] = 9,
	["SCE_REG_OPERATOR"] = 12,
	["SCE_REG_PARAMETER"] = 11,
	["SCE_REG_STRING"] = 3,
	["SCE_REG_STRING_GUID"] = 10,
	["SCE_REG_VALUENAME"] = 2,
	["SCE_REG_VALUETYPE"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexRegistry.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
