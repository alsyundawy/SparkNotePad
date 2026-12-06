local L = {}

L.lexer = "powerbasic"

L.singleLineComment = "' "

L.extensions = {
	"bas",
	"pb",
}

L.mimeTypes = {
	"text/x-powerbasic",
}

L.keywords = {
	[0] = "FUNCTION SUB END IF THEN ELSE ELSEIF FOR NEXT DO LOOP WHILE WEND SELECT CASE AS INTEGER LONG SINGLE DOUBLE STRING LOCAL GLOBAL DIM STATIC",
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
	["CONSTANT"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ASM"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_B_ASM"] = 14,
	["SCE_B_COMMENT"] = 1,
	["SCE_B_CONSTANT"] = 13,
	["SCE_B_DATE"] = 8,
	["SCE_B_DEFAULT"] = 0,
	["SCE_B_IDENTIFIER"] = 7,
	["SCE_B_KEYWORD"] = 3,
	["SCE_B_NUMBER"] = 2,
	["SCE_B_OPERATOR"] = 6,
	["SCE_B_PREPROCESSOR"] = 5,
	["SCE_B_STRING"] = 4,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexPB.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
