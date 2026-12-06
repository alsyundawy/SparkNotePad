local L = {}

L.lexer = "pov"

L.singleLineComment = "// "

L.extensions = {
	"pov",
	"inc",
}

L.keywords = {
	[0] = "camera light_source object background sphere box cylinder cone plane torus blob mesh texture pigment finish normal interior color rgb rgbf rgbt rotate translate scale union intersection difference merge declare default version",
	[1] = "ambient diffuse specular roughness reflection refraction phong metallic",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_C_DEFAULT"] = 0,
	["SCE_POV_BADDIRECTIVE"] = 9,
	["SCE_POV_COMMENT"] = 1,
	["SCE_POV_COMMENTLINE"] = 2,
	["SCE_POV_DEFAULT"] = 0,
	["SCE_POV_DIRECTIVE"] = 8,
	["SCE_POV_IDENTIFIER"] = 5,
	["SCE_POV_NUMBER"] = 3,
	["SCE_POV_OPERATOR"] = 4,
	["SCE_POV_STRING"] = 6,
	["SCE_POV_STRINGEOL"] = 7,
	["SCE_POV_WORD2"] = 10,
	["SCE_POV_WORD3"] = 11,
	["SCE_POV_WORD4"] = 12,
	["SCE_POV_WORD5"] = 13,
	["SCE_POV_WORD6"] = 14,
	["SCE_POV_WORD7"] = 15,
	["SCE_POV_WORD8"] = 16,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexPOV.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
