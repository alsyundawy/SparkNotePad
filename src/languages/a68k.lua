local L = {}

L.lexer = "a68k"

L.singleLineComment = "; "

L.extensions = {
	"s68",
	"a68",
}

L.mimeTypes = {
	"text/x-68k-asm",
}

L.keywords = {
	[0] = "MOVE MOVEQ LEA ADD SUB CMP BRA BNE BEQ BSR RTS JSR JMP NOP EQU DC DS ORG SECTION",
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
	["NUMBER DEC"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER BIN"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER HEX"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING1"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CPUINSTRUCTION"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["EXTINSTRUCTION"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGISTER"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIRECTIVE"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MACRO ARG"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LABEL"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING2"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MACRO DECLARATION"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT SPECIAL"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT DOXYGEN"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_A68K_COMMENT"] = 1,
	["SCE_A68K_COMMENT_DOXYGEN"] = 18,
	["SCE_A68K_COMMENT_SPECIAL"] = 17,
	["SCE_A68K_CPUINSTRUCTION"] = 7,
	["SCE_A68K_DEFAULT"] = 0,
	["SCE_A68K_DIRECTIVE"] = 10,
	["SCE_A68K_EXTINSTRUCTION"] = 8,
	["SCE_A68K_IDENTIFIER"] = 14,
	["SCE_A68K_LABEL"] = 12,
	["SCE_A68K_MACRO_ARG"] = 11,
	["SCE_A68K_MACRO_DECLARATION"] = 15,
	["SCE_A68K_NUMBER_BIN"] = 3,
	["SCE_A68K_NUMBER_DEC"] = 2,
	["SCE_A68K_NUMBER_HEX"] = 4,
	["SCE_A68K_OPERATOR"] = 6,
	["SCE_A68K_REGISTER"] = 9,
	["SCE_A68K_STRING1"] = 5,
	["SCE_A68K_STRING2"] = 13,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexA68k.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
