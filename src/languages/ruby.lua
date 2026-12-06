local L = {}

L.lexer = "ruby"

L.singleLineComment = "# "

L.extensions = {
	"rb",
	"rbw",
}

L.keywords = {
	[0] = "ARGF ARGV BEGIN END ENV FALSE DATA NIL RUBY_PATCHLEVEL RUBY_PLATFORM RUBY_RELEASE_DATE RUBY_VERSION PLATFORM RELEASE_DATE STDERR STDIN STDOUT TOPLEVEL_BINDING TRUE __ENCODING__ __END__ __FILE__ __LINE__ alias and begin break case class def defined? do else elsif end ensure false for if in module next nil not or redo rescue retry return self super then true undef unless until when while yield",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["ERROR"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 2,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["POD"] = {
		id = 3,
		fgColor = rgb(0x004000),
		bgColor = rgb(0xC0FFC0),
	},
	["NUMBER"] = {
		id = 4,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["INSTRUCTION"] = {
		id = 5,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["STRING"] = {
		id = 6,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 7,
		fgColor = rgb(0x808000),
		bgColor = rgb(0xFFFFFF),
	},
	["CLASS NAME"] = {
		id = 8,
		fgColor = rgb(0x0080C0),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["DEF NAME"] = {
		id = 9,
		fgColor = rgb(0x8080FF),
		bgColor = rgb(0xFFFFCC),
		fontStyle = 1,
	},
	["OPERATOR"] = {
		id = 10,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["IDENTIFIER"] = {
		id = 11,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["REGEX"] = {
		id = 12,
		fgColor = rgb(0x0080FF),
		bgColor = rgb(0xFFFFFF),
	},
	["GLOBAL"] = {
		id = 13,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["SYMBOL"] = {
		id = 14,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["MODULE NAME"] = {
		id = 15,
		fgColor = rgb(0x804000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["INSTANCE VAR"] = {
		id = 16,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CLASS VAR"] = {
		id = 17,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["BACKTICKS"] = {
		id = 18,
		fgColor = rgb(0xFFFF00),
		bgColor = rgb(0xA08080),
	},
	["DATA SECTION"] = {
		id = 19,
		fgColor = rgb(0x600000),
		bgColor = rgb(0xFFF0D8),
	},
	["STRING Q"] = {
		id = 24,
		fgColor = rgb(0x808080),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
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
