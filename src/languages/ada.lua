local L = {}

L.lexer = "ada"

L.singleLineComment = "-- "

L.extensions = {
	"ada",
	"ads",
	"adb",
}

L.keywords = {
	[0] = "abort abs abstract accept access aliased all and array at begin body case constant declare delay delta digits do else elsif end entry exception exit for function generic goto if in interface is limited loop mod new not null of or others out overriding package pragma private procedure protected raise range record rem renames requeue return reverse select separate some subtype synchronized tagged task terminate then type until use when while with xor",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["INSTRUCTION WORD"] = {
		id = 1,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["IDENTIFIER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["DELIMITER"] = {
		id = 4,
		fgColor = rgb(0xFF8080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["CHARACTER"] = {
		id = 5,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 7,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["LABEL"] = {
		id = 9,
		fgColor = rgb(0x804000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["COMMENT LINE"] = {
		id = 10,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["ILLEGAL"] = {
		id = 11,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_ADA_CHARACTER"] = 5,
	["SCE_ADA_CHARACTEREOL"] = 6,
	["SCE_ADA_COMMENTLINE"] = 10,
	["SCE_ADA_DEFAULT"] = 0,
	["SCE_ADA_DELIMITER"] = 4,
	["SCE_ADA_IDENTIFIER"] = 2,
	["SCE_ADA_ILLEGAL"] = 11,
	["SCE_ADA_LABEL"] = 9,
	["SCE_ADA_NUMBER"] = 3,
	["SCE_ADA_STRING"] = 7,
	["SCE_ADA_STRINGEOL"] = 8,
	["SCE_ADA_WORD"] = 1,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAda.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
