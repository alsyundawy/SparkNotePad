local L = {}

L.lexer = "indent"

L.extensions = {
	"indent",
}

L.mimeTypes = {
	"text/plain",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Indentation-only folding lexer uses 0 wordListSets."
L.styleMap = {
	["SCE_STYLE_DEFAULT"] = 0,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexIndent.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
