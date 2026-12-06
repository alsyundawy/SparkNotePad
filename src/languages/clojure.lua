local L = {}

L.lexer = "lisp"

L.singleLineComment = "; "

L.extensions = {
	"clj",
	"cljs",
	"cljc",
	"edn",
}

L.keywords = {
	[0] = "def defn defmacro defmulti defmethod defprotocol defrecord deftype fn let loop recur if if-not when when-not do case cond try catch finally ns require use import quote",
	[1] = "true false nil vector list hash-map hash-set atom ref agent deref conj assoc dissoc get count map filter reduce",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_LISP_COMMENT"] = 1,
	["SCE_LISP_DEFAULT"] = 0,
	["SCE_LISP_IDENTIFIER"] = 9,
	["SCE_LISP_KEYWORD"] = 3,
	["SCE_LISP_KEYWORD_KW"] = 4,
	["SCE_LISP_MULTI_COMMENT"] = 12,
	["SCE_LISP_NUMBER"] = 2,
	["SCE_LISP_OPERATOR"] = 10,
	["SCE_LISP_SPECIAL"] = 11,
	["SCE_LISP_STRING"] = 6,
	["SCE_LISP_SYMBOL"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexLisp.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
