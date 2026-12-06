local L = {}

L.lexer = "octave"

L.singleLineComment = "# "

L.extensions = {
	"oct",
}

L.mimeTypes = {
	"text/x-octave",
}

L.keywords = {
	[0] = "break case catch classdef continue do else elseif end endfor endfunction endif endswitch endwhile for function global if otherwise persistent return switch try until while",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 2,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 3,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORD"] = {
		id = 4,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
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
	["DOUBLEQUOTESTRING"] = {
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
	["SCE_MATLAB_COMMAND"] = 2,
	["SCE_MATLAB_COMMENT"] = 1,
	["SCE_MATLAB_DEFAULT"] = 0,
	["SCE_MATLAB_DOUBLEQUOTESTRING"] = 8,
	["SCE_MATLAB_IDENTIFIER"] = 7,
	["SCE_MATLAB_KEYWORD"] = 4,
	["SCE_MATLAB_NUMBER"] = 3,
	["SCE_MATLAB_OPERATOR"] = 6,
	["SCE_MATLAB_STRING"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMatlab.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
