local L = {}

L.lexer = "julia"

L.singleLineComment = "# "

L.extensions = {
	"jl",
}

L.keywords = {
	[0] = "baremodule begin break catch const continue do else elseif end export false finally for function global if import let local macro module mutable primitive quote return struct true try type using where while abstract",
	[1] = "Any Array Bool Complex Dict Float16 Float32 Float64 Function Int Int128 Int16 Int32 Int64 Int8 Integer Nothing Number Real Set String Symbol Tuple UInt UInt128 UInt16 UInt32 UInt64 UInt8 Union Val Vector Void",
	[2] = "@assert @async @btime @doc @eval @inline @noinline @show @sync @test @time @threads @views",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_JULIA_BRACKET"] = 8,
	["SCE_JULIA_CHAR"] = 6,
	["SCE_JULIA_COMMAND"] = 16,
	["SCE_JULIA_COMMANDLITERAL"] = 17,
	["SCE_JULIA_COMMENT"] = 1,
	["SCE_JULIA_DEFAULT"] = 0,
	["SCE_JULIA_DOCSTRING"] = 14,
	["SCE_JULIA_IDENTIFIER"] = 9,
	["SCE_JULIA_KEYWORD1"] = 3,
	["SCE_JULIA_KEYWORD2"] = 4,
	["SCE_JULIA_KEYWORD3"] = 5,
	["SCE_JULIA_KEYWORD4"] = 20,
	["SCE_JULIA_LEXERROR"] = 19,
	["SCE_JULIA_MACRO"] = 12,
	["SCE_JULIA_NUMBER"] = 2,
	["SCE_JULIA_OPERATOR"] = 7,
	["SCE_JULIA_STRING"] = 10,
	["SCE_JULIA_STRINGINTERP"] = 13,
	["SCE_JULIA_STRINGLITERAL"] = 15,
	["SCE_JULIA_SYMBOL"] = 11,
	["SCE_JULIA_TYPEANNOT"] = 18,
	["SCE_JULIA_TYPEOPERATOR"] = 21,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexJulia.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
