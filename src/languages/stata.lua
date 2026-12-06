local L = {}

L.lexer = "stata"

L.singleLineComment = "// "

L.extensions = {
	"do",
	"ado",
	"dta",
}

L.keywords = {
	[0] = "clear use save merge append drop keep gen egen replace sort by quietly noisily if else foreach forvalues while display quietly regress correlate summarize tabulate list",
	[1] = "byte int long float double str",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_R_OPERATOR"] = 8,
	["SCE_STATA_COMMENT"] = 1,
	["SCE_STATA_COMMENTBLOCK"] = 3,
	["SCE_STATA_COMMENTLINE"] = 2,
	["SCE_STATA_DEFAULT"] = 0,
	["SCE_STATA_IDENTIFIER"] = 6,
	["SCE_STATA_NUMBER"] = 4,
	["SCE_STATA_OPERATOR"] = 5,
	["SCE_STATA_STRING"] = 7,
	["SCE_STATA_TYPE"] = 8,
	["SCE_STATA_WORD"] = 9,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexStata.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
