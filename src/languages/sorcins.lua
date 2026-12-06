local L = {}

L.lexer = "sorcins"

L.singleLineComment = "; "

L.extensions = {
	"sorc",
}

L.mimeTypes = {
	"text/x-sorcus",
}

L.keywords = {
	[0] = "PROGRAM END DEF SET CALL GOTO IF ELSE RETURN",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PARAMETER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CONSTANT"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_SORCUS_COMMAND"] = 1,
	["SCE_SORCUS_COMMENTLINE"] = 3,
	["SCE_SORCUS_CONSTANT"] = 9,
	["SCE_SORCUS_DEFAULT"] = 0,
	["SCE_SORCUS_IDENTIFIER"] = 6,
	["SCE_SORCUS_NUMBER"] = 8,
	["SCE_SORCUS_OPERATOR"] = 7,
	["SCE_SORCUS_PARAMETER"] = 2,
	["SCE_SORCUS_STRING"] = 4,
	["SCE_SORCUS_STRINGEOL"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSorcus.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
