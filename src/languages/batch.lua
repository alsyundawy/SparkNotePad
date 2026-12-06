local L = {}

L.lexer = "batch"

L.singleLineComment = "REM "

L.extensions = {
	"bat",
	"cmd",
	"nt",
}

L.keywords = {
	[0] = "assoc aux break call cd chcp chdir choice cls cmdextversion color com com1 com2 com3 com4 con copy country ctty date defined del dir do dpath echo else endlocal erase errorlevel exist exit for ftype goto if in loadfix loadhigh lpt lpt1 lpt2 lpt3 lpt4 md mkdir move not nul path pause popd prn prompt pushd rd rem ren rename rmdir set setlocal shift start time title type ver verify vol",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["KEYWORDS"] = {
		id = 2,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["LABEL"] = {
		id = 3,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFF80),
		fontStyle = 1,
	},
	["HIDE SYMBOL"] = {
		id = 4,
		fgColor = rgb(0xFF00FF),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMAND"] = {
		id = 5,
		fgColor = rgb(0x0080FF),
		bgColor = rgb(0xFFFFFF),
	},
	["VARIABLE"] = {
		id = 6,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFCFFF0),
		fontStyle = 1,
	},
	["OPERATOR"] = {
		id = 7,
		fgColor = rgb(0xFF0000),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_BAT_AFTER_LABEL"] = 8,
	["SCE_BAT_COMMAND"] = 5,
	["SCE_BAT_COMMENT"] = 1,
	["SCE_BAT_DEFAULT"] = 0,
	["SCE_BAT_HIDE"] = 4,
	["SCE_BAT_IDENTIFIER"] = 6,
	["SCE_BAT_LABEL"] = 3,
	["SCE_BAT_OPERATOR"] = 7,
	["SCE_BAT_WORD"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexBatch.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
