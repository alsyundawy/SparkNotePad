#pragma once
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

#ifndef LUACONSOLEDOCK_H
#define LUACONSOLEDOCK_H

#include <QDockWidget>

class ScintillaNext;
class LuaState;

namespace Ui {
class LuaConsoleDock;
}

class LuaConsoleDock : public QDockWidget {
    Q_OBJECT

public:
    explicit LuaConsoleDock(LuaState *l, QWidget *parent = nullptr);
    ~LuaConsoleDock();

    void writeToOutput(const char *s);
    void writeErrorToOutput(const char *s);

    void historyNext();
    void historyPrevious();
    void historyAdd(const QString &line);
    void historyEnd();

    bool eventFilter(QObject *obj, QEvent *event) override;

public slots:
    void runCurrentCommand(void);

private:
    Ui::LuaConsoleDock *ui;

    LuaState *L = nullptr;

    ScintillaNext *output;
    ScintillaNext *input;

    QStringList history;
    int currentHistoryIndex = 0;

    static void setupStyle(ScintillaNext *editor);
};

#endif  // LUACONSOLEDOCK_H
