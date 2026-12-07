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
#include "SearchResultHighlighterDelegate.h"
#include "SearchResultData.h"
#include "SearchResultsDock.h"
#include "ScintillaNext.h"
#include "ui_SearchResultsDock.h"

#include <QApplication>
#include <QClipboard>
#include <QKeyEvent>
#include <QMenu>
#include <QPalette>
#include <QPointer>
#include <QShortcut>

namespace {
enum class SearchRowRole { SearchHeader, FileHeader, LineBadge };

void applyThemeRowColors(QTreeWidgetItem *item, int column, SearchRowRole role, const QPalette &palette) {
    if (!item) {
        return;
    }
    const bool isDark = palette.color(QPalette::Base).lightness() < 128;
    QColor bg;
    QColor fg;

    switch (role) {
        case SearchRowRole::SearchHeader:
            bg = isDark ? QColor(QStringLiteral("#263042")) : QColor(232, 232, 255);
            fg = isDark ? QColor(QStringLiteral("#93c5fd")) : QColor(0, 0, 170);
            break;
        case SearchRowRole::FileHeader:
            bg = isDark ? QColor(QStringLiteral("#1f3328")) : QColor(213, 255, 213);
            fg = isDark ? QColor(QStringLiteral("#6ee7b7")) : QColor(0, 128, 0);
            break;
        case SearchRowRole::LineBadge:
            bg = isDark ? QColor(QStringLiteral("#2c313a")) : QColor(220, 220, 220);
            fg = isDark ? QColor(QStringLiteral("#abb2bf")) : QColor(QStringLiteral("#1f2328"));
            break;
    }

    item->setBackground(column, QBrush(bg));
    item->setForeground(column, QBrush(fg));
}
}  // namespace

SearchResultsDock::SearchResultsDock(QWidget *parent) : QDockWidget(parent), ui(new Ui::SearchResultsDock) {
    ui->setupUi(this);

    // Close the results when escape is pressed
    new QShortcut(QKeySequence::Cancel, this, this, &SearchResultsDock::close, Qt::WidgetWithChildrenShortcut);

    connect(ui->treeWidget, &QTreeWidget::itemActivated, this, &SearchResultsDock::itemActivated);
    connect(ui->treeWidget, &QTreeWidget::itemExpanded, this, &SearchResultsDock::itemExpanded);
    connect(ui->btnCopyResults, &QToolButton::released, this, &SearchResultsDock::copyAllSearchResultsToClipboard);

    connect(ui->treeWidget, &QTreeWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QTreeWidgetItem *item = ui->treeWidget->itemAt(pos);

        if (item == Q_NULLPTR) {
            return;
        }

        // Create the menu and show it
        QMenu menu(this);
        menu.addAction(tr("Copy"), this, &SearchResultsDock::copySelectedSearchResultsToClipboard);
        menu.addSeparator();
        menu.addAction(tr("Collapse All"), this, &SearchResultsDock::collapseAll);
        menu.addAction(tr("Expand All"), this, &SearchResultsDock::expandAll);
        menu.addSeparator();
        menu.addAction(tr("Delete Entry"), this, [=, this] { deleteEntry(item); });
        menu.addSeparator();
        menu.addAction(tr("Delete All"), this, &SearchResultsDock::deleteAll);

        menu.exec(QCursor::pos());
    });

    ui->treeWidget->setItemDelegate(new SearchResultHighlighterDelegate(ui->treeWidget));

    ApplicationSettings const *settings = qApp ? qApp->findChild<ApplicationSettings *>() : nullptr;
    if (settings) {
        auto const updateTreeWidgetFont = [this, settings] {
            QFont const f(settings->fontName(), settings->fontSize());
            ui->treeWidget->setFont(f);
            ui->treeWidget->resizeColumnToContents(0);
        };
        connect(settings, &ApplicationSettings::fontNameChanged, this, updateTreeWidgetFont);
        connect(settings, &ApplicationSettings::fontSizeChanged, this, updateTreeWidgetFont);
        updateTreeWidgetFont();
    }
}

