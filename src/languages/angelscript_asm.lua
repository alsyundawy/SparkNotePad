local L = {}

L.lexer = "as"

L.singleLineComment = "# "

L.extensions = {
	"s86",
}

L.mimeTypes = {
	"text/x-gas",
}

L.keywords = {
	[0] = ".text .data .bss .globl .section .align .byte .word .long .quad mov add sub jmp call ret",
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
	["STRING"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CPUINSTRUCTION"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MATHINSTRUCTION"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGISTER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIRECTIVE"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIRECTIVEOPERAND"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTBLOCK"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["EXTINSTRUCTION"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDIRECTIVE"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGBACKQUOTE"] = {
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
	["SCE_ASM_CHARACTER"] = 12,
	["SCE_ASM_COMMENT"] = 1,
	["SCE_ASM_COMMENTBLOCK"] = 11,
	["SCE_ASM_COMMENTDIRECTIVE"] = 15,
	["SCE_ASM_CPUINSTRUCTION"] = 6,
	["SCE_ASM_DEFAULT"] = 0,
	["SCE_ASM_DIRECTIVE"] = 9,
	["SCE_ASM_DIRECTIVEOPERAND"] = 10,
	["SCE_ASM_EXTINSTRUCTION"] = 14,
	["SCE_ASM_IDENTIFIER"] = 5,
	["SCE_ASM_MATHINSTRUCTION"] = 7,
	["SCE_ASM_NUMBER"] = 2,
	["SCE_ASM_OPERATOR"] = 4,
	["SCE_ASM_REGISTER"] = 8,
	["SCE_ASM_STRING"] = 3,
	["SCE_ASM_STRINGBACKQUOTE"] = 16,
	["SCE_ASM_STRINGEOL"] = 13,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAsm.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
