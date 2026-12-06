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

#include "DebugLogDock.h"
#include "ui_DebugLogDock.h"
#include "DebugManager.h"

#include <QScrollBar>

namespace {
QPlainTextEdit *output = nullptr;

void debugLogDockMessageHandler(const QString &msg) {
    if (output != nullptr) {
        output->appendPlainText(msg);
    }
}
}  // namespace

DebugLogDock::DebugLogDock(QWidget *parent) : QDockWidget(parent), ui(new Ui::DebugLogDock) {
    ui->setupUi(this);

    output = ui->txtDebugOutput;
    DebugManager::addMessageHandler(debugLogDockMessageHandler);

    connect(this, &QDockWidget::visibilityChanged, this, [=, this](bool visible) {
        if (visible) {
            ui->txtDebugOutput->horizontalScrollBar()->setValue(0);
        }
    });
}

DebugLogDock::~DebugLogDock() {
    // Messages can still be logged after this dock is destroyed (e.g. during shutdown)
    DebugManager::removeMessageHandler(debugLogDockMessageHandler);
    output = nullptr;

    delete ui;
}
