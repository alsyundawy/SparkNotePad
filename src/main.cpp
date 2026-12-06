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

#include <QtGlobal>
#include <QDebug>
#include <QSettings>
#include <QSysInfo>
#include <QApplication>
#include <QFont>
#include <QDataStream>
#include <QDateTime>
#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <algorithm>

#include "ILexer.h"  // IWYU pragma: keep
#include "Lexilla.h"
#include "SparkNotePadApplication.h"
#include "sparknotepad/version.h"

int main(int argc, char *argv[]) {
    try {
        qSetMessagePattern(
            "[%{time process}] "
            "%{if-debug}D%{endif}%{if-info}I%{endif}%{if-warning}W%{endif}%{if-critical}C%{endif}%{if-fatal}F%{endif}: "
            "%{message}");

        const std::vector<std::string_view> argList(argv + 1, argv + argc);
        const bool isVersionCheck =
            std::ranges::any_of(argList, [](std::string_view arg) { return arg == "--version" || arg == "-v"; });
        if (isVersionCheck) {
            std::cout << "SparkNotePad " << APP_VERSION << '\n';
            return 0;
        }

        const bool isDumpLexers =
            std::ranges::any_of(argList, [](std::string_view arg) { return arg == "--dump-lexers"; });
        if (isDumpLexers) {
            const int count = GetLexerCount();
            std::vector<std::string> names;
            names.reserve(count > 0 ? static_cast<std::size_t>(count) : 0U);
            for (int i = 0; i < count; ++i) {
                char buf[256] = {};
                GetLexerName(static_cast<unsigned int>(i), buf, static_cast<int>(sizeof(buf)));
                if (buf[0] == '\0') {
                    return 1;
                }
                Scintilla::ILexer5 *lx = CreateLexer(buf);
                if (lx == nullptr) {
                    std::cerr << "CreateLexer failed for: " << buf << '\n';
                    return 1;
                }
                lx->Release();
                names.emplace_back(buf);
            }
            std::ranges::sort(names);
            for (const std::string &name : names) {
                std::cout << name << '\n';
            }
            return 0;
        }

        const bool isMultiInstance = std::ranges::any_of(argList, [](std::string_view arg) {
            return arg == "--multi-instance" || arg == "--new-window" || arg == "-m";
        });

        // Set these since other parts of the app references these
        QApplication::setOrganizationName("SparkNotePad");
        if (isMultiInstance) {
            QApplication::setApplicationName(
                QStringLiteral("SparkNotePad_%1").arg(QDateTime::currentMSecsSinceEpoch()));
        } else {
            QApplication::setApplicationName("SparkNotePad");
        }
        QGuiApplication::setApplicationDisplayName("SparkNotePad");
        QGuiApplication::setApplicationVersion(APP_VERSION);

        // Ensure action icons are natively shown in all menus across macOS, Linux, and Windows
        QCoreApplication::setAttribute(Qt::AA_DontShowIconsInMenus, false);
        QApplication::setAttribute(Qt::AA_DontShowIconsInMenus, false);

#ifndef QT_VERSION_CHECK
#define QT_VERSION_CHECK(major, minor, patch) ((major << 16) | (minor << 8) | (patch))
#endif

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
        QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
        QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif

        // Default settings format
        QSettings::setDefaultFormat(QSettings::IniFormat);

        SparkNotePadApplication app(argc, argv);
        SparkNotePadApplication::setAttribute(Qt::AA_DontShowIconsInMenus, false);

        // Log some debug info
        qInfo("=============================");
        for (const auto &d : app.debugInfo()) {
            qInfo("%s", qUtf8Printable(d));
        }
        qInfo("=============================");

        // Establish universal modern GUI font fallback for cross-platform visual consistency
        QFont defaultGuiFont;
#ifdef Q_OS_MACOS
        defaultGuiFont.setFamilies({"SF Pro Text", ".AppleSystemUIFont", "Helvetica Neue", "Arial", "sans-serif"});
        defaultGuiFont.setPointSize(12);
#elif defined(Q_OS_LINUX) || defined(Q_OS_FREEBSD)
        defaultGuiFont.setFamilies(
            {"Inter", "Ubuntu", "Roboto", "Liberation Sans", "DejaVu Sans", "Noto Sans", "Segoe UI", "sans-serif"});
        defaultGuiFont.setPointSize(10);
#else
        defaultGuiFont.setFamilies({"Segoe UI", "Arial", "sans-serif"});
        defaultGuiFont.setPointSize(10);
#endif
        QApplication::setFont(defaultGuiFont);

        if (app.isPrimary()) {
            app.init();

            return SparkNotePadApplication::exec();
        }

        qInfo() << "Primary instance already running. PID:" << app.primaryPid();

        app.sendInfoToPrimaryInstance();

        qInfo() << "Secondary instance closing...";

        SparkNotePadApplication::exit(0);

        return 0;
    } catch (const std::exception &e) {
        qCritical("Unhandled exception in main: %s", e.what());
        return 1;
    } catch (...) {
        qCritical("Unknown fatal exception in main");
        return 1;
    }
}
