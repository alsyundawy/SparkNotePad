/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 *
 * LibFuzzer harness for Lexilla 5.6.0 lexers, folding, and substyle APIs (G9).
 */

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "ILexer.h"
#include "Lexilla.h"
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

// Scintilla Document safely degrades truncated/invalid UTF-8 at EOF without throwing std::out_of_range
// and returns FoldLevel::Base (0x400) for out-of-range lines (see PerLine.cxx), whereas Lexilla TestDocument
// leaves `// TODO: invalid UTF-8` and uses unchecked .at() on lineLevels / lineStates.
class FuzzDocument final : public TestDocument {
public:
    void resetDocument(std::string_view sv) {
        Set(sv);
        m_levels.assign(static_cast<std::size_t>(MaxLine() + 4), 0x400);
        m_states.assign(static_cast<std::size_t>(MaxLine() + 4), 0);
    }

    int SCI_METHOD GetLevel(Sci_Position line) const override {
        if (line < 0 || static_cast<std::size_t>(line) >= m_levels.size()) {
            return 0x400;
        }
        return m_levels[static_cast<std::size_t>(line)];
    }

    int SCI_METHOD SetLevel(Sci_Position line, int level) override {
        if (line < 0 || line > Length() + 4) {
            return 0x400;
        }
        const auto idx = static_cast<std::size_t>(line);
        if (idx >= m_levels.size()) {
            m_levels.resize(idx + 1U, 0x400);
        }
        const int prev = m_levels[idx];
        m_levels[idx] = level;
        return prev;
    }

    int SCI_METHOD GetLineState(Sci_Position line) const override {
        if (line < 0 || static_cast<std::size_t>(line) >= m_states.size()) {
            return 0;
        }
        return m_states[static_cast<std::size_t>(line)];
    }

    int SCI_METHOD SetLineState(Sci_Position line, int state) override {
        if (line < 0 || line > Length() + 4) {
            return 0;
        }
        const auto idx = static_cast<std::size_t>(line);
        if (idx >= m_states.size()) {
            m_states.resize(idx + 1U, 0);
        }
        const int prev = m_states[idx];
        m_states[idx] = state;
        return prev;
    }

    int SCI_METHOD GetCharacterAndWidth(Sci_Position position, Sci_Position *pWidth) const override {
        const Sci_Position len = Length();
        if (position < 0 || position >= len) {
            if (pWidth != nullptr) {
                *pWidth = 1;
            }
            return '\0';
        }
        char lead = '\0';
        GetCharRange(&lead, position, 1);
        const auto ulead = static_cast<unsigned char>(lead);
        if (ulead < 0x80U) {
            if (pWidth != nullptr) {
                *pWidth = 1;
            }
            return ulead;
        }
        int expectedWidth = 1;
        if ((ulead & 0xE0U) == 0xC0U) {
            expectedWidth = 2;
        } else if ((ulead & 0xF0U) == 0xE0U) {
            expectedWidth = 3;
        } else if ((ulead & 0xF8U) == 0xF0U) {
            expectedWidth = 4;
        }
        if (position + expectedWidth > len) {
            if (pWidth != nullptr) {
                *pWidth = 1;
            }
            return ulead;
        }
        return TestDocument::GetCharacterAndWidth(position, pWidth);
    }

private:
    std::vector<int> m_levels;
    std::vector<int> m_states;
};

const std::vector<std::string> &allLexerNames() {
    static const std::vector<std::string> kNames = [] {
        std::vector<std::string> out;
        const int count = GetLexerCount();
        out.reserve(count > 0 ? static_cast<std::size_t>(count) : 0U);
        for (int i = 0; i < count; ++i) {
            std::array<char, 128> buf{};
            GetLexerName(static_cast<unsigned int>(i), buf.data(), static_cast<int>(buf.size()));
            if (buf[0] != '\0') {
                out.emplace_back(buf.data());
            }
        }
        return out;
    }();
    return kNames;
}

}  // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (data == nullptr || size < 2U) {
        return 0;
    }

    const auto &names = allLexerNames();
    if (names.empty()) {
        return 0;
    }

    const std::string &lexerName = names[data[0] % names.size()];
    const size_t clampedLen = std::min<size_t>(size - 1U, 65536U);
    const std::string_view payload(reinterpret_cast<const char *>(data + 1), clampedLen);

    FuzzDocument doc;
    doc.resetDocument(payload);

    LexerPtr lexer(CreateLexer(lexerName.c_str()));
    if (!lexer) {
        return 0;
    }

    lexer->WordListSet(0, "if else for while return struct class function import export true false null");
    lexer->Lex(0, doc.Length(), 0, &doc);
    lexer->Fold(0, doc.Length(), 0, &doc);

    if (const char *bases = lexer->GetSubStyleBases(); bases != nullptr && bases[0] != '\0') {
        const int baseStyle = static_cast<unsigned char>(bases[0]);
        const int start = lexer->AllocateSubStyles(baseStyle, 2);
        if (start >= 0) {
            lexer->SetIdentifiers(start, "foo bar");
            lexer->SetIdentifiers(start + 1, "baz qux");
            lexer->Lex(0, doc.Length(), 0, &doc);
        }
        lexer->FreeSubStyles();
    }

    return 0;
}
