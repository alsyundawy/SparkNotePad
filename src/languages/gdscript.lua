local L = {}

L.lexer = "gdscript"

L.singleLineComment = "# "

L.extensions = {
	"gd",
}

L.keywords = {
	[0] = "if elif else for while match break continue pass return class class_name extends is as self tool signal func static const enum var onready export setget breakpoint",
	[1] = "void bool int float String Vector2 Vector3 Rect2 Transform Transform2D Color Plane Quat AABB Basis Node Node2D Spatial Viewport CanvasItem",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_GD_ANNOTATION"] = 15,
	["SCE_GD_CHARACTER"] = 4,
	["SCE_GD_CLASSNAME"] = 8,
	["SCE_GD_COMMENTBLOCK"] = 12,
	["SCE_GD_COMMENTLINE"] = 1,
	["SCE_GD_DEFAULT"] = 0,
	["SCE_GD_FUNCNAME"] = 9,
	["SCE_GD_IDENTIFIER"] = 11,
	["SCE_GD_NODEPATH"] = 16,
	["SCE_GD_NUMBER"] = 2,
	["SCE_GD_OPERATOR"] = 10,
	["SCE_GD_STRING"] = 3,
	["SCE_GD_STRINGEOL"] = 13,
	["SCE_GD_TRIPLE"] = 6,
	["SCE_GD_TRIPLEDOUBLE"] = 7,
	["SCE_GD_WORD"] = 5,
	["SCE_GD_WORD2"] = 14,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexGDScript.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
