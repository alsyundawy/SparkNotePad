local L = {}

L.lexer = "cil"

L.singleLineComment = "// "

L.extensions = {
	"il",
}

L.mimeTypes = {
	"text/x-cil",
}

L.keywords = {
	[0] = ".assembly .class .method .entrypoint .locals .maxstack ldstr call ret br brtrue brfalse",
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
	["WORD"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LABEL"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_CIL_COMMENT"] = 1,
	["SCE_CIL_COMMENTLINE"] = 2,
	["SCE_CIL_DEFAULT"] = 0,
	["SCE_CIL_IDENTIFIER"] = 9,
	["SCE_CIL_LABEL"] = 7,
	["SCE_CIL_OPERATOR"] = 8,
	["SCE_CIL_STRING"] = 6,
	["SCE_CIL_STRINGEOL"] = 10,
	["SCE_CIL_WORD"] = 3,
	["SCE_CIL_WORD2"] = 4,
	["SCE_CIL_WORD3"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCIL.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
