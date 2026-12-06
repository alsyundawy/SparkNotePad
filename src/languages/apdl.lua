local L = {}

L.lexer = "apdl"

L.singleLineComment = "! "

L.extensions = {
	"apdl",
	"cdb",
}

L.mimeTypes = {
	"text/x-apdl",
}

L.keywords = {
	[0] = "/PREP7 /SOLU /POST1 /EXIT *DO *ENDDO *IF *ELSE *ENDIF *SET *GET FINISH",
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
	["COMMENTBLOCK"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PROCESSOR"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SLASHCOMMAND"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STARCOMMAND"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ARGUMENT"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_APDL_ARGUMENT"] = 11,
	["SCE_APDL_COMMAND"] = 8,
	["SCE_APDL_COMMENT"] = 1,
	["SCE_APDL_COMMENTBLOCK"] = 2,
	["SCE_APDL_DEFAULT"] = 0,
	["SCE_APDL_FUNCTION"] = 12,
	["SCE_APDL_NUMBER"] = 3,
	["SCE_APDL_OPERATOR"] = 5,
	["SCE_APDL_PROCESSOR"] = 7,
	["SCE_APDL_SLASHCOMMAND"] = 9,
	["SCE_APDL_STARCOMMAND"] = 10,
	["SCE_APDL_STRING"] = 4,
	["SCE_APDL_WORD"] = 6,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAPDL.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
