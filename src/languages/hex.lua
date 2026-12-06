local L = {}

L.lexer = "ihex"

L.singleLineComment = "; "

L.extensions = {
	"hex",
	"bin",
}

L.keywords = {
	[0] = "OFFSET BYTES ASCII DATA CHECKSUM RECORD TYPE",
	[1] = "START END EXTENDED LINEAR SEGMENT",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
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
