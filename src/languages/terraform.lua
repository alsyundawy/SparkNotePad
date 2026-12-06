local L = {}

L.lexer = "ruby"

L.singleLineComment = "# "

L.extensions = {
	"tf",
	"tfvars",
	"tofu",
}

L.keywords = {
	[0] = "terraform provider resource data variable output locals module check moved import dynamic content for_each count lifecycle provisioner connection",
	[1] = "string number bool list set map object tuple any default description type sensitive nullable validation precondition postcondition",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_RB_BACKTICKS"] = 18,
	["SCE_RB_CHARACTER"] = 7,
	["SCE_RB_CLASSNAME"] = 8,
	["SCE_RB_CLASS_VAR"] = 17,
	["SCE_RB_COMMENTLINE"] = 2,
	["SCE_RB_DATASECTION"] = 19,
	["SCE_RB_DEFAULT"] = 0,
	["SCE_RB_DEFNAME"] = 9,
	["SCE_RB_ERROR"] = 1,
	["SCE_RB_GLOBAL"] = 13,
	["SCE_RB_HERE_DELIM"] = 20,
	["SCE_RB_HERE_Q"] = 21,
	["SCE_RB_HERE_QQ"] = 22,
	["SCE_RB_HERE_QX"] = 23,
	["SCE_RB_IDENTIFIER"] = 11,
	["SCE_RB_INSTANCE_VAR"] = 16,
	["SCE_RB_MODULE_NAME"] = 15,
	["SCE_RB_NUMBER"] = 4,
	["SCE_RB_OPERATOR"] = 10,
	["SCE_RB_POD"] = 3,
	["SCE_RB_REGEX"] = 12,
	["SCE_RB_STDERR"] = 40,
	["SCE_RB_STDIN"] = 30,
	["SCE_RB_STDOUT"] = 31,
	["SCE_RB_STRING"] = 6,
	["SCE_RB_STRING_I"] = 42,
	["SCE_RB_STRING_Q"] = 24,
	["SCE_RB_STRING_QI"] = 43,
	["SCE_RB_STRING_QQ"] = 25,
	["SCE_RB_STRING_QR"] = 27,
	["SCE_RB_STRING_QS"] = 44,
	["SCE_RB_STRING_QW"] = 28,
	["SCE_RB_STRING_QX"] = 26,
	["SCE_RB_STRING_W"] = 41,
	["SCE_RB_SYMBOL"] = 14,
	["SCE_RB_UPPER_BOUND"] = 45,
	["SCE_RB_WORD"] = 5,
	["SCE_RB_WORD_DEMOTED"] = 29,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexRuby.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
