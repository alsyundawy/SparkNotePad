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

#include "RecentFilesListMenuBuilder.h"
#include "features/ToolbarIconManager.h"

#include <QAction>
#include <QMenu>
#include <QDir>

RecentFilesListMenuBuilder::RecentFilesListMenuBuilder(RecentFilesListManager *manager)
    : QObject(manager), manager(manager) {}

void RecentFilesListMenuBuilder::populateMenu(QMenu *menu) const {
    if (!menu) {
        return;
    }

    int i = 0;
    QIcon fileIcon = ToolbarIconManager::instance()->getActionIcon(QStringLiteral("actionOpen"));
    if (fileIcon.isNull()) {
        fileIcon = QIcon(QStringLiteral(":/icons/openFile.svg"));
    }

    QList<QAction *> recentFileListActions;
    for (const QString &file : manager->fileList()) {
        ++i;
        auto *action =
            new QAction(QString("%1%2: %3").arg(i < 10 ? "&" : "").arg(i).arg(QDir::toNativeSeparators(file)), menu);
        action->setIcon(fileIcon);
        action->setIconVisibleInMenu(true);

        action->setData(file);
        connect(action, &QAction::triggered, this, &RecentFilesListMenuBuilder::recentFileActionTriggered);

        recentFileListActions.append(action);
    }

    menu->addActions(recentFileListActions);
    ToolbarIconManager::instance()->applyToMenu(menu);
}

void RecentFilesListMenuBuilder::recentFileActionTriggered() {
    qInfo(Q_FUNC_INFO);

    const QAction *action = qobject_cast<const QAction *>(sender());
    emit fileOpenRequest(action->data().toString());
}
