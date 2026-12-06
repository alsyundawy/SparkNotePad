local L = {}

L.lexer = "cpp"

L.singleLineComment = "// "

L.extensions = {
	"cs",
}

L.keywords = {
	[0] = "abstract add alias as ascending async await base break case catch checked continue default delegate descending do dynamic else event explicit extern false finally fixed for foreach from get global goto group if implicit in interface internal into is join let lock namespace new null object operator orderby out override params partial private protected public readonly ref remove return sealed select set sizeof stackalloc switch this throw true try typeof unchecked unsafe using value virtual where while yield",
	[1] = "bool byte char class const decimal double enum float int long sbyte short static string struct uint ulong ushort var void",
}

L.styles = {
	["PREPROCESSOR"] = {
		id = 9,
		fgColor = rgb(0x804000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["INSTRUCTION WORD"] = {
		id = 5,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["TYPE WORD"] = {
		id = 16,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 4,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 7,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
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
		fontStyle = 1,
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT LINE"] = {
		id = 2,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT DOC"] = {
		id = 3,
		fgColor = rgb(0x008080),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT LINE DOC"] = {
		id = 15,
		fgColor = rgb(0x008080),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT DOC KEYWORD"] = {
		id = 17,
		fgColor = rgb(0x008080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["COMMENT DOC KEYWORD ERROR"] = {
		id = 18,
		fgColor = rgb(0x008080),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR COMMENT"] = {
		id = 23,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["PREPROCESSOR COMMENT DOC"] = {
		id = 24,
		fgColor = rgb(0x008080),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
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
