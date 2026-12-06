local L = {}

L.lexer = "diff"

L.extensions = {
	"diff",
	"patch",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 2,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["HEADER"] = {
		id = 3,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["POSITION"] = {
		id = 4,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["DELETED"] = {
		id = 5,
		fgColor = rgb(0x808040),
		bgColor = rgb(0xFFFFFF),
	},
	["ADDED"] = {
		id = 6,
		fgColor = rgb(0x0080FF),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Unified diff format has no reserved keyword sets (0 wordListSets)."
L.styleMap = {
	["SCE_DIFF_ADDED"] = 6,
	["SCE_DIFF_CHANGED"] = 7,
	["SCE_DIFF_COMMAND"] = 2,
	["SCE_DIFF_COMMENT"] = 1,
	["SCE_DIFF_DEFAULT"] = 0,
	["SCE_DIFF_DELETED"] = 5,
	["SCE_DIFF_HEADER"] = 3,
	["SCE_DIFF_PATCH_ADD"] = 8,
	["SCE_DIFF_PATCH_DELETE"] = 9,
	["SCE_DIFF_POSITION"] = 4,
	["SCE_DIFF_REMOVED_PATCH_ADD"] = 10,
	["SCE_DIFF_REMOVED_PATCH_DELETE"] = 11,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexDiff.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
