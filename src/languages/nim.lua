local L = {}

L.lexer = "nim"

L.singleLineComment = "# "

L.extensions = {
	"nims",
	"nimble",
}

L.mimeTypes = {
	"text/x-nim",
}

L.keywords = {
	[0] = "else end if let proc",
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
	["COMMENTDOC"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINEDOC"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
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
	["WORD"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLE"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLEDOUBLE"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BACKTICKS"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCNAME"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMERROR"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_NIM_BACKTICKS"] = 11,
	["SCE_NIM_CHARACTER"] = 7,
	["SCE_NIM_COMMENT"] = 1,
	["SCE_NIM_COMMENTDOC"] = 2,
	["SCE_NIM_COMMENTLINE"] = 3,
	["SCE_NIM_COMMENTLINEDOC"] = 4,
	["SCE_NIM_DEFAULT"] = 0,
	["SCE_NIM_FUNCNAME"] = 12,
	["SCE_NIM_IDENTIFIER"] = 16,
	["SCE_NIM_NUMBER"] = 5,
	["SCE_NIM_NUMERROR"] = 14,
	["SCE_NIM_OPERATOR"] = 15,
	["SCE_NIM_STRING"] = 6,
	["SCE_NIM_STRINGEOL"] = 13,
	["SCE_NIM_TRIPLE"] = 9,
	["SCE_NIM_TRIPLEDOUBLE"] = 10,
	["SCE_NIM_WORD"] = 8,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexNim.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
