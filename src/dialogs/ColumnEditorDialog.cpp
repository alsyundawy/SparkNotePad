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

#include <algorithm>
#include <utility>
#include <vector>
#include "ColumnEditorDialog.h"
#include "UndoAction.h"
#include "ui_ColumnEditorDialog.h"

ColumnEditorDialog::ColumnEditorDialog(MainWindow *parent)
    : QDialog(parent), ui(new Ui::ColumnEditorDialog), parent(parent) {
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);

    ui->setupUi(this);

    ui->sbxStart->setMaximum(std::numeric_limits<int>::max());
    ui->sbxStart->setMinimum(std::numeric_limits<int>::min());

    ui->sbxStep->setMaximum(std::numeric_limits<int>::max());
    ui->sbxStep->setMinimum(std::numeric_limits<int>::min());

    connect(ui->gbxText, &QGroupBox::toggled, ui->gbxNumbers, [=, this](bool on) { ui->gbxNumbers->setChecked(!on); });

    connect(ui->gbxNumbers, &QGroupBox::toggled, ui->gbxText, [=, this](bool on) { ui->gbxText->setChecked(!on); });

    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, [=, this] {
        if (ui->gbxText->isChecked() && !ui->txtText->text().isEmpty()) {
            insertTextStartingAtCurrentColumn([=, this] { return ui->txtText->text(); });
        } else if (ui->gbxNumbers->isChecked()) {
            int currentValue = ui->sbxStart->value();
            insertTextStartingAtCurrentColumn([&currentValue, this] {
                const QString s = QString::number(currentValue);
                currentValue += ui->sbxStep->value();
                return s;
            });
        }
    });

    ui->txtText->setFocus();
}

ColumnEditorDialog::~ColumnEditorDialog() {
    delete ui;
}

void ColumnEditorDialog::insertTextStartingAtCurrentColumn(const std::function<QString()> &f) {
    ScintillaNext *editor = parent->currentEditor();

    if (editor->selectionMode() == SC_SEL_STREAM && editor->selections() == 1 && editor->selectionEmpty()) {
        const sptr_t currentPos = editor->selectionNCaret(0);

        // If the cursor is in virtual space, the call to selectionNCaretVirtualSpace will be > 0
        const int currentColumn = static_cast<int>(editor->column(currentPos) + editor->selectionNCaretVirtualSpace(0));

        const UndoAction ua(editor);
        for (int line = static_cast<int>(editor->lineFromPosition(currentPos)); line < editor->lineCount(); ++line) {
            insertTextAtColumn(editor, line, currentColumn, f());
        }
    } else /* if (editor->selectionMode() == SC_SEL_RECTANGLE || editor->selections() > 0)*/ {
        const int totalSelections = static_cast<int>(editor->selections());
        std::vector<std::pair<sptr_t, sptr_t>> ranges;
        ranges.reserve(static_cast<size_t>(totalSelections));
        for (int selection = 0; selection < totalSelections; ++selection) {
            const sptr_t start = editor->selectionNStart(selection) + editor->selectionNStartVirtualSpace(selection);
            const sptr_t end = editor->selectionNEnd(selection) + editor->selectionNEndVirtualSpace(selection);
            ranges.emplace_back(qMin(start, end), qMax(start, end));
        }
        // Sort bottom-to-top so earlier replacements do not shift subsequent byte offsets.
        std::ranges::sort(ranges, [](const auto &a, const auto &b) {
            return a.first > b.first || (a.first == b.first && a.second > b.second);
        });

        const UndoAction ua(editor);
        for (const auto &[start, end] : ranges) {
            editor->setTargetRange(start, end);
            editor->replaceTarget(-1, f().toUtf8().constData());
        }
    }
}

void ColumnEditorDialog::insertTextAtColumn(ScintillaNext *editor, int line, int column, const QString &str) {
    const sptr_t lineEndPosition = editor->lineEndPosition(line);
    const int lineEndColumn = static_cast<int>(editor->column(lineEndPosition));

    // If the line does not end past the needed column, then use the left over as virtual space
    if (lineEndColumn < column) {
        editor->setTargetRange(lineEndPosition, lineEndPosition);

        editor->setTargetStartVirtualSpace(column - lineEndColumn);
        editor->setTargetEndVirtualSpace(column - lineEndColumn);
    } else {
        const sptr_t pos = editor->findColumn(line, column);

        editor->setTargetRange(pos, pos);
    }

    editor->replaceTarget(-1, str.toUtf8().constData());
}
