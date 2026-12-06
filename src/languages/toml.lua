local L = {}

L.lexer = "toml"

L.singleLineComment = "# "

L.extensions = {
	"toml",
}

L.keywords = {
	[0] = "true false inf nan nan.nan +inf -inf +nan -nan",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 3,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["NUMBER"] = {
		id = 4,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["TABLE"] = {
		id = 5,
		fgColor = rgb(0x800080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["KEY"] = {
		id = 6,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["ERROR"] = {
		id = 7,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFEEEE),
	},
	["OPERATOR"] = {
		id = 8,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["STRING_SQ"] = {
		id = 9,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING_DQ"] = {
		id = 10,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLE_STRING_SQ"] = {
		id = 11,
		fgColor = rgb(0xA06000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLE_STRING_DQ"] = {
		id = 12,
		fgColor = rgb(0xA06000),
		bgColor = rgb(0xFFFFFF),
	},
	["ESCAPECHAR"] = {
		id = 13,
		fgColor = rgb(0xA00000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATETIME"] = {
		id = 14,
		fgColor = rgb(0x008080),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 15,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFEEEE),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_TOML_COMMENT"] = 1,
	["SCE_TOML_DATETIME"] = 14,
	["SCE_TOML_DEFAULT"] = 0,
	["SCE_TOML_ERROR"] = 7,
	["SCE_TOML_ESCAPECHAR"] = 13,
	["SCE_TOML_IDENTIFIER"] = 2,
	["SCE_TOML_KEY"] = 6,
	["SCE_TOML_KEYWORD"] = 3,
	["SCE_TOML_NUMBER"] = 4,
	["SCE_TOML_OPERATOR"] = 8,
	["SCE_TOML_STRINGEOL"] = 15,
	["SCE_TOML_STRING_DQ"] = 10,
	["SCE_TOML_STRING_SQ"] = 9,
	["SCE_TOML_TABLE"] = 5,
	["SCE_TOML_TRIPLE_STRING_DQ"] = 12,
	["SCE_TOML_TRIPLE_STRING_SQ"] = 11,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexTOML.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
