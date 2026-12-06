local L = {}

L.lexer = "caml"

L.singleLineComment = "(* *)"

L.extensions = {
	"ml",
	"mli",
}

L.keywords = {
	[0] = "and as assert begin class constraint do done downto else end exception external false for fun function functor if in include inherit initializer land lazy let lor lsl lsr lxor match method mod module mutable new nonrec object of open or private rec sig struct then to true try type val virtual when while with",
	[1] = "int float bool char string unit list array option",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_CAML_CHAR"] = 9,
	["SCE_CAML_COMMENT"] = 12,
	["SCE_CAML_COMMENT1"] = 13,
	["SCE_CAML_COMMENT2"] = 14,
	["SCE_CAML_COMMENT3"] = 15,
	["SCE_CAML_DEFAULT"] = 0,
	["SCE_CAML_IDENTIFIER"] = 1,
	["SCE_CAML_KEYWORD"] = 3,
	["SCE_CAML_KEYWORD2"] = 4,
	["SCE_CAML_KEYWORD3"] = 5,
	["SCE_CAML_LINENUM"] = 6,
	["SCE_CAML_NUMBER"] = 8,
	["SCE_CAML_OPERATOR"] = 7,
	["SCE_CAML_STRING"] = 11,
	["SCE_CAML_TAGNAME"] = 2,
	["SCE_CAML_WHITE"] = 10,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCaml.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
