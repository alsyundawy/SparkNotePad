local L = {}

L.lexer = "mssql"

L.singleLineComment = "-- "

L.extensions = {
	"tsql",
}

L.mimeTypes = {
	"application/x-mssql",
}

L.keywords = {
	[0] = "and as begin by create declare distinct drop else end exists from go if in insert into is inner \\",
	[1] = "char int",
	[2] = "sysobjects",
	[3] = "error",
	[4] = "ascii char object_id",
	[5] = "sp_fulltext_database",
	[6] = "intersect",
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
	["LINE COMMENT"] = {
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
	["IDENTIFIER"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VARIABLE"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COLUMN NAME"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STATEMENT"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATATYPE"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYSTABLE"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["GLOBAL VARIABLE"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTION"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STORED PROCEDURE"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT PREF DATATYPE"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COLUMN NAME 2"] = {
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
	["SCE_MSSQL_COLUMN_NAME"] = 8,
	["SCE_MSSQL_COLUMN_NAME_2"] = 16,
	["SCE_MSSQL_COMMENT"] = 1,
	["SCE_MSSQL_DATATYPE"] = 10,
	["SCE_MSSQL_DEFAULT"] = 0,
	["SCE_MSSQL_DEFAULT_PREF_DATATYPE"] = 15,
	["SCE_MSSQL_FUNCTION"] = 13,
	["SCE_MSSQL_GLOBAL_VARIABLE"] = 12,
	["SCE_MSSQL_IDENTIFIER"] = 6,
	["SCE_MSSQL_LINE_COMMENT"] = 2,
	["SCE_MSSQL_NUMBER"] = 3,
	["SCE_MSSQL_OPERATOR"] = 5,
	["SCE_MSSQL_STATEMENT"] = 9,
	["SCE_MSSQL_STORED_PROCEDURE"] = 14,
	["SCE_MSSQL_STRING"] = 4,
	["SCE_MSSQL_SYSTABLE"] = 11,
	["SCE_MSSQL_VARIABLE"] = 7,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMSSQL.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
