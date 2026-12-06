local L = {}

L.lexer = "fsharp"

L.singleLineComment = "// "

L.extensions = {
	"fs",
	"fsi",
	"fsx",
}

L.keywords = {
	[0] = "abstract and as assert base begin class default delegate do done downcast downto elif else end exception extern false finally for fun function global if in inherit inline interface internal lazy let match member module mutable namespace new not null of open or override private public rec return static struct then to true try type upcast use val void when while with yield",
	[1] = "bool byte sbyte int16 uint16 int uint int64 uint64 nativeint unativeint decimal float32 float char string unit obj",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_FSHARP_ATTRIBUTE"] = 18,
	["SCE_FSHARP_CHARACTER"] = 14,
	["SCE_FSHARP_COMMENT"] = 8,
	["SCE_FSHARP_COMMENTLINE"] = 9,
	["SCE_FSHARP_DEFAULT"] = 0,
	["SCE_FSHARP_FORMAT_SPEC"] = 19,
	["SCE_FSHARP_IDENTIFIER"] = 6,
	["SCE_FSHARP_KEYWORD"] = 1,
	["SCE_FSHARP_KEYWORD2"] = 2,
	["SCE_FSHARP_KEYWORD3"] = 3,
	["SCE_FSHARP_KEYWORD4"] = 4,
	["SCE_FSHARP_KEYWORD5"] = 5,
	["SCE_FSHARP_LINENUM"] = 11,
	["SCE_FSHARP_NUMBER"] = 13,
	["SCE_FSHARP_OPERATOR"] = 12,
	["SCE_FSHARP_PREPROCESSOR"] = 10,
	["SCE_FSHARP_QUOTATION"] = 17,
	["SCE_FSHARP_QUOT_IDENTIFIER"] = 7,
	["SCE_FSHARP_STRING"] = 15,
	["SCE_FSHARP_VERBATIM"] = 16,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexFSharp.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
