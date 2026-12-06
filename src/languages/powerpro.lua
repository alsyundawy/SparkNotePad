local L = {}

L.lexer = "powerpro"

L.singleLineComment = "; "

L.extensions = {
	"powerpro",
}

L.mimeTypes = {
	"text/x-powerpro",
}

L.keywords = {
	[0] = "if else endif for endfor local static global function quit wait do win exec",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTBLOCK"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD4"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DOUBLEQUOTEDSTRING"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SINGLEQUOTEDSTRING"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LINECONTINUE"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VERBATIM"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ALTQUOTE"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION"] = {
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
	["SCE_POWERPRO_ALTQUOTE"] = 15,
	["SCE_POWERPRO_COMMENTBLOCK"] = 1,
	["SCE_POWERPRO_COMMENTLINE"] = 2,
	["SCE_POWERPRO_DEFAULT"] = 0,
	["SCE_POWERPRO_DOUBLEQUOTEDSTRING"] = 8,
	["SCE_POWERPRO_FUNCTION"] = 16,
	["SCE_POWERPRO_IDENTIFIER"] = 12,
	["SCE_POWERPRO_LINECONTINUE"] = 10,
	["SCE_POWERPRO_NUMBER"] = 3,
	["SCE_POWERPRO_OPERATOR"] = 11,
	["SCE_POWERPRO_SINGLEQUOTEDSTRING"] = 9,
	["SCE_POWERPRO_STRINGEOL"] = 13,
	["SCE_POWERPRO_VERBATIM"] = 14,
	["SCE_POWERPRO_WORD"] = 4,
	["SCE_POWERPRO_WORD2"] = 5,
	["SCE_POWERPRO_WORD3"] = 6,
	["SCE_POWERPRO_WORD4"] = 7,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexPowerPro.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
