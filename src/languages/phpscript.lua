local L = {}

L.lexer = "phpscript"

L.singleLineComment = "// "

L.extensions = {
	"phpscript",
}

L.mimeTypes = {
	"application/x-httpd-php-source",
}

L.keywords = {
	[0] = "abstract and array as break callable case catch class clone const continue declare default do echo else elseif empty enddeclare endfor endforeach endif endswitch endwhile eval exit extends final finally fn for foreach function global goto if implements include include_once instanceof insteadof interface isset list match namespace new or print private protected public readonly require require_once return static switch throw trait try unset use var while xor yield",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TAG"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TAGUNKNOWN"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ATTRIBUTE"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ATTRIBUTEUNKNOWN"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DOUBLESTRING"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SINGLESTRING"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OTHER"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ENTITY"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TAGEND"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["XMLSTART"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["XMLEND"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SCRIPT"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ASP"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ASPAT"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CDATA"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["QUESTION"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VALUE"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["XCCOMMENT"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML DEFAULT"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML COMMAND"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML 1ST PARAM"] = {
		id = 23,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML DOUBLESTRING"] = {
		id = 24,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML SIMPLESTRING"] = {
		id = 25,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML ERROR"] = {
		id = 26,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML SPECIAL"] = {
		id = 27,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML ENTITY"] = {
		id = 28,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML COMMENT"] = {
		id = 29,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML 1ST PARAM COMMENT"] = {
		id = 30,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SGML BLOCK DEFAULT"] = {
		id = 31,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["START"] = {
		id = 40,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 41,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 42,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 43,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOC"] = {
		id = 44,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 45,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 46,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 47,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DOUBLESTRING"] = {
		id = 48,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SINGLESTRING"] = {
		id = 49,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYMBOLS"] = {
		id = 50,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 51,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGEX"] = {
		id = 52,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TEMPLATELITERAL"] = {
		id = 53,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["START"] = {
		id = 55,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 56,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 57,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 58,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTDOC"] = {
		id = 59,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 60,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 61,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 62,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DOUBLESTRING"] = {
		id = 63,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SINGLESTRING"] = {
		id = 64,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SYMBOLS"] = {
		id = 65,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 66,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGEX"] = {
		id = 67,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TEMPLATELITERAL"] = {
		id = 68,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["START"] = {
		id = 70,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 71,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 72,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 73,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 74,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 75,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 76,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 77,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["START"] = {
		id = 80,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 81,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 82,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 83,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 84,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 85,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 86,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 87,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["START"] = {
		id = 90,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 91,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 92,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 93,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 94,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 95,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 96,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLE"] = {
		id = 97,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLEDOUBLE"] = {
		id = 98,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CLASSNAME"] = {
		id = 99,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFNAME"] = {
		id = 100,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 101,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 102,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMPLEX VARIABLE"] = {
		id = 104,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["START"] = {
		id = 105,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 106,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 107,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 108,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 109,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 110,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 111,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLE"] = {
		id = 112,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TRIPLEDOUBLE"] = {
		id = 113,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CLASSNAME"] = {
		id = 114,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFNAME"] = {
		id = 115,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 116,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 117,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DEFAULT"] = {
		id = 118,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HSTRING"] = {
		id = 119,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["SIMPLESTRING"] = {
		id = 120,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 121,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 122,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VARIABLE"] = {
		id = 123,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 124,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 125,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["HSTRING VARIABLE"] = {
		id = 126,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 127,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_HBA_COMMENTLINE"] = 82,
	["SCE_HBA_DEFAULT"] = 81,
	["SCE_HBA_IDENTIFIER"] = 86,
	["SCE_HBA_NUMBER"] = 83,
	["SCE_HBA_START"] = 80,
	["SCE_HBA_STRING"] = 85,
	["SCE_HBA_STRINGEOL"] = 87,
	["SCE_HBA_WORD"] = 84,
	["SCE_HB_COMMENTLINE"] = 72,
	["SCE_HB_DEFAULT"] = 71,
	["SCE_HB_IDENTIFIER"] = 76,
	["SCE_HB_NUMBER"] = 73,
	["SCE_HB_START"] = 70,
	["SCE_HB_STRING"] = 75,
	["SCE_HB_STRINGEOL"] = 77,
	["SCE_HB_WORD"] = 74,
	["SCE_HJA_COMMENT"] = 57,
	["SCE_HJA_COMMENTDOC"] = 59,
	["SCE_HJA_COMMENTLINE"] = 58,
	["SCE_HJA_DEFAULT"] = 56,
	["SCE_HJA_DOUBLESTRING"] = 63,
	["SCE_HJA_KEYWORD"] = 62,
	["SCE_HJA_NUMBER"] = 60,
	["SCE_HJA_REGEX"] = 67,
	["SCE_HJA_SINGLESTRING"] = 64,
	["SCE_HJA_START"] = 55,
	["SCE_HJA_STRINGEOL"] = 66,
	["SCE_HJA_SYMBOLS"] = 65,
	["SCE_HJA_TEMPLATELITERAL"] = 68,
	["SCE_HJA_WORD"] = 61,
	["SCE_HJ_COMMENT"] = 42,
	["SCE_HJ_COMMENTDOC"] = 44,
	["SCE_HJ_COMMENTLINE"] = 43,
	["SCE_HJ_DEFAULT"] = 41,
	["SCE_HJ_DOUBLESTRING"] = 48,
	["SCE_HJ_KEYWORD"] = 47,
	["SCE_HJ_NUMBER"] = 45,
	["SCE_HJ_REGEX"] = 52,
	["SCE_HJ_SINGLESTRING"] = 49,
	["SCE_HJ_START"] = 40,
	["SCE_HJ_STRINGEOL"] = 51,
	["SCE_HJ_SYMBOLS"] = 50,
	["SCE_HJ_TEMPLATELITERAL"] = 53,
	["SCE_HJ_WORD"] = 46,
	["SCE_HPA_CHARACTER"] = 110,
	["SCE_HPA_CLASSNAME"] = 114,
	["SCE_HPA_COMMENTLINE"] = 107,
	["SCE_HPA_DEFAULT"] = 106,
	["SCE_HPA_DEFNAME"] = 115,
	["SCE_HPA_IDENTIFIER"] = 117,
	["SCE_HPA_NUMBER"] = 108,
	["SCE_HPA_OPERATOR"] = 116,
	["SCE_HPA_START"] = 105,
	["SCE_HPA_STRING"] = 109,
	["SCE_HPA_TRIPLE"] = 112,
	["SCE_HPA_TRIPLEDOUBLE"] = 113,
	["SCE_HPA_WORD"] = 111,
	["SCE_HPHP_COMMENT"] = 124,
	["SCE_HPHP_COMMENTLINE"] = 125,
	["SCE_HPHP_COMPLEX_VARIABLE"] = 104,
	["SCE_HPHP_DEFAULT"] = 118,
	["SCE_HPHP_HSTRING"] = 119,
	["SCE_HPHP_HSTRING_VARIABLE"] = 126,
	["SCE_HPHP_NUMBER"] = 122,
	["SCE_HPHP_OPERATOR"] = 127,
	["SCE_HPHP_SIMPLESTRING"] = 120,
	["SCE_HPHP_VARIABLE"] = 123,
	["SCE_HPHP_WORD"] = 121,
	["SCE_HP_CHARACTER"] = 95,
	["SCE_HP_CLASSNAME"] = 99,
	["SCE_HP_COMMENTLINE"] = 92,
	["SCE_HP_DEFAULT"] = 91,
	["SCE_HP_DEFNAME"] = 100,
	["SCE_HP_IDENTIFIER"] = 102,
	["SCE_HP_NUMBER"] = 93,
	["SCE_HP_OPERATOR"] = 101,
	["SCE_HP_START"] = 90,
	["SCE_HP_STRING"] = 94,
	["SCE_HP_TRIPLE"] = 97,
	["SCE_HP_TRIPLEDOUBLE"] = 98,
	["SCE_HP_WORD"] = 96,
	["SCE_H_ASP"] = 15,
	["SCE_H_ASPAT"] = 16,
	["SCE_H_ATTRIBUTE"] = 3,
	["SCE_H_ATTRIBUTEUNKNOWN"] = 4,
	["SCE_H_CDATA"] = 17,
	["SCE_H_COMMENT"] = 9,
	["SCE_H_DEFAULT"] = 0,
	["SCE_H_DOUBLESTRING"] = 6,
	["SCE_H_ENTITY"] = 10,
	["SCE_H_NUMBER"] = 5,
	["SCE_H_OTHER"] = 8,
	["SCE_H_QUESTION"] = 18,
	["SCE_H_SCRIPT"] = 14,
	["SCE_H_SGML_1ST_PARAM"] = 23,
	["SCE_H_SGML_1ST_PARAM_COMMENT"] = 30,
	["SCE_H_SGML_BLOCK_DEFAULT"] = 31,
	["SCE_H_SGML_COMMAND"] = 22,
	["SCE_H_SGML_COMMENT"] = 29,
	["SCE_H_SGML_DEFAULT"] = 21,
	["SCE_H_SGML_DOUBLESTRING"] = 24,
	["SCE_H_SGML_ENTITY"] = 28,
	["SCE_H_SGML_ERROR"] = 26,
	["SCE_H_SGML_SIMPLESTRING"] = 25,
	["SCE_H_SGML_SPECIAL"] = 27,
	["SCE_H_SINGLESTRING"] = 7,
	["SCE_H_TAG"] = 1,
	["SCE_H_TAGEND"] = 11,
	["SCE_H_TAGUNKNOWN"] = 2,
	["SCE_H_VALUE"] = 19,
	["SCE_H_XCCOMMENT"] = 20,
	["SCE_H_XMLEND"] = 13,
	["SCE_H_XMLSTART"] = 12,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexHTML.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
