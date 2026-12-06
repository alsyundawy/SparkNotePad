local L = {}

L.lexer = "abl"

L.singleLineComment = "// "

L.extensions = {
	"abl",
	"cls",
	"w",
}

L.mimeTypes = {
	"text/x-abl",
}

L.keywords = {
	[0] = "as define display message name object progress run using variable visible",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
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
	["BLOCK"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["END"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TASKMARKER"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LINECOMMENT"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ANNOTATION"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TYPEDANNOTATION"] = {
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
	["SCE_ABL_ANNOTATION"] = 13,
	["SCE_ABL_BLOCK"] = 8,
	["SCE_ABL_CHARACTER"] = 4,
	["SCE_ABL_COMMENT"] = 10,
	["SCE_ABL_DEFAULT"] = 0,
	["SCE_ABL_END"] = 9,
	["SCE_ABL_IDENTIFIER"] = 7,
	["SCE_ABL_LINECOMMENT"] = 12,
	["SCE_ABL_NUMBER"] = 1,
	["SCE_ABL_OPERATOR"] = 6,
	["SCE_ABL_PREPROCESSOR"] = 5,
	["SCE_ABL_STRING"] = 3,
	["SCE_ABL_TASKMARKER"] = 11,
	["SCE_ABL_TYPEDANNOTATION"] = 14,
	["SCE_ABL_WORD"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexProgress.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
