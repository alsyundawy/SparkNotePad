local L = {}

L.lexer = "DMAP"

L.singleLineComment = "$ "

L.extensions = {
	"dmap",
}

L.mimeTypes = {
	"text/x-dmap",
}

L.keywords = {
	[0] = "ALTER COMPILE DMAP DO ELSE ENDIF ENDDO IF RETURN SUBDMAP TYPE",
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
	["NUMBER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING1"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING2"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD2"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD3"] = {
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
	["SCE_DMAP_COMMENT"] = 1,
	["SCE_DMAP_DEFAULT"] = 0,
	["SCE_DMAP_IDENTIFIER"] = 7,
	["SCE_DMAP_NUMBER"] = 2,
	["SCE_DMAP_OPERATOR"] = 6,
	["SCE_DMAP_STRING1"] = 3,
	["SCE_DMAP_STRING2"] = 4,
	["SCE_DMAP_STRINGEOL"] = 5,
	["SCE_DMAP_WORD"] = 8,
	["SCE_DMAP_WORD2"] = 9,
	["SCE_DMAP_WORD3"] = 10,
	["SCE_F_NUMBER"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexDMAP.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
