local L = {}

L.lexer = "raku"

L.singleLineComment = "# "

L.extensions = {
	"raku",
	"rakumod",
	"p6",
	"pl6",
	"pm6",
}

L.keywords = {
	[0] = "my our has sub method regex token rule role class grammar package module use need unit constant state subset return if elsif else unless given when default while until for loop gather take try catch quiet leave keep undo",
	[1] = "Int Str Num Rat Bool Array Hash List Set Bag Any Mu",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_RAKU_ADVERB"] = 15,
	["SCE_RAKU_ASSOCIATIVE"] = 25,
	["SCE_RAKU_CALLABLE"] = 26,
	["SCE_RAKU_CLASS"] = 28,
	["SCE_RAKU_COMMENTEMBED"] = 3,
	["SCE_RAKU_COMMENTLINE"] = 2,
	["SCE_RAKU_DEFAULT"] = 0,
	["SCE_RAKU_FUNCTION"] = 20,
	["SCE_RAKU_GRAMMAR"] = 27,
	["SCE_RAKU_HEREDOC_Q"] = 6,
	["SCE_RAKU_HEREDOC_QQ"] = 7,
	["SCE_RAKU_IDENTIFIER"] = 21,
	["SCE_RAKU_MU"] = 23,
	["SCE_RAKU_NUMBER"] = 16,
	["SCE_RAKU_OPERATOR"] = 18,
	["SCE_RAKU_POD"] = 4,
	["SCE_RAKU_POSITIONAL"] = 24,
	["SCE_RAKU_REGEX"] = 13,
	["SCE_RAKU_REGEX_VAR"] = 14,
	["SCE_RAKU_STRING"] = 8,
	["SCE_RAKU_STRING_Q"] = 9,
	["SCE_RAKU_STRING_QQ"] = 10,
	["SCE_RAKU_STRING_Q_LANG"] = 11,
	["SCE_RAKU_STRING_VAR"] = 12,
	["SCE_RAKU_TYPEDEF"] = 22,
	["SCE_RAKU_WORD"] = 19,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexRaku.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
