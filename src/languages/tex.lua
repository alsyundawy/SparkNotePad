local L = {}

L.lexer = "tex"

L.singleLineComment = "% "

L.extensions = {
	"tex",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SPECIAL"] = {
		id = 1,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["GROUP"] = {
		id = 2,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["SYMBOL"] = {
		id = 3,
		fgColor = rgb(0x800000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 4,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["TEXT"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "TeX commands are parsed by prefix without fixed keyword set in this profile."
L.styleMap = {
	["SCE_TEX_COMMAND"] = 4,
	["SCE_TEX_DEFAULT"] = 0,
	["SCE_TEX_GROUP"] = 2,
	["SCE_TEX_SPECIAL"] = 1,
	["SCE_TEX_SYMBOL"] = 3,
	["SCE_TEX_TEXT"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexTeX.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
