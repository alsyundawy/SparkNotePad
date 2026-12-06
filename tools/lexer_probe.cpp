/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 *
 * Non-GUI runtime lexer probe for Lexilla/Scintilla ILexer5 catalog verification (G3).
 */

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

#include "ILexer.h"
#include "Lexilla.h"
#include "Scintilla.h"
#include "TestDocument.h"

namespace {

struct LexerReleaser {
    void operator()(Scintilla::ILexer5 *lexer) const noexcept {
        if (lexer != nullptr) {
            lexer->Release();
        }
    }
};

using LexerPtr = std::unique_ptr<Scintilla::ILexer5, LexerReleaser>;

std::string jsonEscape(std::string_view input) {
    std::string out;
    out.reserve(input.size() + 8);
    for (const unsigned char uc : input) {
        switch (uc) {
            case '"':
                out += "\\\"";
                break;
            case '\\':
                out += "\\\\";
                break;
            case '\b':
                out += "\\b";
                break;
            case '\f':
                out += "\\f";
                break;
            case '\n':
                out += "\\n";
                break;
            case '\r':
                out += "\\r";
                break;
            case '\t':
                out += "\\t";
                break;
            default:
                if (uc < 0x20U) {
                    char buf[7];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned int>(uc));
                    out += buf;
                } else {
                    out.push_back(static_cast<char>(uc));
                }
                break;
        }
    }
    return out;
}

std::string safeStr(const char *ptr) {
    return ptr != nullptr ? std::string(ptr) : std::string();
}

std::vector<std::string> splitNewlines(const char *raw) {
    std::vector<std::string> result;
    if (raw == nullptr || raw[0] == '\0') {
        return result;
    }
    const std::string_view sv(raw);
    std::size_t start = 0;
    while (start <= sv.size()) {
        const std::size_t pos = sv.find('\n', start);
        if (pos == std::string_view::npos) {
            std::string_view tail = sv.substr(start);
            if (!tail.empty() && tail.back() == '\r') {
                tail.remove_suffix(1);
            }
            if (!tail.empty()) {
                result.emplace_back(tail);
            }
            break;
        }
        std::string_view line = sv.substr(start, pos - start);
        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }
        result.emplace_back(line);
        start = pos + 1;
    }
    while (!result.empty() && result.back().empty()) {
        result.pop_back();
    }
    return result;
}

std::string propertyTypeName(int propType) {
    switch (propType) {
        case SC_TYPE_BOOLEAN:
            return "boolean";
        case SC_TYPE_INTEGER:
            return "integer";
        case SC_TYPE_STRING:
            return "string";
        default:
            return "unknown";
    }
}

struct PropertyInfo {
    std::string name;
    int type = 0;
    std::string typeName;
    std::string description;
    std::string defaultValue;
};

struct StyleInfo {
    int id = 0;
    std::string name;
    std::string tags;
    std::string description;
};

struct LexerRecord {
    std::string catalogName;
    std::string reportedName;
    int identifier = 0;
    int abiVersion = 0;
    std::vector<std::string> wordListSets;
    std::vector<PropertyInfo> properties;
    std::vector<StyleInfo> namedStyles;
    std::vector<int> subStyleBases;
};

bool probeSingleLexer(const std::string &catalogName, LexerRecord &outRecord, std::string &errMsg) {
    LexerPtr lexer(CreateLexer(catalogName.c_str()));
    if (!lexer) {
        errMsg = "CreateLexer(\"" + catalogName + "\") returned nullptr";
        return false;
    }

    outRecord.catalogName = catalogName;
    outRecord.reportedName = safeStr(lexer->GetName());
    outRecord.identifier = lexer->GetIdentifier();
    outRecord.abiVersion = lexer->Version();
    outRecord.wordListSets = splitNewlines(lexer->DescribeWordListSets());

    std::vector<std::string> propNames = splitNewlines(lexer->PropertyNames());
    std::sort(propNames.begin(), propNames.end());
    for (const std::string &propName : propNames) {
        if (propName.empty()) {
            continue;
        }
        PropertyInfo info;
        info.name = propName;
        info.type = lexer->PropertyType(propName.c_str());
        info.typeName = propertyTypeName(info.type);
        info.description = safeStr(lexer->DescribeProperty(propName.c_str()));
        info.defaultValue = safeStr(lexer->PropertyGet(propName.c_str()));
        outRecord.properties.push_back(std::move(info));
    }

    const int numNamedStyles = lexer->NamedStyles();
    for (int s = 0; s < numNamedStyles; ++s) {
        StyleInfo sInfo;
        sInfo.id = s;
        sInfo.name = safeStr(lexer->NameOfStyle(s));
        sInfo.tags = safeStr(lexer->TagsOfStyle(s));
        sInfo.description = safeStr(lexer->DescriptionOfStyle(s));
        outRecord.namedStyles.push_back(std::move(sInfo));
    }

    const char *basesRaw = lexer->GetSubStyleBases();
    if (basesRaw != nullptr) {
        for (const unsigned char *p = reinterpret_cast<const unsigned char *>(basesRaw); *p != 0; ++p) {
            outRecord.subStyleBases.push_back(static_cast<int>(*p));
        }
    }

    return true;
}

