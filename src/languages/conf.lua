local L = {}

L.lexer = "conf"

L.singleLineComment = "# "

L.extensions = {
	"conf",
	"cfg",
}

L.keywords = {
	[0] = "server listen server_name location root index proxy_pass alias error_page access_log include set",
	[1] = "on off true false yes no enable disable all none",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_CONF_COMMENT"] = 1,
	["SCE_CONF_DEFAULT"] = 0,
	["SCE_CONF_DIRECTIVE"] = 9,
	["SCE_CONF_EXTENSION"] = 4,
	["SCE_CONF_IDENTIFIER"] = 3,
	["SCE_CONF_IP"] = 8,
	["SCE_CONF_NUMBER"] = 2,
	["SCE_CONF_OPERATOR"] = 7,
	["SCE_CONF_PARAMETER"] = 5,
	["SCE_CONF_STRING"] = 6,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexConf.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
