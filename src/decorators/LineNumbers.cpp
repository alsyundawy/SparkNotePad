/*
 *
 * This file is part of SparkNotepad.
 *
 * Copyright 2018-2026 Justin Dailey
 * Copyright 2025-2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 * ALSYUNDAWY IT SOLUTION <https://alsyundawy.com>
 *
 * SparkNotepad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Notepad Next is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Notepad Next.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "LineNumbers.h"

#include <array>

using namespace Scintilla;

namespace {
constexpr int countDigits(quint32 x) noexcept {
    constexpr std::array<quint32, 9> thresholds{
        10U, 100U, 1000U, 10000U, 100000U, 1000000U, 10000000U, 100000000U, 1000000000U,
    };
    int digits = 1;
    for (const quint32 threshold : thresholds) {
        if (x < threshold) {
            return digits;
        }
        ++digits;
    }
    return digits;
}
}  // namespace

LineNumbers::LineNumbers(ScintillaNext *editor) : EditorDecorator(editor) {
    editor->setMarginWidthN(0, 0);

    connect(this, &EditorDecorator::stateChanged, editor, [=, this](bool b) {
        if (b) {
            adjustMarginWidth();
        } else {
            editor->setMarginWidthN(0, 0);
        }
    });
}

void LineNumbers::adjustMarginWidth() {
    const sptr_t lineCount = editor->lineCount();
    const sptr_t charWidth = editor->textWidth(STYLE_LINENUMBER, "8");
    const int digits = qMax(countDigits(static_cast<quint32>(lineCount)), 3);
    const int pixelWidth = static_cast<int>(8 + (digits * charWidth));
    editor->setMarginWidthN(0, pixelWidth);
}

void LineNumbers::notify(const NotificationData *pscn) {
    if ((pscn->nmhdr.code == Notification::UpdateUI && FlagSet(pscn->updated, Update::VScroll)) ||
        (pscn->nmhdr.code == Notification::Zoom)) {
        adjustMarginWidth();
    }
}
