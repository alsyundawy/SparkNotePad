local L = {}

L.lexer = "nncrontab"

L.singleLineComment = "# "

L.extensions = {
	"cron",
	"crontab",
}

L.keywords = {
	[0] = "@reboot @yearly @annually @monthly @weekly @daily @midnight @hourly SHELL PATH MAILTO HOME",
	[1] = "jan feb mar apr may jun jul aug sep oct nov dec sun mon tue wed thu fri sat",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_NNCRONTAB_ASTERISK"] = 6,
	["SCE_NNCRONTAB_COMMENT"] = 1,
	["SCE_NNCRONTAB_DEFAULT"] = 0,
	["SCE_NNCRONTAB_ENVIRONMENT"] = 9,
	["SCE_NNCRONTAB_IDENTIFIER"] = 10,
	["SCE_NNCRONTAB_KEYWORD"] = 4,
	["SCE_NNCRONTAB_MODIFIER"] = 5,
	["SCE_NNCRONTAB_NUMBER"] = 7,
	["SCE_NNCRONTAB_SECTION"] = 3,
	["SCE_NNCRONTAB_STRING"] = 8,
	["SCE_NNCRONTAB_TASK"] = 2,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCrontab.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
