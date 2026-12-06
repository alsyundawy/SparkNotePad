local L = {}

L.lexer = "PL/M"

L.singleLineComment = "/* "

L.extensions = {
	"plm",
}

L.mimeTypes = {
	"text/x-plm",
}

L.keywords = {
	[0] = "DECLARE DO ELSE END GOTO IF PROCEDURE RETURN THEN WHILE BYTE ADDRESS",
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
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CONTROL"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_PLM_COMMENT"] = 1,
	["SCE_PLM_CONTROL"] = 6,
	["SCE_PLM_DEFAULT"] = 0,
	["SCE_PLM_IDENTIFIER"] = 4,
	["SCE_PLM_KEYWORD"] = 7,
	["SCE_PLM_NUMBER"] = 3,
	["SCE_PLM_OPERATOR"] = 5,
	["SCE_PLM_STRING"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexPLM.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
