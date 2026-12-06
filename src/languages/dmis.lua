local L = {}

L.lexer = "DMIS"

L.singleLineComment = "$$ "

L.extensions = {
	"dmi",
	"dmis",
}

L.mimeTypes = {
	"text/x-dmis",
}

L.keywords = {
	[0] = "DMISMD ENDFIL FEAT MODE OUTSET UNITS DECALL",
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
	["KEYWORD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MAJORWORD"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MINORWORD"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UNSUPPORTED MAJOR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UNSUPPORTED MINOR"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LABEL"] = {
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
	["SCE_DMIS_COMMENT"] = 1,
	["SCE_DMIS_DEFAULT"] = 0,
	["SCE_DMIS_KEYWORD"] = 4,
	["SCE_DMIS_LABEL"] = 9,
	["SCE_DMIS_MAJORWORD"] = 5,
	["SCE_DMIS_MINORWORD"] = 6,
	["SCE_DMIS_NUMBER"] = 3,
	["SCE_DMIS_STRING"] = 2,
	["SCE_DMIS_UNSUPPORTED_MAJOR"] = 7,
	["SCE_DMIS_UNSUPPORTED_MINOR"] = 8,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexDMIS.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
