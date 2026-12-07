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

#include "ApplicationSettings.h"

#include <QApplication>
#include <QFont>

#define CREATE_SETTING(group, name, lname, type, default)       \
    ApplicationSetting<type> name{#group "/" #name, (default)}; \
    type ApplicationSettings::lname() const {                   \
        return get(name);                                       \
    }                                                           \
    void ApplicationSettings::set##name(const type &val) {      \
        set(name, val);                                         \
        emit lname##Changed(val);                               \
    }

ApplicationSettings::ApplicationSettings(QObject *parent) : QSettings{parent} {}

CREATE_SETTING(Gui, ShowMenuBar, showMenuBar, bool, true)
CREATE_SETTING(Gui, ShowToolBar, showToolBar, bool, true)
CREATE_SETTING(Gui, ShowTabBar, showTabBar, bool, true)
CREATE_SETTING(Gui, ShowStatusBar, showStatusBar, bool, true)
CREATE_SETTING(Gui, CenterSearchDialog, centerSearchDialog, bool, true)

CREATE_SETTING(Gui, TabsClosable, tabsClosable, bool, true)
CREATE_SETTING(Gui, ExitOnLastTabClosed, exitOnLastTabClosed, bool, false)

CREATE_SETTING(Gui, CombineSearchResults, combineSearchResults, bool, false)

CREATE_SETTING(App, RestorePreviousSession, restorePreviousSession, bool, false)
CREATE_SETTING(App, RestoreUnsavedFiles, restoreUnsavedFiles, bool, false)
CREATE_SETTING(App, RestoreTempFiles, restoreTempFiles, bool, false)

CREATE_SETTING(App, DefaultDirectoryBehavior, defaultDirectoryBehavior,
               ApplicationSettings::DefaultDirectoryBehaviorEnum,
               ApplicationSettings::DefaultDirectoryBehaviorEnum::FollowCurrentDocument)
CREATE_SETTING(App, DefaultDirectory, defaultDirectory, QString, QString())

CREATE_SETTING(App, Translation, translation, QString, QStringLiteral(""))

CREATE_SETTING(Editor, ShowWhitespace, showWhitespace, bool, false);
CREATE_SETTING(Editor, ShowEndOfLine, showEndOfLine, bool, false);
CREATE_SETTING(Editor, ShowWrapSymbol, showWrapSymbol, bool, false);
CREATE_SETTING(Editor, ShowIndentGuide, showIndentGuide, bool, true);
CREATE_SETTING(Editor, WordWrap, wordWrap, bool, false)
CREATE_SETTING(Editor, FontName, fontName, QString, QStringLiteral("Courier New"))
CREATE_SETTING(Editor, FontSize, fontSize, int, []() { return qApp->font().pointSize() + 2; })
CREATE_SETTING(Editor, AdditionalWordChars, additionalWordChars, QString, QStringLiteral(""));
CREATE_SETTING(Editor, DefaultEOLMode, defaultEOLMode, QString, QStringLiteral(""))
CREATE_SETTING(Editor, DefaultLanguage, defaultLanguage, QString, QStringLiteral("Text"))
CREATE_SETTING(Editor, URLHighlighting, urlHighlighting, bool, true)
CREATE_SETTING(Editor, UrlThreshold, urlThreshold, int, 5)
CREATE_SETTING(Editor, ShowLineNumbers, showLineNumbers, bool, true)
CREATE_SETTING(Editor, ShowChangeHistory, showChangeHistory, bool, true)
CREATE_SETTING(Editor, AutoCompletion, autoCompletion, bool, false)
CREATE_SETTING(Editor, AutoCloseBrackets, autoCloseBrackets, bool, true)
CREATE_SETTING(Editor, AutoCloseQuotes, autoCloseQuotes, bool, true)
CREATE_SETTING(Editor, ColorPreviewCallTip, colorPreviewCallTip, bool, true)
CREATE_SETTING(Editor, SmartAutoIndent, smartAutoIndent, bool, true)
CREATE_SETTING(Editor, PreserveFileTime, preserveFileTime, bool, false)
CREATE_SETTING(Security, StrictOfflineMode, strictOfflineMode, bool, false)
CREATE_SETTING(Editor, ExtraLineAscent, extraLineAscent, int, 0)
CREATE_SETTING(Editor, ExtraLineDescent, extraLineDescent, int, 0)
CREATE_SETTING(Search, FuzzySearchEnabled, fuzzySearchEnabled, bool, false)
CREATE_SETTING(App, AutoDetectEncoding, autoDetectEncoding, bool, true)
CREATE_SETTING(App, ConfirmSaveAll, confirmSaveAll, bool, false)
CREATE_SETTING(Security, McpServerEnabled, mcpServerEnabled, bool, false)
CREATE_SETTING(Security, McpServerPort, mcpServerPort, int, 0)
CREATE_SETTING(Editor, SpellCheckEnabled, spellCheckEnabled, bool, true)
