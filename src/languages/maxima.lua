local L = {}

L.lexer = "maxima"

L.singleLineComment = "/* "

L.extensions = {
	"mac",
	"wxm",
}

L.mimeTypes = {
	"text/x-maxima",
}

L.keywords = {
}

L.styles = {
	["OPERATOR"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMANDENDING"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VARIABLE"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UNKNOWN"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Maxima lexer in Lexilla defines 0 wordListSets."
L.styleMap = {
	["SCE_MAXIMA_COMMAND"] = 5,
	["SCE_MAXIMA_COMMANDENDING"] = 1,
	["SCE_MAXIMA_COMMENT"] = 2,
	["SCE_MAXIMA_NUMBER"] = 3,
	["SCE_MAXIMA_OPERATOR"] = 0,
	["SCE_MAXIMA_STRING"] = 4,
	["SCE_MAXIMA_UNKNOWN"] = 7,
	["SCE_MAXIMA_VARIABLE"] = 6,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMaxima.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
