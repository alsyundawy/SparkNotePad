local L = {}

L.lexer = "metapost"

L.singleLineComment = "% "

L.extensions = {
	"mp",
	"mpost",
}

L.mimeTypes = {
	"text/x-metapost",
}

L.keywords = {
	[0] = "beginfig endfig def vardef enddef for endfor if else fi draw fill pickup pen pencircle path pair numeric picture transform",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SPECIAL"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["GROUP"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYMBOL"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TEXT"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["EXTRA"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_METAPOST_COMMAND"] = 4,
	["SCE_METAPOST_DEFAULT"] = 0,
	["SCE_METAPOST_EXTRA"] = 6,
	["SCE_METAPOST_GROUP"] = 2,
	["SCE_METAPOST_SPECIAL"] = 1,
	["SCE_METAPOST_SYMBOL"] = 3,
	["SCE_METAPOST_TEXT"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMetapost.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
