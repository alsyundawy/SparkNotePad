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

#pragma once

#include <cstdint>
#include <functional>

#include <QObject>
#include <QSettings>
#include <QString>
#include <QMetaEnum>

template <typename T>
class ApplicationSetting {
public:
    explicit ApplicationSetting(const char *const key, T defaultValue = T())
        : mKey(key), mDefault(std::move(defaultValue)), mCallable(nullptr) {}

    explicit ApplicationSetting(const char *const key, std::function<T()> callable)
        : mKey(key), mDefault(T()), mCallable(std::move(callable)) {}

    T getDefault() const { return mCallable ? mCallable() : mDefault; }
    const char *key() const { return mKey; }

private:
    const char *const mKey;
    const T mDefault;
    std::function<T()> mCallable;
};

#define DEFINE_SETTING(name, lname, type) \
public:                                   \
    type lname() const;                   \
public slots:                             \
    void set##name(const type &val);      \
    Q_SIGNAL                              \
    void lname##Changed(const type &val);

class ApplicationSettings : public QSettings {  // NOSONAR(cpp:S1448)
    Q_OBJECT

public:
    explicit ApplicationSettings(QObject *parent = nullptr);

    enum class DefaultDirectoryBehaviorEnum : std::uint8_t { FollowCurrentDocument, RememberLastUsed, HardCoded };
    Q_ENUM(DefaultDirectoryBehaviorEnum)

    template <typename T>
    T get(const char *key, const T &defaultValue) const {
        return value(QLatin1String(key), QVariant::fromValue(defaultValue)).template value<T>();
    }

    template <typename T>
    T get(const ApplicationSetting<T> &setting) const {
        return get(setting.key(), setting.getDefault());
    }

    template <typename T>
    void set(const ApplicationSetting<T> &setting, const T &value) {
        setValue(QLatin1String(setting.key()), QVariant::fromValue(value));
    }

    DEFINE_SETTING(ShowMenuBar, showMenuBar, bool)
    DEFINE_SETTING(ShowToolBar, showToolBar, bool)
    DEFINE_SETTING(ShowTabBar, showTabBar, bool)
    DEFINE_SETTING(ShowStatusBar, showStatusBar, bool)
    DEFINE_SETTING(CenterSearchDialog, centerSearchDialog, bool)

    DEFINE_SETTING(TabsClosable, tabsClosable, bool)
    DEFINE_SETTING(ExitOnLastTabClosed, exitOnLastTabClosed, bool)

    DEFINE_SETTING(CombineSearchResults, combineSearchResults, bool)

    DEFINE_SETTING(RestorePreviousSession, restorePreviousSession, bool)
    DEFINE_SETTING(RestoreUnsavedFiles, restoreUnsavedFiles, bool)
    DEFINE_SETTING(RestoreTempFiles, restoreTempFiles, bool)

    DEFINE_SETTING(DefaultDirectoryBehavior, defaultDirectoryBehavior, DefaultDirectoryBehaviorEnum)
    DEFINE_SETTING(DefaultDirectory, defaultDirectory, QString)

    DEFINE_SETTING(Translation, translation, QString)

    DEFINE_SETTING(ShowWhitespace, showWhitespace, bool);
    DEFINE_SETTING(ShowEndOfLine, showEndOfLine, bool);
    DEFINE_SETTING(ShowWrapSymbol, showWrapSymbol, bool)
    DEFINE_SETTING(ShowIndentGuide, showIndentGuide, bool)
    DEFINE_SETTING(WordWrap, wordWrap, bool);
    DEFINE_SETTING(FontName, fontName, QString);
    DEFINE_SETTING(FontSize, fontSize, int);
    DEFINE_SETTING(AdditionalWordChars, additionalWordChars, QString);
    DEFINE_SETTING(DefaultEOLMode, defaultEOLMode, QString)
    DEFINE_SETTING(DefaultLanguage, defaultLanguage, QString)
    DEFINE_SETTING(URLHighlighting, urlHighlighting, bool)
    DEFINE_SETTING(UrlThreshold, urlThreshold, int)
    DEFINE_SETTING(ShowLineNumbers, showLineNumbers, bool)
    DEFINE_SETTING(ShowChangeHistory, showChangeHistory, bool)
    DEFINE_SETTING(AutoCompletion, autoCompletion, bool)
    DEFINE_SETTING(AutoCloseBrackets, autoCloseBrackets, bool)
    DEFINE_SETTING(AutoCloseQuotes, autoCloseQuotes, bool)
    DEFINE_SETTING(ColorPreviewCallTip, colorPreviewCallTip, bool)
    DEFINE_SETTING(SmartAutoIndent, smartAutoIndent, bool)
    DEFINE_SETTING(PreserveFileTime, preserveFileTime, bool)
    DEFINE_SETTING(StrictOfflineMode, strictOfflineMode, bool)
    DEFINE_SETTING(ExtraLineAscent, extraLineAscent, int)
    DEFINE_SETTING(ExtraLineDescent, extraLineDescent, int)
    DEFINE_SETTING(FuzzySearchEnabled, fuzzySearchEnabled, bool)
    DEFINE_SETTING(AutoDetectEncoding, autoDetectEncoding, bool)
    DEFINE_SETTING(ConfirmSaveAll, confirmSaveAll, bool)
    DEFINE_SETTING(McpServerEnabled, mcpServerEnabled, bool)
    DEFINE_SETTING(McpServerPort, mcpServerPort, int)
    DEFINE_SETTING(SpellCheckEnabled, spellCheckEnabled, bool)
};
