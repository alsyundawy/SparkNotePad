local L = {}

L.lexer = "python"

L.singleLineComment = "# "

L.extensions = {
	"mojo",
	"🔥",
}

L.keywords = {
	[0] = "and as assert async await break fn def let var struct trait comptime alias raises parameter ref inout borrow owned in is not or pass return try while for if elif else continue with yield delete",
	[1] = "Int Int8 Int16 Int32 Int64 UInt UInt8 UInt16 UInt32 UInt64 Float16 Float32 Float64 Bool String SIMD DType Pointer AnyType NoneType",
	[2] = "__init__ __copyinit__ __moveinit__ __del__ __getitem__ __setitem__ __len__ __str__ __repr__ print len range abort",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_P_ATTRIBUTE"] = 20,
	["SCE_P_CHARACTER"] = 4,
	["SCE_P_CLASSNAME"] = 8,
	["SCE_P_COMMENTBLOCK"] = 12,
	["SCE_P_COMMENTLINE"] = 1,
	["SCE_P_DECORATOR"] = 15,
	["SCE_P_DEFAULT"] = 0,
	["SCE_P_DEFNAME"] = 9,
	["SCE_P_FCHARACTER"] = 17,
	["SCE_P_FSTRING"] = 16,
	["SCE_P_FTRIPLE"] = 18,
	["SCE_P_FTRIPLEDOUBLE"] = 19,
	["SCE_P_IDENTIFIER"] = 11,
	["SCE_P_NUMBER"] = 2,
	["SCE_P_OPERATOR"] = 10,
	["SCE_P_STRING"] = 3,
	["SCE_P_STRINGEOL"] = 13,
	["SCE_P_TRIPLE"] = 6,
	["SCE_P_TRIPLEDOUBLE"] = 7,
	["SCE_P_WORD"] = 5,
	["SCE_P_WORD2"] = 14,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexPython.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
