local L = {}

L.lexer = "smalltalk"

L.extensions = {
	"st",
}

L.keywords = {
	[0] = "ifTrue: ifFalse: whileTrue: whileFalse: ifNil: ifNotNil: whileTrue whileFalse repeat isNil notNil",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 1,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 2,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 3,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYMBOL"] = {
		id = 4,
		fgColor = rgb(0x408080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["BINARY"] = {
		id = 5,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
	},
	["BOOL"] = {
		id = 6,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["SELF"] = {
		id = 7,
		fgColor = rgb(0x8080FF),
		bgColor = rgb(0xFFFFCC),
		fontStyle = 1,
	},
	["SUPER"] = {
		id = 8,
		fgColor = rgb(0x0080FF),
		bgColor = rgb(0xECFFEA),
		fontStyle = 1,
	},
	["NIL"] = {
		id = 9,
		fgColor = rgb(0x8080C0),
		bgColor = rgb(0xFFFFFF),
	},
	["GLOBAL"] = {
		id = 10,
		fgColor = rgb(0x800000),
		bgColor = rgb(0xFFFFFF),
	},
	["RETURN"] = {
		id = 11,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["SPECIAL"] = {
		id = 12,
		fgColor = rgb(0x808000),
		bgColor = rgb(0xFFFFFF),
	},
	["KWS END"] = {
		id = 13,
		fgColor = rgb(0x0080FF),
		bgColor = rgb(0xFFFFFF),
	},
	["ASSIGN"] = {
		id = 14,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 15,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["SPECIAL SELECTOR"] = {
		id = 16,
		fgColor = rgb(0xFF80C0),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_ST_ASSIGN"] = 14,
	["SCE_ST_BINARY"] = 5,
	["SCE_ST_BOOL"] = 6,
	["SCE_ST_CHARACTER"] = 15,
	["SCE_ST_COMMENT"] = 3,
	["SCE_ST_DEFAULT"] = 0,
	["SCE_ST_GLOBAL"] = 10,
	["SCE_ST_KWSEND"] = 13,
	["SCE_ST_NIL"] = 9,
	["SCE_ST_NUMBER"] = 2,
	["SCE_ST_RETURN"] = 11,
	["SCE_ST_SELF"] = 7,
	["SCE_ST_SPECIAL"] = 12,
	["SCE_ST_SPEC_SEL"] = 16,
	["SCE_ST_STRING"] = 1,
	["SCE_ST_SUPER"] = 8,
	["SCE_ST_SYMBOL"] = 4,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexSmalltalk.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
