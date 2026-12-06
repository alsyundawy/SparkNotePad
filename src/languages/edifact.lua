local L = {}

L.lexer = "edifact"

L.extensions = {
	"edi",
	"edifact",
}

L.mimeTypes = {
	"application/edifact",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEGMENTSTART"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEGMENTEND"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEP ELEMENT"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SEP COMPOSITE"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UNA"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["UNH"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BADSEGMENT"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "EDI syntax uses segment tags rather than word lists (0 wordListSets)."
L.styleMap = {
	["SCE_EDI_BADSEGMENT"] = 8,
	["SCE_EDI_DEFAULT"] = 0,
	["SCE_EDI_SEGMENTEND"] = 2,
	["SCE_EDI_SEGMENTSTART"] = 1,
	["SCE_EDI_SEP_COMPOSITE"] = 4,
	["SCE_EDI_SEP_ELEMENT"] = 3,
	["SCE_EDI_UNA"] = 6,
	["SCE_EDI_UNH"] = 7,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexEDIFACT.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
