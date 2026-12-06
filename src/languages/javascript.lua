local L = {}

L.lexer = "cpp"

L.singleLineComment = "// "

L.extensions = {
    "js",
    "mjs",
    "cjs",
    "jsm",
    "jsx",
}

L.properties = {
    ["lexer.cpp.backquoted.strings"] = "1",
}

L.keywords = {
    [0] = "abstract async await boolean break byte case catch char class const continue debugger default delete do double else enum export extends final finally float for function goto if implements import in instanceof int interface let long native new null of package private protected public return short static super switch synchronized this throw throws transient try typeof var void volatile while with true false prototype yield from as",
    [1] = "Array Date eval hasOwnProperty Infinity isFinite isNaN isPrototypeOf Math NaN Number Object prototype String toString undefined valueOf",
    [3] = "alert all anchor anchors area assign blur button checkbox clearInterval clearTimeout clientInformation close closed confirm constructor crypto decodeURI decodeURIComponent defaultStatus document element elements embed embeds encodeURI encodeURIComponent escape event fileUpload focus form forms frame innerHeight innerWidth layer layers link location mimeTypes navigate navigator frames frameRate hidden history image images offscreenBuffering onblur onclick onerror onfocus onkeydown onkeypress onkeyup onmouseover onload onmouseup onmousedown onsubmit open opener option outerHeight outerWidth packages pageXOffset pageYOffset parent parseFloat parseInt password pkcs11 plugin prompt propertyIsEnum radio reset screenX screenY scroll secure select self setInterval setTimeout status submit taint text textarea top unescape untaint window",
}

L.styles = {
    ["DEFAULT"] = {
        id = 11,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
    },
    ["INSTRUCTION WORD"] = {
        id = 5,
        fgColor = rgb(0x0000FF),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["TYPE WORD"] = {
        id = 16,
        fgColor = rgb(0x8000FF),
        bgColor = rgb(0xFFFFFF),
    },
    ["WINDOW INSTRUCTION"] = {
        id = 19,
        fgColor = rgb(0x804000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["NUMBER"] = {
        id = 4,
        fgColor = rgb(0xFF8000),
        bgColor = rgb(0xFFFFFF),
    },
    ["STRING"] = {
        id = 6,
        fgColor = rgb(0x808080),
        bgColor = rgb(0xFFFFFF),
    },
    ["STRINGRAW"] = {
        id = 20,
        fgColor = rgb(0x000080),
        bgColor = rgb(0xC0C0C0),
    },
    ["CHARACTER"] = {
        id = 7,
        fgColor = rgb(0x808080),
        bgColor = rgb(0xFFFFFF),
    },
    ["OPERATOR"] = {
        id = 10,
        fgColor = rgb(0x000080),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["VERBATIM"] = {
        id = 13,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
    },
    ["REGEX"] = {
        id = 14,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["COMMENT"] = {
        id = 1,
        fgColor = rgb(0x008000),
        bgColor = rgb(0xFFFFFF),
    },
    ["COMMENT LINE"] = {
        id = 2,
        fgColor = rgb(0x008000),
        bgColor = rgb(0xFFFFFF),
    },
    ["COMMENT DOC"] = {
        id = 3,
        fgColor = rgb(0x008080),
        bgColor = rgb(0xFFFFFF),
    },
    ["COMMENT LINE DOC"] = {
        id = 15,
        fgColor = rgb(0x008080),
        bgColor = rgb(0xFFFFFF),
    },
    ["COMMENT DOC KEYWORD"] = {
        id = 17,
        fgColor = rgb(0x008080),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["COMMENT DOC KEYWORD ERROR"] = {
        id = 18,
        fgColor = rgb(0x008080),
        bgColor = rgb(0xFFFFFF),
    },
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_C_CHARACTER"] = 7,
	["SCE_C_COMMENT"] = 1,
	["SCE_C_COMMENTDOC"] = 3,
	["SCE_C_COMMENTDOCKEYWORD"] = 17,
	["SCE_C_COMMENTDOCKEYWORDERROR"] = 18,
	["SCE_C_COMMENTLINE"] = 2,
	["SCE_C_COMMENTLINEDOC"] = 15,
	["SCE_C_DEFAULT"] = 0,
	["SCE_C_ESCAPESEQUENCE"] = 27,
	["SCE_C_GLOBALCLASS"] = 19,
	["SCE_C_HASHQUOTEDSTRING"] = 22,
	["SCE_C_IDENTIFIER"] = 11,
	["SCE_C_NUMBER"] = 4,
	["SCE_C_OPERATOR"] = 10,
	["SCE_C_PREPROCESSOR"] = 9,
	["SCE_C_PREPROCESSORCOMMENT"] = 23,
	["SCE_C_PREPROCESSORCOMMENTDOC"] = 24,
	["SCE_C_REGEX"] = 14,
	["SCE_C_STRING"] = 6,
	["SCE_C_STRINGEOL"] = 12,
	["SCE_C_STRINGRAW"] = 20,
	["SCE_C_TASKMARKER"] = 26,
	["SCE_C_TRIPLEVERBATIM"] = 21,
	["SCE_C_USERLITERAL"] = 25,
	["SCE_C_UUID"] = 8,
	["SCE_C_VERBATIM"] = 13,
	["SCE_C_WORD"] = 5,
	["SCE_C_WORD2"] = 16,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexCPP.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
