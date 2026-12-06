local L = {}

L.lexer = "bib"

L.singleLineComment = "% "

L.extensions = {
	"bib",
}

L.keywords = {
	[0] = "article book booklet inbook incollection inproceedings manual mastersthesis misc phdthesis proceedings techreport unpublished string comment preamble",
	[1] = "author title journal year volume number pages month note key publisher editor series address edition booktitle organization howpublished school institution",
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = false
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_BIBTEX_COMMENT"] = 6,
	["SCE_BIBTEX_DEFAULT"] = 0,
	["SCE_BIBTEX_ENTRY"] = 1,
	["SCE_BIBTEX_KEY"] = 3,
	["SCE_BIBTEX_PARAMETER"] = 4,
	["SCE_BIBTEX_UNKNOWN_ENTRY"] = 2,
	["SCE_BIBTEX_VALUE"] = 5,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexBibTeX.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
