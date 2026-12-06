local L = {}

L.lexer = "x12"

L.extensions = {
	"x12",
	"edi835",
}

L.mimeTypes = {
	"application/x-x12",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BAD"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ENVELOPE"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["FUNCTIONGROUP"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRANSACTIONSET"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEGMENTHEADER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEGMENTEND"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEP ELEMENT"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEP SUBELEMENT"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "ANSI X12 EDI segments are tag-delimited (0 wordListSets)."
L.styleMap = {
	["SCE_X12_BAD"] = 1,
	["SCE_X12_DEFAULT"] = 0,
	["SCE_X12_ENVELOPE"] = 2,
	["SCE_X12_FUNCTIONGROUP"] = 3,
	["SCE_X12_SEGMENTEND"] = 6,
	["SCE_X12_SEGMENTHEADER"] = 5,
	["SCE_X12_SEP_ELEMENT"] = 7,
	["SCE_X12_SEP_SUBELEMENT"] = 8,
	["SCE_X12_TRANSACTIONSET"] = 4,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexX12.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
