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

#include <QFile>
#include <QFileDialog>
#include <QFontDatabase>
#include <QInputDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMenu>
#include <QMessageBox>

#include "LanguageInspectorDock.h"
#include "ui_LanguageInspectorDock.h"

#include "MainWindow.h"
#include "LanguageStylesModel.h"
#include "features/LexerStyleHelper.h"

#include "SpinBoxDelegate.h"
#include "ColorPickerDelegate.h"
#include "ComboBoxDelegate.h"

#include "ScintillaNext.h"

namespace {
QSpinBox *FontSizeSpinBoxFactory() {
    QSpinBox *editor = new QSpinBox();
    editor->setFrame(false);
    editor->setRange(2, 24);
    editor->setAlignment(Qt::AlignHCenter);
    return editor;
}

QSpinBox *FontWeightSpinBoxFactory() {
    QSpinBox *editor = new QSpinBox();
    editor->setFrame(false);
    editor->setRange(100, 2400);
    editor->setSingleStep(10);
    editor->setAlignment(Qt::AlignHCenter);
    return editor;
}

QString property_type_to_string(int type) {
    switch (type) {
        case SC_TYPE_BOOLEAN:
            return "Bool";
        case SC_TYPE_INTEGER:
            return "Int";
        case SC_TYPE_STRING:
            return "String";
        default:
            return "unknown";
    }
}
}  // namespace

LanguageInspectorDock::LanguageInspectorDock(MainWindow *parent)
    : QDockWidget(parent), ui(new Ui::LanguageInspectorDock) {
    ui->setupUi(this);

    SpinBoxDelegate *fontSizeDelegate = new SpinBoxDelegate(FontSizeSpinBoxFactory, this);
    ui->tblStyles->setItemDelegateForColumn(5, fontSizeDelegate);

    SpinBoxDelegate *fontWeightDelegate = new SpinBoxDelegate(FontWeightSpinBoxFactory, this);
    ui->tblStyles->setItemDelegateForColumn(6, fontWeightDelegate);

    ColorPickerDelegate *foreColorDelegate = new ColorPickerDelegate(this);
    ui->tblStyles->setItemDelegateForColumn(11, foreColorDelegate);

    ColorPickerDelegate *backColorDelegate = new ColorPickerDelegate(this);
    ui->tblStyles->setItemDelegateForColumn(12, backColorDelegate);

    QList<ComboBoxItem> const caseItems{{"SC_CASE_MIXED", SC_CASE_MIXED},
                                        {"SC_CASE_UPPER", SC_CASE_UPPER},
                                        {"SC_CASE_LOWER", SC_CASE_LOWER},
                                        {"SC_CASE_CAMEL", SC_CASE_CAMEL}};
    ComboBoxDelegate *caseComoboDelegate = new ComboBoxDelegate(caseItems, this);
    ui->tblStyles->setItemDelegateForColumn(15, caseComoboDelegate);

    const QStringList families =
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        QFontDatabase::families();
#else
        QFontDatabase().families();
#endif
    QList<ComboBoxItem> fontNames;
    fontNames.reserve(families.size());
    std::transform(families.cbegin(), families.cend(), std::back_inserter(fontNames),
                   [](const QString &font) { return QPair<QString, QString>(font, font); });
    ComboBoxDelegate *fontComboDelegate = new ComboBoxDelegate(fontNames, this);
    ui->tblStyles->setItemDelegateForColumn(4, fontComboDelegate);

    ui->tblKeywords->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->tblKeywords, &QTableWidget::cellDoubleClicked, this,
            [this](int row, int /*column*/) { editKeywordSetRow(row); });
    connect(ui->tblKeywords, &QTableWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        QMenu menu(this);
        const int row = ui->tblKeywords->rowAt(pos.y());
        if (row >= 0) {
            menu.addAction(tr("Edit Keyword Set..."), this, [this, row] { editKeywordSetRow(row); });
        }
        menu.addAction(tr("Import Keyword Sets (JSON)..."), this, &LanguageInspectorDock::importKeywordSetsFromJson);
        menu.addAction(tr("Export Keyword Sets (JSON)..."), this, &LanguageInspectorDock::exportKeywordSetsToJson);
        menu.exec(ui->tblKeywords->viewport()->mapToGlobal(pos));
    });

    connect(this, &QDockWidget::visibilityChanged, this, [=, this](bool visible) {
        if (visible) {
            connectToEditor(parent->currentEditor());
            connect(parent, &MainWindow::editorActivated, this, &LanguageInspectorDock::connectToEditor);
        } else {
            disconnectFromEditor();
            disconnect(parent, &MainWindow::editorActivated, this, &LanguageInspectorDock::connectToEditor);
        }
    });
}

LanguageInspectorDock::~LanguageInspectorDock() {
    delete ui;
}