SearchResultsDock::~SearchResultsDock() {
    delete ui;
}

void SearchResultsDock::newSearch(const QString &term) {
    show();

    this->searchTerm = term;

    for (int i = 0; i < ui->treeWidget->topLevelItemCount(); ++i) {
        const QTreeWidgetItem *topLevelItem = ui->treeWidget->topLevelItem(i);
        ui->treeWidget->collapseItem(topLevelItem);
    }

    currentSearch = new QTreeWidgetItem();
    ui->treeWidget->insertTopLevelItem(0, currentSearch);

    applyThemeRowColors(currentSearch, 0, SearchRowRole::SearchHeader, ui->treeWidget->palette());
    currentSearch->setExpanded(true);
    currentSearch->setFirstColumnSpanned(true);

    updateSearchStatus();
}

void SearchResultsDock::newFileEntry(ScintillaNext *editor) {
    if (!currentSearch || !editor) {
        return;
    }

    // Store a QPointer since there is no guarantee this editor will be around later
    QPointer<ScintillaNext> const editor_pointer = editor;

    totalFileHitCount = 0;
    currentFilePath = editor->isFile() ? editor->getFilePath() : editor->getName();

    currentFile = new QTreeWidgetItem(currentSearch);
    currentFile->setData(0, Qt::UserRole, QVariant::fromValue(editor_pointer));

    applyThemeRowColors(currentFile, 0, SearchRowRole::FileHeader, ui->treeWidget->palette());
    currentFile->setExpanded(true);
    currentFile->setFirstColumnSpanned(true);

    currentFileCount++;
    updateSearchStatus();
}

void SearchResultsDock::newDiskFileEntry(const QString &filePath) {
    if (!currentSearch) {
        return;
    }

    totalFileHitCount = 0;
    currentFilePath = filePath;

    currentFile = new QTreeWidgetItem(currentSearch);
    currentFile->setData(0, Qt::UserRole, QVariant::fromValue(QPointer<ScintillaNext>(nullptr)));
    currentFile->setData(0, Qt::UserRole + 1, filePath);

    applyThemeRowColors(currentFile, 0, SearchRowRole::FileHeader, ui->treeWidget->palette());
    currentFile->setExpanded(true);
    currentFile->setFirstColumnSpanned(true);

    currentFileCount++;
    updateSearchStatus();
}

void SearchResultsDock::newResultsEntry(const QString &line, int lineNumber, int startPositionFromBeginning,
                                        int endPositionFromBeginning, int hitCount) {
    if (!currentFile) {
        return;
    }

    QTreeWidgetItem *item = new QTreeWidgetItem(currentFile);

    // Scintilla internally references line numbers starting at 0, however it needs displayed starting at 1
    item->setText(0, QString::number(lineNumber + 1));
    applyThemeRowColors(item, 0, SearchRowRole::LineBadge, ui->treeWidget->palette());
    item->setTextAlignment(0, Qt::AlignRight);

    item->setData(1, SearchResultData::LineNumber, lineNumber);
    item->setData(1, SearchResultData::LinePosStart, startPositionFromBeginning);
    item->setData(1, SearchResultData::LinePosEnd, endPositionFromBeginning);
    item->setData(1, Qt::UserRole + 3, true);  // <- Flag to enable highlight
    item->setText(1, line);

    totalFileHitCount += hitCount;
    totalHitCount += hitCount;

    updateSearchStatus();
}

void SearchResultsDock::completeSearch() {
    currentSearch = Q_NULLPTR;
    currentFile = Q_NULLPTR;
    currentFileCount = 0;
    totalFileHitCount = 0;
    totalHitCount = 0;

    ui->treeWidget->resizeColumnToContents(0);
    ui->treeWidget->resizeColumnToContents(1);
}

void SearchResultsDock::collapseAll() const {
    ui->treeWidget->collapseAll();
}

