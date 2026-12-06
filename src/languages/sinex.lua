local L = {}

L.lexer = "sinex"

L.singleLineComment = "* "

L.extensions = {
	"snx",
}

L.mimeTypes = {
	"text/x-sinex",
}

L.keywords = {
	[0] = "+FILE/REFERENCE -FILE/REFERENCE +SOLUTION/EPOCHS -SOLUTION/EPOCHS %ENDSNX",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BLOCK START"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BLOCK END"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_SINEX_BLOCK_END"] = 3,
	["SCE_SINEX_BLOCK_START"] = 2,
	["SCE_SINEX_COMMENTLINE"] = 1,
	["SCE_SINEX_DATE"] = 4,
	["SCE_SINEX_DEFAULT"] = 0,
	["SCE_SINEX_NUMBER"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSINEX.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
