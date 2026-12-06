local L = {}

L.lexer = "asciidoc"

L.singleLineComment = "// "

L.extensions = {
	"adoc",
	"asciidoc",
}

L.keywords = {
	[0] = "include ifdef ifndef endif tag end link image footnote callout audio video",
	[1] = "note tip warning caution important caption toc doctype author title",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_ASCIIDOC_ATTRIB"] = 21,
	["SCE_ASCIIDOC_ATTRIBVAL"] = 22,
	["SCE_ASCIIDOC_BLOCKQUOTE"] = 13,
	["SCE_ASCIIDOC_CODEBK"] = 15,
	["SCE_ASCIIDOC_COMMENT"] = 17,
	["SCE_ASCIIDOC_COMMENTBK"] = 18,
	["SCE_ASCIIDOC_DEFAULT"] = 0,
	["SCE_ASCIIDOC_EM1"] = 3,
	["SCE_ASCIIDOC_EM2"] = 4,
	["SCE_ASCIIDOC_HEADER1"] = 5,
	["SCE_ASCIIDOC_HEADER2"] = 6,
	["SCE_ASCIIDOC_HEADER3"] = 7,
	["SCE_ASCIIDOC_HEADER4"] = 8,
	["SCE_ASCIIDOC_HEADER5"] = 9,
	["SCE_ASCIIDOC_HEADER6"] = 10,
	["SCE_ASCIIDOC_LINK"] = 14,
	["SCE_ASCIIDOC_LITERAL"] = 19,
	["SCE_ASCIIDOC_LITERALBK"] = 20,
	["SCE_ASCIIDOC_MACRO"] = 23,
	["SCE_ASCIIDOC_OLIST_ITEM"] = 12,
	["SCE_ASCIIDOC_PASSBK"] = 16,
	["SCE_ASCIIDOC_STRONG1"] = 1,
	["SCE_ASCIIDOC_STRONG2"] = 2,
	["SCE_ASCIIDOC_ULIST_ITEM"] = 11,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAsciidoc.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
