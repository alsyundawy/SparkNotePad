local L = {}

L.lexer = "markdown"

L.singleLineComment = "%% "

L.extensions = {
	"mermaid",
	"mmd",
}

L.keywords = {
	[0] = "graph flowchart sequenceDiagram classDiagram stateDiagram erDiagram gantt pie gitGraph quadrantChart xyChart requirementDiagram architecture-beta mindmap timeline C4Context subGraph end click style linkStyle classDef class participant actor loop alt else opt par and rect critical end",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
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
