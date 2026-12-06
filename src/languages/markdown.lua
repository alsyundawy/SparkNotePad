local L = {}

L.lexer = "markdown"

L.disableFoldMargin = true

L.extensions = {
    "md",
    "markdown",
    "mdown",
    "mkdn",
    "mkd",
    "mdwn",
    "mdtxt",
    "mdtext",
}

L.styles = {
    ["DEFAULT"] = {
        id = 0,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
    },
    ["SCE_MARKDOWN_STRONG1"] = {
        id = 2,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_STRONG2"] = {
        id = 3,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_EM1"] = {
        id = 4,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 2,
    },
    ["SCE_MARKDOWN_EM2"] = {
        id = 5,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 2,
    },
    ["SCE_MARKDOWN_HEADER1"] = {
        id = 6,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_HEADER2"] = {
        id = 7,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_HEADER3"] = {
        id = 8,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_HEADER4"] = {
        id = 9,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_HEADER5"] = {
        id = 10,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_HEADER6"] = {
        id = 11,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_PRECHAR"] = {
        id = 12,
        fgColor = rgb(0x000000),
        bgColor = rgb(0xEEEEAA),
    },
    ["SCE_MARKDOWN_ULIST_ITEM"] = {
        id = 13,
        fgColor = rgb(0x555555),
        bgColor = rgb(0xFFFFFF),
    },
    ["SCE_MARKDOWN_OLIST_ITEM"] = {
        id = 14,
        fgColor = rgb(0x555555),
        bgColor = rgb(0xFFFFFF),
    },
    ["SCE_MARKDOWN_OLIST_ITEM"] = {
        id = 15,
        fgColor = rgb(0x000088),
        bgColor = rgb(0xFFFFFF),
    },
    ["SCE_MARKDOWN_STRIKEOUT"] = {
        id = 16,
        fgColor = rgb(0x18453B),
        bgColor = rgb(0xA9BA9D),
    },
    ["SCE_MARKDOWN_HRULE"] = {
        id = 17,
        fgColor = rgb(0x555555),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_LINK"] = {
        id = 18,
        fgColor = rgb(0x0000AA),
        bgColor = rgb(0xFFFFFF),
        fontStyle = 4,
    },
    ["SCE_MARKDOWN_CODE"] = {
        id = 19,
        fgColor = rgb(0x000088),
        bgColor = rgb(0xEEEEEE),
    },
    ["SCE_MARKDOWN_CODE2"] = {
        id = 20,
        fgColor = rgb(0x000088),
        bgColor = rgb(0xEEEEEE),
    },
    ["SCE_MARKDOWN_CODEBK"] = {
        id = 21,
        fgColor = rgb(0x000088),
        bgColor = rgb(0xEEEEEE),
    },
    ["SCE_MARKDOWN_FRONT_MARK"] = {
        id = 22,
        fgColor = rgb(0x888888),
        bgColor = rgb(0xF8F8F8),
        fontStyle = 1,
    },
    ["SCE_MARKDOWN_FRONT"] = {
        id = 23,
        fgColor = rgb(0x008000),
        bgColor = rgb(0xF8F8F8),
    },
    ["SCE_MARKDOWN_FRONT_KEY"] = {
        id = 24,
        fgColor = rgb(0x000088),
        bgColor = rgb(0xF8F8F8),
        fontStyle = 1,
    },
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = true
L.noKeywordsReason = "Markdown syntax is delimiter-driven (0 wordListSets)."
L.styleMap = {
	["SCE_MARKDOWN_BLOCKQUOTE"] = 15,
	["SCE_MARKDOWN_CODE"] = 19,
	["SCE_MARKDOWN_CODE2"] = 20,
	["SCE_MARKDOWN_CODEBK"] = 21,
	["SCE_MARKDOWN_DEFAULT"] = 0,
	["SCE_MARKDOWN_EM1"] = 4,
	["SCE_MARKDOWN_EM2"] = 5,
	["SCE_MARKDOWN_FRONT"] = 23,
	["SCE_MARKDOWN_FRONT_KEY"] = 24,
	["SCE_MARKDOWN_FRONT_MARK"] = 22,
	["SCE_MARKDOWN_HEADER1"] = 6,
	["SCE_MARKDOWN_HEADER2"] = 7,
	["SCE_MARKDOWN_HEADER3"] = 8,
	["SCE_MARKDOWN_HEADER4"] = 9,
	["SCE_MARKDOWN_HEADER5"] = 10,
	["SCE_MARKDOWN_HEADER6"] = 11,
	["SCE_MARKDOWN_HRULE"] = 17,
	["SCE_MARKDOWN_LINE_BEGIN"] = 1,
	["SCE_MARKDOWN_LINK"] = 18,
	["SCE_MARKDOWN_OLIST_ITEM"] = 14,
	["SCE_MARKDOWN_PRECHAR"] = 12,
	["SCE_MARKDOWN_STRIKEOUT"] = 16,
	["SCE_MARKDOWN_STRONG1"] = 2,
	["SCE_MARKDOWN_STRONG2"] = 3,
	["SCE_MARKDOWN_ULIST_ITEM"] = 13,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexMarkdown.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
