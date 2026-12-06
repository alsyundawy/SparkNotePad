local L = {}

L.lexer = "asy"

L.singleLineComment = "// "

L.extensions = {
	"asy",
}

L.mimeTypes = {
	"text/x-asymptote",
}

L.keywords = {
	[0] = "import include real int pair triple path pen draw fill label shipout struct for if else return",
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
	["STRING"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEDOC"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_ASY_CHARACTER"] = 6,
	["SCE_ASY_COMMENT"] = 1,
	["SCE_ASY_COMMENTLINE"] = 2,
	["SCE_ASY_COMMENTLINEDOC"] = 10,
	["SCE_ASY_DEFAULT"] = 0,
	["SCE_ASY_IDENTIFIER"] = 8,
	["SCE_ASY_NUMBER"] = 3,
	["SCE_ASY_OPERATOR"] = 7,
	["SCE_ASY_STRING"] = 5,
	["SCE_ASY_STRINGEOL"] = 9,
	["SCE_ASY_WORD"] = 4,
	["SCE_ASY_WORD2"] = 11,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexASY.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