void LanguageInspectorDock::connectToEditor(ScintillaNext *editor) {
    disconnectFromEditor();
    activeEditor = editor;
    if (!editor) {
        return;
    }

    editorConnection = connect(editor, &ScintillaNext::updateUi, this, &LanguageInspectorDock::updatePositionInfo);
    documentConnection = connect(editor, &ScintillaNext::lexerChanged, this, [=, this] { updateLexerInfo(editor); });

    updateLexerInfo(editor);
}

void LanguageInspectorDock::disconnectFromEditor() {
    if (editorConnection) {
        disconnect(editorConnection);
    }

    if (documentConnection) {
        disconnect(documentConnection);
    }
}

void LanguageInspectorDock::updatePositionInfo(Scintilla::Update updated) {
    if (FlagSet(updated, Scintilla::Update::Text) || FlagSet(updated, Scintilla::Update::Selection)) {
        ScintillaNext const *editor = qobject_cast<ScintillaNext *>(sender());
        ui->lblInfo->setText(
            tr("Position %1 Style %2").arg(editor->currentPos()).arg(editor->styleAt(editor->currentPos())));
    }
}

void LanguageInspectorDock::updateLexerInfo(ScintillaNext *editor) {
    updateLanguageName(editor);
    updatePropertyInfo(editor);
    updateKeywordInfo(editor);
    updateStyleInfo(editor);
}

void LanguageInspectorDock::updateLanguageName(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    ui->editLanguage->setText(editor->languageName);
    ui->editLexer->setText(editor->lexerLanguage());
}

void LanguageInspectorDock::updatePropertyInfo(ScintillaNext *editor) {
    const QSignalBlocker blocker(ui->tblProperties);

    ui->tblProperties->clearContents();

    const QString propertyNames = editor->propertyNames();

    if (propertyNames.isEmpty()) {
        ui->tblProperties->setRowCount(0);
    } else {
        QStringList propertyNamesList = propertyNames.split('\n');

        ui->tblProperties->setRowCount(static_cast<int>(propertyNamesList.count()));

        for (int i = 0; i < propertyNamesList.count(); ++i) {
            const auto &property = propertyNamesList[i];

            QTableWidgetItem *prop = new QTableWidgetItem(property);
            QTableWidgetItem *type = new QTableWidgetItem(
                property_type_to_string(static_cast<int>(editor->propertyType(property.toLatin1().constData()))));
            QTableWidgetItem *desc =
                new QTableWidgetItem(QString(editor->describeProperty(property.toLatin1().constData())));
            QTableWidgetItem *val = new QTableWidgetItem(QString(editor->property(property.toLatin1().constData())));

            desc->setToolTip(desc->text());

            prop->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            type->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            desc->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            val->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled | Qt::ItemIsEditable);

            val->setTextAlignment(Qt::AlignCenter);

            ui->tblProperties->setItem(i, 0, prop);
            ui->tblProperties->setItem(i, 1, type);
            ui->tblProperties->setItem(i, 2, desc);
            ui->tblProperties->setItem(i, 3, val);
        }
    }

    ui->tblProperties->resizeColumnToContents(0);
    ui->tblProperties->resizeColumnToContents(1);
    ui->tblProperties->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->tblProperties->resizeColumnToContents(3);

    ui->tblProperties->disconnect();
    connect(ui->tblProperties, &QTableWidget::itemChanged, this, [=, this](QTableWidgetItem *item) {
        const QString property = ui->tblProperties->item(item->row(), 0)->text();

        editor->setProperty(property.toLatin1().constData(), item->text().toLatin1().constData());

        editor->colourise(0, -1);
    });
}

void LanguageInspectorDock::updateKeywordInfo(ScintillaNext *editor) {
    ui->tblKeywords->clearContents();
    keywordSetsCache.clear();

    const QString keyWordSetsDescription = QString(editor->describeKeyWordSets());

    if (keyWordSetsDescription.isEmpty()) {
        ui->tblKeywords->setRowCount(0);
    } else {
        const QStringList keyWordsSets = keyWordSetsDescription.split('\n');

        ui->tblKeywords->setRowCount(static_cast<int>(keyWordsSets.count()));

        for (int i = 0; i < keyWordsSets.count(); ++i) {
            auto *id = new QTableWidgetItem(QString::number(i));
            id->setTextAlignment(Qt::AlignCenter);
            QString descText = keyWordsSets[i];
            if (!sparknotepad::lexer::isValidKeywordSetIndex(i)) {
                descText.append(tr(" (exceeds KEYWORDSET_MAX=%1)").arg(sparknotepad::lexer::kMaxKeywordSetIndex));
            }
            auto *descItem = new QTableWidgetItem(descText);
            descItem->setToolTip(tr("Double-click or right-click to edit, sort, import, or export keywords."));

            ui->tblKeywords->setItem(i, 0, id);
            ui->tblKeywords->setItem(i, 1, descItem);
        }
    }

    ui->tblKeywords->resizeColumnToContents(0);
}

