local L = {}

L.lexer = "lisp"

L.singleLineComment = "; "

L.extensions = {
	"rkt",
}

L.keywords = {
	[0] = "define define-syntax lambda let let* letrec if cond case begin and or set! delay quote quasiquote unquote unquote-splicing syntax-rules provide require struct class interface",
	[1] = "#t #f null cons car cdr list vector string boolean? number? pair? symbol?",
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
