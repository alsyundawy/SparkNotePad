local L = {}

L.lexer = "bash"

L.singleLineComment = "# "

L.extensions = {
	"dockerfile",
	"containerfile",
}

L.keywords = {
	[0] = "FROM MAINTAINER RUN CMD LABEL EXPOSE ENV ADD COPY ENTRYPOINT VOLUME USER WORKDIR ARG ONBUILD STOPSIGNAL HEALTHCHECK SHELL AS as from run cmd copy add expose env workdir user entrypoint",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_SH_BACKTICKS"] = 11,
	["SCE_SH_CHARACTER"] = 6,
	["SCE_SH_COMMENTLINE"] = 2,
	["SCE_SH_DEFAULT"] = 0,
	["SCE_SH_ERROR"] = 1,
	["SCE_SH_HERE_DELIM"] = 12,
	["SCE_SH_HERE_Q"] = 13,
	["SCE_SH_IDENTIFIER"] = 8,
	["SCE_SH_NUMBER"] = 3,
	["SCE_SH_OPERATOR"] = 7,
	["SCE_SH_PARAM"] = 10,
	["SCE_SH_SCALAR"] = 9,
	["SCE_SH_STRING"] = 5,
	["SCE_SH_WORD"] = 4,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexBash.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
