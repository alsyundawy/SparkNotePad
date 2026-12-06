local L = {}

L.lexer = "lot"

L.extensions = {
	"lot",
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
	["HEADER"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BREAK"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SET"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PASS"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FAIL"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ABORT"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Load output table lexer defines 0 wordListSets."
L.styleMap = {
	["SCE_LOT_ABORT"] = 6,
	["SCE_LOT_BREAK"] = 2,
	["SCE_LOT_DEFAULT"] = 0,
	["SCE_LOT_FAIL"] = 5,
	["SCE_LOT_HEADER"] = 1,
	["SCE_LOT_PASS"] = 4,
	["SCE_LOT_SET"] = 3,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMPT.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