void writeLexerJson(std::ostream &os, const LexerRecord &rec, const std::string &indent) {
    os << indent << "{\n";
    os << indent << "  \"name\": \"" << jsonEscape(rec.catalogName) << "\",\n";
    os << indent << "  \"reportedName\": \"" << jsonEscape(rec.reportedName) << "\",\n";
    os << indent << "  \"identifier\": " << rec.identifier << ",\n";
    os << indent << "  \"abiVersion\": " << rec.abiVersion << ",\n";

    os << indent << "  \"wordListSets\": [";
    for (std::size_t i = 0; i < rec.wordListSets.size(); ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << "\"" << jsonEscape(rec.wordListSets[i]) << "\"";
    }
    os << "],\n";

    os << indent << "  \"properties\": [";
    if (!rec.properties.empty()) {
        os << "\n";
        for (std::size_t i = 0; i < rec.properties.size(); ++i) {
            const auto &p = rec.properties[i];
            os << indent << "    {\"name\": \"" << jsonEscape(p.name) << "\", \"type\": " << p.type
               << ", \"typeName\": \"" << jsonEscape(p.typeName) << "\", \"description\": \""
               << jsonEscape(p.description) << "\", \"defaultValue\": \"" << jsonEscape(p.defaultValue) << "\"}";
            if (i + 1 < rec.properties.size()) {
                os << ",";
            }
            os << "\n";
        }
        os << indent << "  ";
    }
    os << "],\n";

    os << indent << "  \"namedStyles\": [";
    if (!rec.namedStyles.empty()) {
        os << "\n";
        for (std::size_t i = 0; i < rec.namedStyles.size(); ++i) {
            const auto &s = rec.namedStyles[i];
            os << indent << "    {\"id\": " << s.id << ", \"name\": \"" << jsonEscape(s.name) << "\", \"tags\": \""
               << jsonEscape(s.tags) << "\", \"description\": \"" << jsonEscape(s.description) << "\"}";
            if (i + 1 < rec.namedStyles.size()) {
                os << ",";
            }
            os << "\n";
        }
        os << indent << "  ";
    }
    os << "],\n";

    os << indent << "  \"subStyleBases\": [";
    for (std::size_t i = 0; i < rec.subStyleBases.size(); ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << rec.subStyleBases[i];
    }
    os << "]\n";
    os << indent << "}";
}

int runSelfTest() {
    if (jsonEscape("a\tb\nc\"d\\e\x01") != "a\\tb\\nc\\\"d\\\\e\\u0001") {
        std::cerr << "[FAIL] jsonEscape failed escape edge case\n";
        return 1;
    }
    if (jsonEscape("café") != "café") {
        std::cerr << "[FAIL] jsonEscape corrupted UTF-8 bytes\n";
        return 1;
    }
    if (!splitNewlines(nullptr).empty() || !splitNewlines("").empty()) {
        std::cerr << "[FAIL] splitNewlines failed null/empty input\n";
        return 1;
    }
    const auto lines = splitNewlines("Primary keywords\r\nSecondary keywords\n\n");
    if (lines.size() != 2 || lines[0] != "Primary keywords" || lines[1] != "Secondary keywords") {
        std::cerr << "[FAIL] splitNewlines failed CRLF/trailing handling\n";
        return 1;
    }
    LexerRecord dummy;
    std::string err;
    if (probeSingleLexer("__sparknotepad_nonexistent_lexer__", dummy, err)) {
        std::cerr << "[FAIL] probeSingleLexer succeeded for nonexistent lexer\n";
        return 1;
    }
    if (GetLexerCount() < 125) {
        std::cerr << "[FAIL] GetLexerCount() < 125\n";
        return 1;
    }
    std::cout << "[PASS] lexer_probe self-test passed (catalog count=" << GetLexerCount() << ").\n";
    return 0;
}