void SearchResultsDock::expandAll() const {
    ui->treeWidget->expandAll();
}

void SearchResultsDock::deleteEntry(QTreeWidgetItem *item) {
    if (item == Q_NULLPTR) {
        return;
    }

    if (item == currentSearch) {
        currentSearch = Q_NULLPTR;
        currentFile = Q_NULLPTR;
    } else if (item == currentFile) {
        currentFile = Q_NULLPTR;
    }

    QTreeWidgetItem *parent = item->parent();

    if (parent != Q_NULLPTR) {
        parent->removeChild(item);
        delete item;
    } else {
        const int index = ui->treeWidget->indexOfTopLevelItem(item);
        delete ui->treeWidget->takeTopLevelItem(index);
    }
}

void SearchResultsDock::deleteAll() {
    currentSearch = Q_NULLPTR;
    currentFile = Q_NULLPTR;
    currentFileCount = 0;
    totalFileHitCount = 0;
    totalHitCount = 0;
    ui->treeWidget->clear();
}

void SearchResultsDock::itemActivated(QTreeWidgetItem *item, int column) {
    Q_UNUSED(column);

    // Result entries have no children
    // Make sure the entry has a parent since search entries can have no children
    if (item->childCount() == 0 && item->parent() != Q_NULLPTR) {
        QPointer<ScintillaNext> const editor = item->parent()->data(0, Qt::UserRole).value<QPointer<ScintillaNext>>();

        // The editor may no longer exist
        if (editor) {
            int const lineNumber = item->data(1, SearchResultData::LineNumber).toInt();
            int const startPositionFromBeginning = item->data(1, SearchResultData::LinePosStart).toInt();
            int const endPositionFromBeginning = item->data(1, SearchResultData::LinePosEnd).toInt();

            emit searchResultActivated(editor, lineNumber, startPositionFromBeginning, endPositionFromBeginning);
        } else if (const QString diskPath = item->parent()->data(0, Qt::UserRole + 1).toString(); !diskPath.isEmpty()) {
            int const lineNumber = item->data(1, SearchResultData::LineNumber).toInt();
            int const startPositionFromBeginning = item->data(1, SearchResultData::LinePosStart).toInt();
            int const endPositionFromBeginning = item->data(1, SearchResultData::LinePosEnd).toInt();

            emit diskSearchResultActivated(diskPath, lineNumber, startPositionFromBeginning, endPositionFromBeginning);
        }
    }
}

void SearchResultsDock::itemExpanded(QTreeWidgetItem *) {
    ui->treeWidget->resizeColumnToContents(1);
}

void SearchResultsDock::updateSearchStatus() {
    if (currentSearch) {
        currentSearch->setText(0, QStringLiteral("Search \"%1\" (%L2 hits in %L3 files)")
                                      .arg(searchTerm)
                                      .arg(totalHitCount)
                                      .arg(currentFileCount));
    }

    if (currentFile) {
        currentFile->setText(0, QStringLiteral("%1 (%L2 hits)").arg(currentFilePath).arg(totalFileHitCount));
    }
}

void SearchResultsDock::copyAllSearchResultsToClipboard() {
    QStringList results;
    QTreeWidgetItemIterator it(ui->treeWidget);

    while (*it) {
        const QTreeWidgetItem *item = *it;
        results.append(QStringLiteral("%1 %2").arg(item->text(0), item->text(1)));
        ++it;
    }

    QGuiApplication::clipboard()->setText(results.join('\n'));
}

void SearchResultsDock::copySelectedSearchResultsToClipboard() {
    QStringList results;
    QTreeWidgetItemIterator it(ui->treeWidget);

    while (*it) {
        const QTreeWidgetItem *item = *it;

        if (item->isSelected()) {
            results.append(QStringLiteral("%1 %2").arg(item->text(0), item->text(1)));
        }

        ++it;
    }

    QGuiApplication::clipboard()->setText(results.join('\n'));
}