void LanguageInspectorDock::editKeywordSetRow(int row) {
    if (!activeEditor || row < 0 || row >= ui->tblKeywords->rowCount()) {
        return;
    }
    bool okId = false;
    const int setIndex = ui->tblKeywords->item(row, 0)->text().toInt(&okId);
    if (!okId) {
        return;
    }
    if (!sparknotepad::lexer::isValidKeywordSetIndex(setIndex)) {
        QMessageBox::warning(this, tr("Invalid Keyword Set"),
                             tr("Keyword set index %1 exceeds supported KEYWORDSET_MAX (%2).")
                                 .arg(setIndex)
                                 .arg(sparknotepad::lexer::kMaxKeywordSetIndex));
        return;
    }

    bool okText = false;
    const QString initial = keywordSetsCache.value(setIndex);
    const QString raw = QInputDialog::getMultiLineText(
        this, tr("Edit Keyword Set %1").arg(setIndex),
        tr("Space-separated keywords (duplicates are flagged and sorted locale-aware):"), initial, &okText);
    if (!okText) {
        return;
    }

    bool hadDuplicates = false;
    const QStringList normalized = sparknotepad::lexer::normalizeAndSortKeywords(raw, &hadDuplicates);
    const QString finalKeywords = normalized.join(QLatin1Char(' '));
    QString diag;
    if (!activeEditor->setKeywordSetChecked(setIndex, finalKeywords, &diag)) {
        QMessageBox::warning(this, tr("Keyword Set Rejected"), diag);
        return;
    }

    keywordSetsCache.insert(setIndex, finalKeywords);
    activeEditor->colourise(0, -1);
    if (hadDuplicates) {
        QMessageBox::information(this, tr("Duplicates Removed"),
                                 tr("Duplicate keywords were removed and the set was sorted."));
    }
}

void LanguageInspectorDock::importKeywordSetsFromJson() {
    if (!activeEditor) {
        return;
    }
    const QString path =
        QFileDialog::getOpenFileName(this, tr("Import Keyword Sets"), QString(), tr("JSON Files (*.json)"));
    if (path.isEmpty()) {
        return;
    }
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Import Failed"), file.errorString());
        return;
    }
    QJsonParseError parseErr{};
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        QMessageBox::warning(this, tr("Invalid JSON"), parseErr.errorString());
        return;
    }
    const QJsonObject obj = doc.object();
    for (auto it = obj.constBegin(); it != obj.constEnd(); ++it) {
        bool okIdx = false;
        const int idx = it.key().toInt(&okIdx);
        QString diag;
        const QString sorted =
            sparknotepad::lexer::normalizeAndSortKeywords(it.value().toString()).join(QLatin1Char(' '));
        if (!okIdx || !activeEditor->setKeywordSetChecked(idx, sorted, &diag)) {
            QMessageBox::warning(this, tr("Keyword Set Rejected"),
                                 diag.isEmpty() ? tr("Invalid keyword set key '%1'.").arg(it.key()) : diag);
            continue;
        }
        keywordSetsCache.insert(idx, sorted);
    }
    activeEditor->colourise(0, -1);
}

void LanguageInspectorDock::exportKeywordSetsToJson() const {
    const QString path = QFileDialog::getSaveFileName(nullptr, tr("Export Keyword Sets"),
                                                      QStringLiteral("keywords.json"), tr("JSON Files (*.json)"));
    if (path.isEmpty()) {
        return;
    }
    QJsonObject obj;
    for (auto it = keywordSetsCache.constBegin(); it != keywordSetsCache.constEnd(); ++it) {
        obj.insert(QString::number(it.key()), it.value());
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        QMessageBox::warning(nullptr, tr("Export Failed"), file.errorString());
        return;
    }
    file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
}

void LanguageInspectorDock::updateStyleInfo(ScintillaNext *editor) {
    if (auto *model = ui->tblStyles->model()) {
        model->deleteLater();
    }
    ui->tblStyles->setModel(new LanguageStylesModel(editor));

    ui->tblStyles->resizeColumnToContents(0);
    ui->tblStyles->resizeColumnToContents(1);
    ui->tblStyles->resizeColumnToContents(5);
    ui->tblStyles->resizeColumnToContents(6);
    ui->tblStyles->resizeColumnToContents(7);
    ui->tblStyles->resizeColumnToContents(8);
    ui->tblStyles->resizeColumnToContents(9);
    ui->tblStyles->resizeColumnToContents(10);
    ui->tblStyles->resizeColumnToContents(11);
    ui->tblStyles->resizeColumnToContents(12);
    ui->tblStyles->resizeColumnToContents(13);
    ui->tblStyles->resizeColumnToContents(14);
    ui->tblStyles->resizeColumnToContents(15);
    ui->tblStyles->resizeColumnToContents(16);
    ui->tblStyles->resizeColumnToContents(17);
    ui->tblStyles->resizeColumnToContents(18);
}