int runBench() {
    struct TargetSpec {
        const char *name;
        const char *line;
    };
    static constexpr std::array<TargetSpec, 4> kTargets{{
        {"cpp", "int main(int argc, char **argv) { /* block comment */ return argc + 42; }\n"},
        {"python", "def compute(x: int) -> str:\n    # comment\n    return f'val={x * 2}'\n"},
        {"json", "{\"key\": \"value\", \"nums\": [1, 2, 3, true, false, null]}\n"},
        {"markdown", "# Heading\n\n- **Bold** item with `inline code` and [link](https://example.com)\n"},
    }};

    constexpr std::size_t kTenMb = std::size_t{10} * 1024U * 1024U;
    std::cout << "{\n";
    for (std::size_t idx = 0; idx < kTargets.size(); ++idx) {
        const auto &spec = kTargets[idx];
        std::string buf;
        buf.reserve(kTenMb + 128U);
        while (buf.size() < kTenMb) {
            buf.append(spec.line);
        }
        buf.resize(kTenMb);

        TestDocument doc;
        doc.Set(buf);
        const LexerPtr lexer(CreateLexer(spec.name));
        if (!lexer) {
            return 1;
        }
        lexer->WordListSet(0, "int return def if else for while class import true false null");

        const auto t0 = std::chrono::steady_clock::now();
        lexer->Lex(0, doc.Length(), 0, &doc);
        const auto t1 = std::chrono::steady_clock::now();
        const double secs = std::chrono::duration<double>(t1 - t0).count();
        const double mbPerSec = secs > 0.0 ? (10.0 / secs) : 0.0;
        std::cout << "  \"" << spec.name << "_10mb_mb_per_s\": " << mbPerSec << ",\n";
    }

    const auto cyc0 = std::chrono::steady_clock::now();
    for (int i = 0; i < 50; ++i) {
        TestDocument doc;
        doc.Set("int x = 1; // cycle check\n");
        const LexerPtr lexer(CreateLexer("cpp"));
        if (!lexer) {
            return 1;
        }
        lexer->Lex(0, doc.Length(), 0, &doc);
    }
    const auto cyc1 = std::chrono::steady_clock::now();
    const double cycMs = std::chrono::duration<double, std::milli>(cyc1 - cyc0).count();
    std::cout << "  \"cycles_50_ms\": " << cycMs << "\n";
    std::cout << "}\n";
    return 0;
}

}  // namespace

int main(int argc, const char *const argv[]) {
    try {
        bool listNames = false;
        bool selfTest = false;
        bool benchMode = false;
        std::string singleProbe;

        for (int i = 1; i < argc; ++i) {
            const std::string_view arg(argv[i]);
            if (arg == "--emit-manifest") {
                // Default mode emits the full JSON manifest.
            } else if (arg == "--list-names") {
                listNames = true;
            } else if (arg == "--self-test") {
                selfTest = true;
            } else if (arg == "--bench") {
                benchMode = true;
            } else if (arg == "--probe" && i + 1 < argc) {
                singleProbe = argv[++i];
            } else {
                std::cerr << "Usage: lexer_probe [--emit-manifest | --list-names | --probe <name> | --self-test | "
                             "--bench]\n";
                return 2;
            }
        }

        if (selfTest) {
            return runSelfTest();
        }
        if (benchMode) {
            return runBench();
        }

        if (!singleProbe.empty()) {
            LexerRecord rec;
            std::string err;
            if (!probeSingleLexer(singleProbe, rec, err)) {
                std::cerr << "[ERROR] " << err << '\n';
                return 1;
            }
            writeLexerJson(std::cout, rec, "");
            std::cout << '\n';
            return 0;
        }

        const int lexerCount = GetLexerCount();
        if (lexerCount <= 0) {
            std::cerr << "[ERROR] GetLexerCount() returned " << lexerCount << '\n';
            return 1;
        }

        std::vector<std::string> names;
        names.reserve(static_cast<std::size_t>(lexerCount));
        for (int i = 0; i < lexerCount; ++i) {
            char buf[256] = {};
            GetLexerName(static_cast<unsigned int>(i), buf, static_cast<int>(sizeof(buf)));
            if (buf[0] == '\0') {
                std::cerr << "[ERROR] Empty lexer name at index " << i << '\n';
                return 1;
            }
            names.emplace_back(buf);
        }

        std::sort(names.begin(), names.end());

        if (listNames) {
            for (const std::string &name : names) {
                std::cout << name << '\n';
            }
            return 0;
        }

        std::vector<LexerRecord> records;
        records.reserve(names.size());
        for (const std::string &name : names) {
            LexerRecord rec;
            std::string err;
            if (!probeSingleLexer(name, rec, err)) {
                std::cerr << "[ERROR] " << err << '\n';
                return 1;
            }
            records.push_back(std::move(rec));
        }

        std::cout << "{\n";
        std::cout << "  \"namespace\": \"" << jsonEscape(safeStr(GetNameSpace())) << "\",\n";
        std::cout << "  \"count\": " << records.size() << ",\n";
        std::cout << "  \"lexers\": [\n";
        for (std::size_t i = 0; i < records.size(); ++i) {
            writeLexerJson(std::cout, records[i], "    ");
            if (i + 1 < records.size()) {
                std::cout << ",";
            }
            std::cout << "\n";
        }
        std::cout << "  ]\n";
        std::cout << "}\n";

        return 0;
    } catch (const std::exception &ex) {
        std::cerr << "[ERROR] Unhandled exception in lexer_probe: " << ex.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "[ERROR] Unknown exception in lexer_probe\n";
        return 1;
    }
}
