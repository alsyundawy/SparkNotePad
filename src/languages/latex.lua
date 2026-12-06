local L = {}

L.lexer = "latex"

L.singleLineComment = "% "

L.extensions = {
	"tex",
	"sty",
}

L.keywords = {
}

L.styles = {
	["WHITE SPACE"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 1,
		fgColor = rgb(0xAA0000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["TAG OPENING"] = {
		id = 2,
		fgColor = rgb(0x880088),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["MATH INLINE"] = {
		id = 3,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 4,
		fgColor = rgb(0x00AA00),
		bgColor = rgb(0xFFFFFF),
	},
	["TAG CLOSING"] = {
		id = 5,
		fgColor = rgb(0x880088),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["MATH BLOCK"] = {
		id = 6,
		fgColor = rgb(0x0000AA),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT BLOCK"] = {
		id = 7,
		fgColor = rgb(0x00AA00),
		bgColor = rgb(0xFFFFFF),
	},
	["VERBATIM SEGMENT"] = {
		id = 8,
		fgColor = rgb(0x666666),
		bgColor = rgb(0xFFFFFF),
	},
	["SHORT COMMAND"] = {
		id = 9,
		fgColor = rgb(0xAA6600),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["SPECIAL CHAR"] = {
		id = 10,
		fgColor = rgb(0xAAAA00),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND OPTIONAL ARGUMENT"] = {
		id = 11,
		fgColor = rgb(0xFF9900),
		bgColor = rgb(0xFFFFFF),
	},
	["SYNTAX ERROR"] = {
		id = 12,
		fgColor = rgb(0xffffff),
		bgColor = rgb(0xff0000),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "LaTeX uses backslash commands tokenized dynamically without fixed word lists (0 wordListSets)."
L.styleMap = {
	["SCE_L_CMDOPT"] = 11,
	["SCE_L_COMMAND"] = 1,
	["SCE_L_COMMENT"] = 4,
	["SCE_L_COMMENT2"] = 7,
	["SCE_L_DEFAULT"] = 0,
	["SCE_L_ERROR"] = 12,
	["SCE_L_MATH"] = 3,
	["SCE_L_MATH2"] = 6,
	["SCE_L_SHORTCMD"] = 9,
	["SCE_L_SPECIAL"] = 10,
	["SCE_L_TAG"] = 2,
	["SCE_L_TAG2"] = 5,
	["SCE_L_VERBATIM"] = 8,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexLaTeX.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
