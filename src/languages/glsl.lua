local L = {}

L.lexer = "cpp"

L.singleLineComment = "// "

L.extensions = {
	"glsl",
	"vert",
	"frag",
	"geom",
	"comp",
}

L.keywords = {
	[0] = "attribute const uniform varying layout centroid flat smooth noperspective in out inout break continue do for while switch case default if else discard return struct precision highp mediump lowp",
	[1] = "void bool int uint float vec2 vec3 vec4 bvec2 bvec3 bvec4 ivec2 ivec3 ivec4 uvec2 uvec3 uvec4 mat2 mat3 mat4 sampler2D sampler3D samplerCube",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_C_CHARACTER"] = 7,
	["SCE_C_COMMENT"] = 1,
	["SCE_C_COMMENTDOC"] = 3,
	["SCE_C_COMMENTDOCKEYWORD"] = 17,
	["SCE_C_COMMENTDOCKEYWORDERROR"] = 18,
	["SCE_C_COMMENTLINE"] = 2,
	["SCE_C_COMMENTLINEDOC"] = 15,
	["SCE_C_DEFAULT"] = 0,
	["SCE_C_ESCAPESEQUENCE"] = 27,
	["SCE_C_GLOBALCLASS"] = 19,
	["SCE_C_HASHQUOTEDSTRING"] = 22,
	["SCE_C_IDENTIFIER"] = 11,
	["SCE_C_NUMBER"] = 4,
	["SCE_C_OPERATOR"] = 10,
	["SCE_C_PREPROCESSOR"] = 9,
	["SCE_C_PREPROCESSORCOMMENT"] = 23,
	["SCE_C_PREPROCESSORCOMMENTDOC"] = 24,
	["SCE_C_REGEX"] = 14,
	["SCE_C_STRING"] = 6,
	["SCE_C_STRINGEOL"] = 12,
	["SCE_C_STRINGRAW"] = 20,
	["SCE_C_TASKMARKER"] = 26,
	["SCE_C_TRIPLEVERBATIM"] = 21,
	["SCE_C_USERLITERAL"] = 25,
	["SCE_C_UUID"] = 8,
	["SCE_C_VERBATIM"] = 13,
	["SCE_C_WORD"] = 5,
	["SCE_C_WORD2"] = 16,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCPP.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
