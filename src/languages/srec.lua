local L = {}

L.lexer = "srec"

L.singleLineComment = "# "

L.extensions = {
	"mot",
	"srec",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["RECSTART"] = {
		id = 1,
		fgColor = rgb(0x7F0000),
		bgColor = rgb(0xFFFFFF),
	},
	["RECTYPE"] = {
		id = 2,
		fgColor = rgb(0x7F0000),
		bgColor = rgb(0xFFFFFF),
	},
	["RECTYPE_UNKNOWN"] = {
		id = 3,
		fgColor = rgb(0x7F0000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 2,
	},
	["BYTECOUNT"] = {
		id = 4,
		fgColor = rgb(0x7F7F00),
		bgColor = rgb(0xFFFFFF),
	},
	["BYTECOUNT_WRONG"] = {
		id = 5,
		fgColor = rgb(0xFFFF00),
		bgColor = rgb(0xFF0000),
	},
	["NOADDRESS"] = {
		id = 6,
		fgColor = rgb(0x7F00FF),
		bgColor = rgb(0xFFFFFF),
	},
	["DATAADDRESS"] = {
		id = 7,
		fgColor = rgb(0x007FFF),
		bgColor = rgb(0xFFFFFF),
	},
	["RECCOUNT"] = {
		id = 8,
		fgColor = rgb(0x7F00FF),
		bgColor = rgb(0xFFFFFF),
	},
	["STARTADDRESS"] = {
		id = 9,
		fgColor = rgb(0x007FFF),
		bgColor = rgb(0xFFFFFF),
	},
	["ADDRESSFIELD_UNKNOWN"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 2,
	},
	["DATA_ODD"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["DATA_EVEN"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DATA_UNKNOWN"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 2,
	},
	["DATA_EMPTY"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHECKSUM"] = {
		id = 16,
		fgColor = rgb(0x00BF00),
		bgColor = rgb(0xFFFFFF),
	},
	["CHECKSUM_WRONG"] = {
		id = 17,
		fgColor = rgb(0xFFFF00),
		bgColor = rgb(0xFF0000),
	},
	["GARBAGE"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 2,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Motorola S-Record format uses checksum record prefixes (0 wordListSets)."
L.styleMap = {
	["SCE_HEX_ADDRESSFIELD_UNKNOWN"] = 10,
	["SCE_HEX_BYTECOUNT"] = 4,
	["SCE_HEX_BYTECOUNT_WRONG"] = 5,
	["SCE_HEX_CHECKSUM"] = 16,
	["SCE_HEX_CHECKSUM_WRONG"] = 17,
	["SCE_HEX_DATAADDRESS"] = 7,
	["SCE_HEX_DATA_EMPTY"] = 15,
	["SCE_HEX_DATA_EVEN"] = 13,
	["SCE_HEX_DATA_ODD"] = 12,
	["SCE_HEX_DATA_UNKNOWN"] = 14,
	["SCE_HEX_DEFAULT"] = 0,
	["SCE_HEX_EXTENDEDADDRESS"] = 11,
	["SCE_HEX_GARBAGE"] = 18,
	["SCE_HEX_NOADDRESS"] = 6,
	["SCE_HEX_RECCOUNT"] = 8,
	["SCE_HEX_RECSTART"] = 1,
	["SCE_HEX_RECTYPE"] = 2,
	["SCE_HEX_RECTYPE_UNKNOWN"] = 3,
	["SCE_HEX_STARTADDRESS"] = 9,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexHex.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
