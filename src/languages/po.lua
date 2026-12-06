local L = {}

L.lexer = "po"

L.singleLineComment = "# "

L.extensions = {
	"po",
	"pot",
}

L.keywords = {
	[0] = "msgid msgid_plural msgstr msgctxt fuzzy",
	[1] = "c-format python-format qt-format php-format",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_PO_COMMENT"] = 1,
	["SCE_PO_DEFAULT"] = 0,
	["SCE_PO_ERROR"] = 15,
	["SCE_PO_FLAGS"] = 11,
	["SCE_PO_FUZZY"] = 8,
	["SCE_PO_MSGCTXT"] = 6,
	["SCE_PO_MSGCTXT_TEXT"] = 7,
	["SCE_PO_MSGCTXT_TEXT_EOL"] = 14,
	["SCE_PO_MSGID"] = 2,
	["SCE_PO_MSGID_TEXT"] = 3,
	["SCE_PO_MSGID_TEXT_EOL"] = 12,
	["SCE_PO_MSGSTR"] = 4,
	["SCE_PO_MSGSTR_TEXT"] = 5,
	["SCE_PO_MSGSTR_TEXT_EOL"] = 13,
	["SCE_PO_PROGRAMMER_COMMENT"] = 9,
	["SCE_PO_REFERENCE"] = 10,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexPO.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
