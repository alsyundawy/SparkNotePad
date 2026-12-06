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

#include "ZoomEventWatcher.h"

#include <QEvent>
#include <QWheelEvent>
#include <QApplication>

namespace {
bool isWheelEventHorizontal(QWheelEvent const *event) {
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    return event->angleDelta().y() == 0;
#else
    return event->orientation() == Qt::Horizontal;
#endif
}

int wheelEventYDelta(QWheelEvent const *event) {
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    return event->angleDelta().y();
#else
    return event->delta();
#endif
}
}  // namespace

ZoomEventWatcher::ZoomEventWatcher(QObject *parent) : QObject{parent} {}

bool ZoomEventWatcher::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::Wheel) {
        const QWheelEvent *const wheelEvent = static_cast<QWheelEvent *>(event);

        if (!isWheelEventHorizontal(wheelEvent)) {
            if (QApplication::keyboardModifiers() & Qt::ControlModifier) {
                if (wheelEventYDelta(wheelEvent) > 0) {
                    emit zoomIn();
                } else {
                    emit zoomOut();
                }
                return true;
            }
        }
    }

    return QObject::eventFilter(obj, event);
}