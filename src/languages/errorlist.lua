local L = {}

L.lexer = "errorlist"

L.extensions = {
	"errlist",
	"buildlog",
}

L.mimeTypes = {
	"text/x-errorlist",
}

L.keywords = {
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PYTHON"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["GCC"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MS"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CMD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BORLAND"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PERL"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NET"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["LUA"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CTAG"] = {
		id = 9,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIFF CHANGED"] = {
		id = 10,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIFF ADDITION"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIFF DELETION"] = {
		id = 12,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["DIFF MESSAGE"] = {
		id = 13,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["PHP"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ELF"] = {
		id = 15,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IFC"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IFORT"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ABSF"] = {
		id = 18,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["TIDY"] = {
		id = 19,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["JAVA STACK"] = {
		id = 20,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["VALUE"] = {
		id = 21,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["GCC INCLUDED FROM"] = {
		id = 22,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ESCSEQ"] = {
		id = 23,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ESCSEQ UNKNOWN"] = {
		id = 24,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["GCC EXCERPT"] = {
		id = 25,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BASH"] = {
		id = 26,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BLACK"] = {
		id = 40,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES RED"] = {
		id = 41,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES GREEN"] = {
		id = 42,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BROWN"] = {
		id = 43,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BLUE"] = {
		id = 44,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES MAGENTA"] = {
		id = 45,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES CYAN"] = {
		id = 46,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES GRAY"] = {
		id = 47,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES DARK GRAY"] = {
		id = 48,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BRIGHT RED"] = {
		id = 49,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BRIGHT GREEN"] = {
		id = 50,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES YELLOW"] = {
		id = 51,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BRIGHT BLUE"] = {
		id = 52,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BRIGHT MAGENTA"] = {
		id = 53,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES BRIGHT CYAN"] = {
		id = 54,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ES WHITE"] = {
		id = 55,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Compiler output parser uses pattern rules (0 wordListSets)."
L.styleMap = {
	["SCE_ERR_ABSF"] = 18,
	["SCE_ERR_BASH"] = 26,
	["SCE_ERR_BORLAND"] = 5,
	["SCE_ERR_CMD"] = 4,
	["SCE_ERR_CTAG"] = 9,
	["SCE_ERR_DEFAULT"] = 0,
	["SCE_ERR_DIFF_ADDITION"] = 11,
	["SCE_ERR_DIFF_CHANGED"] = 10,
	["SCE_ERR_DIFF_DELETION"] = 12,
	["SCE_ERR_DIFF_MESSAGE"] = 13,
	["SCE_ERR_ELF"] = 15,
	["SCE_ERR_ESCSEQ"] = 23,
	["SCE_ERR_ESCSEQ_UNKNOWN"] = 24,
	["SCE_ERR_ES_BLACK"] = 40,
	["SCE_ERR_ES_BLUE"] = 44,
	["SCE_ERR_ES_BRIGHT_BLUE"] = 52,
	["SCE_ERR_ES_BRIGHT_CYAN"] = 54,
	["SCE_ERR_ES_BRIGHT_GREEN"] = 50,
	["SCE_ERR_ES_BRIGHT_MAGENTA"] = 53,
	["SCE_ERR_ES_BRIGHT_RED"] = 49,
	["SCE_ERR_ES_BROWN"] = 43,
	["SCE_ERR_ES_CYAN"] = 46,
	["SCE_ERR_ES_DARK_GRAY"] = 48,
	["SCE_ERR_ES_GRAY"] = 47,
	["SCE_ERR_ES_GREEN"] = 42,
	["SCE_ERR_ES_MAGENTA"] = 45,
	["SCE_ERR_ES_RED"] = 41,
	["SCE_ERR_ES_WHITE"] = 55,
	["SCE_ERR_ES_YELLOW"] = 51,
	["SCE_ERR_GCC"] = 2,
	["SCE_ERR_GCC_EXCERPT"] = 25,
	["SCE_ERR_GCC_INCLUDED_FROM"] = 22,
	["SCE_ERR_IFC"] = 16,
	["SCE_ERR_IFORT"] = 17,
	["SCE_ERR_JAVA_STACK"] = 20,
	["SCE_ERR_LUA"] = 8,
	["SCE_ERR_MS"] = 3,
	["SCE_ERR_NET"] = 7,
	["SCE_ERR_PERL"] = 6,
	["SCE_ERR_PHP"] = 14,
	["SCE_ERR_PYTHON"] = 1,
	["SCE_ERR_TIDY"] = 19,
	["SCE_ERR_VALUE"] = 21,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexErrorList.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
