local L = {}

L.lexer = "visualprolog"

L.singleLineComment = "% "

L.extensions = {
	"pro",
	"cl",
	"i",
	"pack",
	"ph",
}

L.keywords = {
	[0] = "goal namespace interface class implement open inherits supports resolve delegate monitor constants domains predicates constructors properties clauses facts",
	[1] = "guard language stdcall apicall c thiscall prolog digits if then elseif else foreach do try catch finally erroneous failure procedure determ multi nondeterm anyflow and or externally from div mod rem quot in orelse otherwise",
	[2] = "include bininclude requires orrequires if then else elseif endif error message export externally options",
	[3] = "short detail end exception withdomain",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MAJOR"] = {
		id = 1,
		fgColor = rgb(0x808000),
		bgColor = rgb(0xFFFFFF),
	},
	["MINOR"] = {
		id = 2,
		fgColor = rgb(0x333399),
		bgColor = rgb(0xFFFFFF),
	},
	["DIRECTIVE"] = {
		id = 3,
		fgColor = rgb(0x800080),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT BLOCK"] = {
		id = 4,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT LINE"] = {
		id = 5,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT KEY"] = {
		id = 6,
		fgColor = rgb(0x8050A0),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT KEY ERROR"] = {
		id = 7,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VARIABLE"] = {
		id = 9,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["ANONYMOUS"] = {
		id = 10,
		fgColor = rgb(0xA0A0C0),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 11,
		fgColor = rgb(0x0000C0),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 12,
		fgColor = rgb(0xA00000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 13,
		fgColor = rgb(0x800000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER TOO MANY"] = {
		id = 14,
		fgColor = rgb(0x800000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER ESCAPE ERROR"] = {
		id = 15,
		fgColor = rgb(0x800000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 16,
		fgColor = rgb(0x3898B2),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING ESCAPE"] = {
		id = 17,
		fgColor = rgb(0xFF8040),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING ESCAPE ERROR"] = {
		id = 18,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING EOL OPEN"] = {
		id = 19,
		fgColor = rgb(0xFFFFFF),
		bgColor = rgb(0xFF4040),
	},
	["STRING VERBATIM"] = {
		id = 20,
		fgColor = rgb(0x8064A2),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING VERBATIM SPECIAL"] = {
		id = 21,
		fgColor = rgb(0x800040),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING VERBATIM EOL"] = {
		id = 22,
		fgColor = rgb(0xFFFFFF),
		bgColor = rgb(0xFF8000),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_VISUALPROLOG_ANONYMOUS"] = 10,
	["SCE_VISUALPROLOG_COMMENT_BLOCK"] = 4,
	["SCE_VISUALPROLOG_COMMENT_KEY"] = 6,
	["SCE_VISUALPROLOG_COMMENT_KEY_ERROR"] = 7,
	["SCE_VISUALPROLOG_COMMENT_LINE"] = 5,
	["SCE_VISUALPROLOG_DEFAULT"] = 0,
	["SCE_VISUALPROLOG_EMBEDDED"] = 23,
	["SCE_VISUALPROLOG_IDENTIFIER"] = 8,
	["SCE_VISUALPROLOG_KEY_DIRECTIVE"] = 3,
	["SCE_VISUALPROLOG_KEY_MAJOR"] = 1,
	["SCE_VISUALPROLOG_KEY_MINOR"] = 2,
	["SCE_VISUALPROLOG_NUMBER"] = 11,
	["SCE_VISUALPROLOG_OPERATOR"] = 12,
	["SCE_VISUALPROLOG_PLACEHOLDER"] = 24,
	["SCE_VISUALPROLOG_STRING"] = 20,
	["SCE_VISUALPROLOG_STRING_EOL"] = 22,
	["SCE_VISUALPROLOG_STRING_ESCAPE"] = 17,
	["SCE_VISUALPROLOG_STRING_ESCAPE_ERROR"] = 18,
	["SCE_VISUALPROLOG_STRING_QUOTE"] = 16,
	["SCE_VISUALPROLOG_UNUSED1"] = 13,
	["SCE_VISUALPROLOG_UNUSED2"] = 14,
	["SCE_VISUALPROLOG_UNUSED3"] = 15,
	["SCE_VISUALPROLOG_UNUSED4"] = 19,
	["SCE_VISUALPROLOG_UNUSED5"] = 21,
	["SCE_VISUALPROLOG_VARIABLE"] = 9,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexVisualProlog.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
