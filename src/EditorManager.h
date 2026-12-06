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

#ifndef EDITORMANAGER_H
#define EDITORMANAGER_H

#include <QMutableListIterator>
#include <QObject>
#include <QPointer>

class ApplicationSettings;
class ScintillaNext;

class EditorManager : public QObject {
    Q_OBJECT

public:
    explicit EditorManager(ApplicationSettings *settings, QObject *parent = nullptr);

    ScintillaNext *createEditor(const QString &name);
    ScintillaNext *createEditorFromFile(const QString &filePath, bool tryToCreate = false);

    ScintillaNext *getEditorByFilePath(const QString &filePath);

    void manageEditor(ScintillaNext *editor);
    QList<QPointer<ScintillaNext>> getEditors() {
        purgeOldEditorPointers();
        return editors;
    }

signals:
    void editorCreated(ScintillaNext *editor);
    void editorClosed(ScintillaNext *editor);

private:
    void setupEditor(ScintillaNext *editor) const;
    void setupDisplaySettingsConnections();
    void setupEditorDecoratorConnections();
    void setupWrapAndWhitespaceConnections();
    void setupFontAndGuideConnections();
    void setupUrlDecoratorConnections();
    void setupFeatureDecoratorConnections();
    void setupLineSpacingConnections();
    void purgeOldEditorPointers() {
        QMutableListIterator it(editors);
        while (it.hasNext()) {
            if (it.next().isNull()) {
                it.remove();
            }
        }
    }
    static int detectEOLMode(const ScintillaNext *editor);

    QList<QPointer<ScintillaNext>> editors;
    ApplicationSettings *settings;
};

#endif  // EDITORMANAGER_H
