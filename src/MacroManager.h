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

#ifndef MACROMANAGER_H
#define MACROMANAGER_H

#include "MacroRecorder.h"

#include <QKeySequence>
#include <QObject>

class MacroManager : public QObject {
    Q_OBJECT

public:
    explicit MacroManager(QObject *parent = nullptr);
    virtual ~MacroManager();

    bool isRecording() const;
    QVector<Macro *> &availableMacros() { return macros; };

    void replayCurrentMacro(ScintillaNext *editor);
    void saveCurrentMacro(const QString &macroName);
    [[nodiscard]] bool hasMacroNamed(const QString &macroName) const;
    [[nodiscard]] QKeySequence macroShortcut(const QString &macroName) const;
    void setMacroShortcut(const QString &macroName, const QKeySequence &shortcut);
    void removeMacroShortcut(const QString &macroName);
    void renameMacroShortcut(const QString &oldName, const QString &newName);
    bool hasCurrentUnsavedMacro() const;
    Macro *getCurrentMacro() const { return currentMacro; }

public slots:
    void startRecording(ScintillaNext *editor);
    void stopRecording();

private slots:
    void loadSettings();
    void saveSettings() const;

signals:
    void recordingStarted();
    void recordingStopped();

private:
    MacroRecorder recorder;
    Macro *currentMacro = Q_NULLPTR;
    QVector<Macro *> macros;
    bool _isRecording = false;
    bool isCurrentMacroSaved = false;
};

#endif  // MACROMANAGER_H
