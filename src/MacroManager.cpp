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

#include "MacroManager.h"
#include "ApplicationSettings.h"

#include <QUrl>
#include <algorithm>

namespace {
QString encodeMacroShortcutKey(const QString &macroName) {
    return QString::fromLatin1(QUrl::toPercentEncoding(macroName));
}
}  // namespace

MacroManager::MacroManager(QObject *parent) : QObject{parent} {
    qInfo(Q_FUNC_INFO);

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    qRegisterMetaTypeStreamOperators<Macro>("Macro");
#else
    // HACK: For some reason this is required to make QVariant recognize it as a valid type
    // see https://stackoverflow.com/q/70974383
    QMetaType::fromType<Macro>().hasRegisteredDataStreamOperators();
#endif

    loadSettings();
}

MacroManager::~MacroManager() {
    saveSettings();
    if (!isCurrentMacroSaved) {
        delete currentMacro;
        currentMacro = Q_NULLPTR;
    }
    qDeleteAll(macros);
    macros.clear();
}

void MacroManager::startRecording(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);
    Q_ASSERT(_isRecording == false);

    _isRecording = true;

    recorder.startRecording(editor);

    emit recordingStarted();
}

void MacroManager::stopRecording() {
    qInfo(Q_FUNC_INFO);
    Q_ASSERT(_isRecording == true);

    _isRecording = false;

    Macro *m = recorder.stopRecording();

    if (m->size() == 0) {
        // If there were no actions recorded, delete it
        delete m;
    } else {
        if (!isCurrentMacroSaved) {
            // The previous current macro wasn't saved and we are getting ready to point to something else, delete it
            delete currentMacro;
        }

        isCurrentMacroSaved = false;
        currentMacro = m;
    }

    emit recordingStopped();
}

void MacroManager::loadSettings() {
    qInfo(Q_FUNC_INFO);

    ApplicationSettings settings;

    int const size = settings.beginReadArray("Macros");
    for (int i = 0; i < size; ++i) {
        settings.setArrayIndex(i);

        const QVariant macroValue = settings.value("Macro");
        if (macroValue.canConvert<Macro>()) {
            macros.append(new Macro(macroValue.value<Macro>()));
        } else {
            qWarning("MacroManager: Skipping invalid Macro");
        }
    }
    settings.endArray();
}

void MacroManager::saveSettings() const {
    qInfo(Q_FUNC_INFO);

    ApplicationSettings settings;

    settings.remove("Macros");

    if (!macros.isEmpty()) {
        settings.beginWriteArray("Macros");
        for (int i = 0; i < macros.size(); ++i) {
            settings.setArrayIndex(i);
            settings.setValue("Macro", QVariant::fromValue(*macros.at(i)));
        }
        settings.endArray();
    }
}

void MacroManager::replayCurrentMacro(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    currentMacro->replay(editor);
}

void MacroManager::saveCurrentMacro(const QString &macroName) {
    qInfo(Q_FUNC_INFO);

    if (currentMacro == Q_NULLPTR) {
        return;
    }

    isCurrentMacroSaved = true;

    currentMacro->setName(macroName);
    macros.append(currentMacro);
}

bool MacroManager::hasMacroNamed(const QString &macroName) const {
    return std::ranges::any_of(macros, [&macroName](const Macro *m) {
        return m != Q_NULLPTR && m->getName().compare(macroName, Qt::CaseInsensitive) == 0;
    });
}

QKeySequence MacroManager::macroShortcut(const QString &macroName) const {
    if (macroName.isEmpty()) {
        return {};
    }
    ApplicationSettings settings;
    settings.beginGroup(QStringLiteral("MacroShortcuts"));
    const QString seqStr = settings.value(encodeMacroShortcutKey(macroName)).toString();
    settings.endGroup();
    return QKeySequence::fromString(seqStr, QKeySequence::PortableText);
}

void MacroManager::setMacroShortcut(const QString &macroName, const QKeySequence &shortcut) {
    if (macroName.isEmpty()) {
        return;
    }
    ApplicationSettings settings;
    settings.beginGroup(QStringLiteral("MacroShortcuts"));
    const QString encodedKey = encodeMacroShortcutKey(macroName);
    if (shortcut.isEmpty()) {
        settings.remove(encodedKey);
    } else {
        settings.setValue(encodedKey, shortcut.toString(QKeySequence::PortableText));
    }
    settings.endGroup();
}

void MacroManager::removeMacroShortcut(const QString &macroName) {
    if (macroName.isEmpty()) {
        return;
    }
    ApplicationSettings settings;
    settings.beginGroup(QStringLiteral("MacroShortcuts"));
    settings.remove(encodeMacroShortcutKey(macroName));
    settings.endGroup();
}

void MacroManager::renameMacroShortcut(const QString &oldName, const QString &newName) {
    if (oldName.isEmpty() || newName.isEmpty() || oldName == newName) {
        return;
    }
    const QKeySequence existing = macroShortcut(oldName);
    removeMacroShortcut(oldName);
    if (!existing.isEmpty()) {
        setMacroShortcut(newName, existing);
    }
}

bool MacroManager::hasCurrentUnsavedMacro() const {
    return currentMacro != Q_NULLPTR && !isCurrentMacroSaved;
}
