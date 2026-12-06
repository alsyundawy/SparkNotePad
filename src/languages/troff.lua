local L = {}

L.lexer = "troff"

L.singleLineComment = ".\" "

L.extensions = {
	"tr",
	"roff",
	"man",
}

L.keywords = {
	[0] = "TH SH SS PP LP IP TP HP RS RE B I BI BR IB RB IR RI SM SB",
	[1] = "so ps ft vs in ll ls ti nf fi ce br sp",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_TROFF_COMMAND"] = 2,
	["SCE_TROFF_COMMENT"] = 6,
	["SCE_TROFF_DEFAULT"] = 0,
	["SCE_TROFF_ESCAPE_COLOUR"] = 12,
	["SCE_TROFF_ESCAPE_DEVICE"] = 26,
	["SCE_TROFF_ESCAPE_DRAW"] = 19,
	["SCE_TROFF_ESCAPE_ENV"] = 14,
	["SCE_TROFF_ESCAPE_FONT"] = 10,
	["SCE_TROFF_ESCAPE_GLYPH"] = 13,
	["SCE_TROFF_ESCAPE_HEIGHT"] = 21,
	["SCE_TROFF_ESCAPE_ISVALID"] = 18,
	["SCE_TROFF_ESCAPE_MACRO"] = 9,
	["SCE_TROFF_ESCAPE_MOVE"] = 20,
	["SCE_TROFF_ESCAPE_NOMOVE"] = 27,
	["SCE_TROFF_ESCAPE_NUMBER"] = 11,
	["SCE_TROFF_ESCAPE_OVERSTRIKE"] = 22,
	["SCE_TROFF_ESCAPE_SIZE"] = 16,
	["SCE_TROFF_ESCAPE_SLANT"] = 23,
	["SCE_TROFF_ESCAPE_STRING"] = 8,
	["SCE_TROFF_ESCAPE_SUPPRESSION"] = 15,
	["SCE_TROFF_ESCAPE_TRANSPARENT"] = 17,
	["SCE_TROFF_ESCAPE_VSPACING"] = 25,
	["SCE_TROFF_ESCAPE_WIDTH"] = 24,
	["SCE_TROFF_IGNORE"] = 7,
	["SCE_TROFF_NUMBER"] = 3,
	["SCE_TROFF_OPERATOR"] = 4,
	["SCE_TROFF_REQUEST"] = 1,
	["SCE_TROFF_STRING"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexTroff.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
