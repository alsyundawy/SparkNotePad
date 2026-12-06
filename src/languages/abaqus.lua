local L = {}

L.lexer = "abaqus"

L.singleLineComment = ""

L.extensions = {
	"inp",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 5,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
	},
	["PROCESSORS"] = {
		id = 7,
		fgColor = rgb(0x8000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["STARCOMMAND"] = {
		id = 10,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
	},
	["ARGUMENT"] = {
		id = 11,
		fgColor = rgb(0x8800FF),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Abaqus input deck uses card/star section syntax without fixed keyword table in this profile."
L.styleMap = {
	["SCE_ABAQUS_ARGUMENT"] = 11,
	["SCE_ABAQUS_COMMENT"] = 1,
	["SCE_ABAQUS_DEFAULT"] = 0,
	["SCE_ABAQUS_NUMBER"] = 3,
	["SCE_ABAQUS_OPERATOR"] = 5,
	["SCE_ABAQUS_PROCESSOR"] = 7,
	["SCE_ABAQUS_STARCOMMAND"] = 10,
	["SCE_ABAQUS_STRING"] = 4,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAbaqus.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
