local L = {}

L.lexer = "clarionnocase"

L.singleLineComment = "! "

L.extensions = {
	"clwnocase",
}

L.mimeTypes = {
	"text/x-clarion",
}

L.keywords = {
	[0] = "PROGRAM MAP CODE DATA PROCEDURE FUNCTION MODULE END IF ELSIF ELSE LOOP WHILE CASE OF RETURN",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LABEL"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["INTEGER CONSTANT"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REAL CONSTANT"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PICTURE STRING"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMPILER DIRECTIVE"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["RUNTIME EXPRESSIONS"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BUILTIN PROCEDURES FUNCTION"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRUCTURE DATA TYPE"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ATTRIBUTE"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STANDARD EQUATE"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ERROR"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEPRECATED"] = {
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
	["SCE_CLW_ATTRIBUTE"] = 13,
	["SCE_CLW_BUILTIN_PROCEDURES_FUNCTION"] = 11,
	["SCE_CLW_COMMENT"] = 2,
	["SCE_CLW_COMPILER_DIRECTIVE"] = 9,
	["SCE_CLW_DEFAULT"] = 0,
	["SCE_CLW_DEPRECATED"] = 16,
	["SCE_CLW_ERROR"] = 15,
	["SCE_CLW_INTEGER_CONSTANT"] = 5,
	["SCE_CLW_KEYWORD"] = 8,
	["SCE_CLW_LABEL"] = 1,
	["SCE_CLW_PICTURE_STRING"] = 7,
	["SCE_CLW_REAL_CONSTANT"] = 6,
	["SCE_CLW_RUNTIME_EXPRESSIONS"] = 10,
	["SCE_CLW_STANDARD_EQUATE"] = 14,
	["SCE_CLW_STRING"] = 3,
	["SCE_CLW_STRUCTURE_DATA_TYPE"] = 12,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCLW.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
