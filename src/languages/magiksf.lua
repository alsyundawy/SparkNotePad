local L = {}

L.lexer = "magiksf"

L.singleLineComment = "# "

L.extensions = {
	"magik",
}

L.mimeTypes = {
	"text/x-magik",
}

L.keywords = {
	[0] = "_package _pragma _method _endmethod _proc _endproc _if _elif _else _endif _loop _endloop _for _over _local _global _return _self _true _false _unset",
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
	["STRING"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FLOW"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CONTAINER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BRACKET BLOCK"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BRACE BLOCK"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SQBRACKET BLOCK"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UNKNOWN KEYWORD"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PRAGMA"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYMBOL"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HYPER COMMENT"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_MAGIK_BRACE_BLOCK"] = 10,
	["SCE_MAGIK_BRACKET_BLOCK"] = 9,
	["SCE_MAGIK_CHARACTER"] = 3,
	["SCE_MAGIK_COMMENT"] = 1,
	["SCE_MAGIK_CONTAINER"] = 8,
	["SCE_MAGIK_DEFAULT"] = 0,
	["SCE_MAGIK_FLOW"] = 7,
	["SCE_MAGIK_HYPER_COMMENT"] = 16,
	["SCE_MAGIK_IDENTIFIER"] = 5,
	["SCE_MAGIK_KEYWORD"] = 13,
	["SCE_MAGIK_OPERATOR"] = 6,
	["SCE_MAGIK_PRAGMA"] = 14,
	["SCE_MAGIK_SQBRACKET_BLOCK"] = 11,
	["SCE_MAGIK_STRING"] = 2,
	["SCE_MAGIK_SYMBOL"] = 15,
	["SCE_MAGIK_UNKNOWN_KEYWORD"] = 12,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMagik.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
