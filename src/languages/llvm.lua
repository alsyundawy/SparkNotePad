local L = {}

L.lexer = "asm"

L.singleLineComment = "; "

L.extensions = {
	"ll",
}

L.keywords = {
	[0] = "define declare target datalayout triple type alloca load store fence cmpxchg atomicrmw getelementptr ret br switch indirectbr invoke resume unreachable add fadd sub fsub mul fmul udiv sdiv fdiv urem srem frem shl lshr ashr and or xor extractelement insertelement shufflevector extractvalue insertvalue phi select call va_arg landingpad trunc zext sext fptrunc fpext fptoui fptosi uitofp sitofp ptrtoint inttoptr bitcast addrspacecast icmp fcmp eq ne ugt uge ult ule sgt sge slt sle oeq ogt oge olt ole one ord ueq une uno true false void half float double x86_fp80 fp128 ppc_fp128 label metadata x86_mmx x86_amx",
}

L.styles = {
	["DEFAULT"] = {
		id = 0,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["COMMENT"] = {
		id = 1,
		fgColor = rgb(0x008000),
		bgColor = rgb(0xFFFFFF),
	},
	["NUMBER"] = {
		id = 2,
		fgColor = rgb(0xFF8000),
		bgColor = rgb(0xFFFFFF),
	},
	["STRING"] = {
		id = 3,
		fgColor = rgb(0x800000),
		bgColor = rgb(0xFFFFFF),
	},
	["OPERATOR"] = {
		id = 4,
		fgColor = rgb(0x000080),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
	["IDENTIFIER"] = {
		id = 5,
		fgColor = rgb(0x000000),
		bgColor = rgb(0xFFFFFF),
	},
	["CPUINSTRUCTION"] = {
		id = 6,
		fgColor = rgb(0x0000FF),
		bgColor = rgb(0xFFFFFF),
		fontStyle = 1,
	},
}

-- BEGIN SPARKNOTEPAD METADATA
L.isAlias = true
L.substyles = false
L.noKeywords = false
L.styleMap = {
	["SCE_ASM_CHARACTER"] = 12,
	["SCE_ASM_COMMENT"] = 1,
	["SCE_ASM_COMMENTBLOCK"] = 11,
	["SCE_ASM_COMMENTDIRECTIVE"] = 15,
	["SCE_ASM_CPUINSTRUCTION"] = 6,
	["SCE_ASM_DEFAULT"] = 0,
	["SCE_ASM_DIRECTIVE"] = 9,
	["SCE_ASM_DIRECTIVEOPERAND"] = 10,
	["SCE_ASM_EXTINSTRUCTION"] = 14,
	["SCE_ASM_IDENTIFIER"] = 5,
	["SCE_ASM_MATHINSTRUCTION"] = 7,
	["SCE_ASM_NUMBER"] = 2,
	["SCE_ASM_OPERATOR"] = 4,
	["SCE_ASM_REGISTER"] = 8,
	["SCE_ASM_STRING"] = 3,
	["SCE_ASM_STRINGBACKQUOTE"] = 16,
	["SCE_ASM_STRINGEOL"] = 13,
}
L.provenance = {
	source = "thirdparty/lexilla/lexers/LexAsm.cxx",
	license = "HPND/MIT (Lexilla License.txt)",
	version = "5.6.0",
}
-- END SPARKNOTEPAD METADATA

return L
