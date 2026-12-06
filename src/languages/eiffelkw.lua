local L = {}

L.lexer = "eiffelkw"

L.singleLineComment = "-- "

L.extensions = {
	"eiffelkw",
}

L.mimeTypes = {
	"text/x-eiffel",
}

L.keywords = {
	[0] = "across agent alias all and as assign attribute check class convert create creation current debug deferred do else elseif end ensure expanded export external false feature from frozen if implies indexing inherit inspect invariant is like local loop not note obsolete old once or require rescue result retry select separate then true undefine until variant void when xor",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENTLINE"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["WORD"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CHARACTER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 6,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["IDENTIFIER"] = {
		id = 7,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRINGEOL"] = {
		id = 8,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_EIFFEL_CHARACTER"] = 5,
	["SCE_EIFFEL_COMMENTLINE"] = 1,
	["SCE_EIFFEL_DEFAULT"] = 0,
	["SCE_EIFFEL_IDENTIFIER"] = 7,
	["SCE_EIFFEL_NUMBER"] = 2,
	["SCE_EIFFEL_OPERATOR"] = 6,
	["SCE_EIFFEL_STRING"] = 4,
	["SCE_EIFFEL_STRINGEOL"] = 8,
	["SCE_EIFFEL_WORD"] = 3,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexEiffel.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
