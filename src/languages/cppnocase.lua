local L = {}

L.lexer = "cppnocase"

L.singleLineComment = "// "

L.extensions = {
	"cppnocase",
}

L.mimeTypes = {
	"text/x-c++src",
}

L.keywords = {
	[0] = "alignof auto bool break case catch char class const constexpr continue default delete do double else enum explicit extern false float for friend goto if inline int long namespace new noexcept nullptr operator private protected public register return short signed sizeof static struct switch template this throw true try typedef typename union unsigned using virtual void volatile while",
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
	["COMMENTDOC"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UUID"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VERBATIM"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGEX"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEDOC"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOCKEYWORD"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOCKEYWORDERROR"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["GLOBALCLASS"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGRAW"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLEVERBATIM"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HASHQUOTEDSTRING"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSORCOMMENT"] = {
		id = 23,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSORCOMMENTDOC"] = {
		id = 24,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USERLITERAL"] = {
		id = 25,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TASKMARKER"] = {
		id = 26,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ESCAPESEQUENCE"] = {
		id = 27,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_C_CHARACTER"] = 7,
	["SCE_C_COMMENT"] = 1,
	["SCE_C_COMMENTDOC"] = 3,
	["SCE_C_COMMENTDOCKEYWORD"] = 17,
	["SCE_C_COMMENTDOCKEYWORDERROR"] = 18,
	["SCE_C_COMMENTLINE"] = 2,
	["SCE_C_COMMENTLINEDOC"] = 15,
	["SCE_C_DEFAULT"] = 0,
	["SCE_C_ESCAPESEQUENCE"] = 27,
	["SCE_C_GLOBALCLASS"] = 19,
	["SCE_C_HASHQUOTEDSTRING"] = 22,
	["SCE_C_IDENTIFIER"] = 11,
	["SCE_C_NUMBER"] = 4,
	["SCE_C_OPERATOR"] = 10,
	["SCE_C_PREPROCESSOR"] = 9,
	["SCE_C_PREPROCESSORCOMMENT"] = 23,
	["SCE_C_PREPROCESSORCOMMENTDOC"] = 24,
	["SCE_C_REGEX"] = 14,
	["SCE_C_STRING"] = 6,
	["SCE_C_STRINGEOL"] = 12,
	["SCE_C_STRINGRAW"] = 20,
	["SCE_C_TASKMARKER"] = 26,
	["SCE_C_TRIPLEVERBATIM"] = 21,
	["SCE_C_USERLITERAL"] = 25,
	["SCE_C_UUID"] = 8,
	["SCE_C_VERBATIM"] = 13,
	["SCE_C_WORD"] = 5,
	["SCE_C_WORD2"] = 16,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCPP.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
