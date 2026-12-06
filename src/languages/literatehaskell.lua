local L = {}

L.lexer = "literatehaskell"

L.singleLineComment = "-- "

L.extensions = {
	"lhs",
}

L.mimeTypes = {
	"text/x-literate-haskell",
}

L.keywords = {
	[0] = "case class data default deriving do else forall if import in infix infixl infixr instance let module newtype of then type where",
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
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MODULE"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CAPITAL"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTBLOCK"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTBLOCK3"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PRAGMA"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["RESERVED OPERATOR"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LITERATE COMMENT"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LITERATE CODEDELIM"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_HA_CAPITAL"] = 8,
	["SCE_HA_CHARACTER"] = 5,
	["SCE_HA_COMMENTBLOCK"] = 14,
	["SCE_HA_COMMENTBLOCK3"] = 16,
	["SCE_HA_COMMENTLINE"] = 13,
	["SCE_HA_DEFAULT"] = 0,
	["SCE_HA_IDENTIFIER"] = 1,
	["SCE_HA_KEYWORD"] = 2,
	["SCE_HA_LITERATE_CODEDELIM"] = 22,
	["SCE_HA_LITERATE_COMMENT"] = 21,
	["SCE_HA_MODULE"] = 7,
	["SCE_HA_NUMBER"] = 3,
	["SCE_HA_OPERATOR"] = 11,
	["SCE_HA_PRAGMA"] = 17,
	["SCE_HA_PREPROCESSOR"] = 18,
	["SCE_HA_RESERVED_OPERATOR"] = 20,
	["SCE_HA_STRING"] = 4,
	["SCE_HA_STRINGEOL"] = 19,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexHaskell.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
