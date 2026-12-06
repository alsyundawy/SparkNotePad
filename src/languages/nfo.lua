local L = {}

L.lexer = "null"

L.extensions = {
	"nfo",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 32,
		fgColor = rgb(0x2E2E2E),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Plain DOS ASCII art uses null lexer (0 wordListSets)."
L.styleMap = {
	["SCE_STYLE_DEFAULT"] = 0,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexNull.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
