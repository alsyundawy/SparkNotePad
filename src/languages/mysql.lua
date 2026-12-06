local L = {}

L.lexer = "mysql"

L.singleLineComment = "-- "

L.extensions = {
	"mysql",
}

L.mimeTypes = {
	"application/x-mysql",
}

L.keywords = {
	[0] = "select",
	[1] = "in",
	[2] = "object",
	[3] = "function",
	[4] = "known",
	[5] = "procedure",
	[6] = "user1",
	[7] = "user2",
	[8] = "user3",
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
	["VARIABLE"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYSTEMVARIABLE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KNOWNSYSTEMVARIABLE"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MAJORKEYWORD"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATABASEOBJECT"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PROCEDUREKEYWORD"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SQSTRING"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DQSTRING"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["QUOTEDIDENTIFIER"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER1"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER2"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["USER3"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HIDDENCOMMAND"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PLACEHOLDER"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_MYSQL_COMMENT"] = 1,
	["SCE_MYSQL_COMMENTLINE"] = 2,
	["SCE_MYSQL_DATABASEOBJECT"] = 9,
	["SCE_MYSQL_DEFAULT"] = 0,
	["SCE_MYSQL_DQSTRING"] = 13,
	["SCE_MYSQL_FUNCTION"] = 15,
	["SCE_MYSQL_HIDDENCOMMAND"] = 21,
	["SCE_MYSQL_IDENTIFIER"] = 16,
	["SCE_MYSQL_KEYWORD"] = 8,
	["SCE_MYSQL_KNOWNSYSTEMVARIABLE"] = 5,
	["SCE_MYSQL_MAJORKEYWORD"] = 7,
	["SCE_MYSQL_NUMBER"] = 6,
	["SCE_MYSQL_OPERATOR"] = 14,
	["SCE_MYSQL_PLACEHOLDER"] = 22,
	["SCE_MYSQL_PROCEDUREKEYWORD"] = 10,
	["SCE_MYSQL_QUOTEDIDENTIFIER"] = 17,
	["SCE_MYSQL_SQSTRING"] = 12,
	["SCE_MYSQL_SYSTEMVARIABLE"] = 4,
	["SCE_MYSQL_USER1"] = 18,
	["SCE_MYSQL_USER2"] = 19,
	["SCE_MYSQL_USER3"] = 20,
	["SCE_MYSQL_VARIABLE"] = 3,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMySQL.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
