local L = {}

L.lexer = "sas"

L.singleLineComment = "* "

L.extensions = {
	"sas",
}

L.mimeTypes = {
	"text/x-sas",
}

L.keywords = {
	[0] = "DATA PROC RUN QUIT SET MERGE BY WHERE IF THEN ELSE DO END OUTPUT SORT PRINT MEANS FREQ SQL CREATE SELECT FROM GROUP ORDER",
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
	["COMMENTLINE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTBLOCK"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MACRO"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MACRO KEYWORD"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BLOCK KEYWORD"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MACRO FUNCTION"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STATEMENT"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_R_OPERATOR"] = 8,
	["SCE_SAS_BLOCK_KEYWORD"] = 13,
	["SCE_SAS_COMMENT"] = 1,
	["SCE_SAS_COMMENTBLOCK"] = 3,
	["SCE_SAS_COMMENTLINE"] = 2,
	["SCE_SAS_DEFAULT"] = 0,
	["SCE_SAS_IDENTIFIER"] = 6,
	["SCE_SAS_MACRO"] = 11,
	["SCE_SAS_MACRO_FUNCTION"] = 14,
	["SCE_SAS_MACRO_KEYWORD"] = 12,
	["SCE_SAS_NUMBER"] = 4,
	["SCE_SAS_OPERATOR"] = 5,
	["SCE_SAS_STATEMENT"] = 15,
	["SCE_SAS_STRING"] = 7,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSAS.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
