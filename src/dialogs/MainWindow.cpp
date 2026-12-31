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
#include "MainWindow.h"
#include "sparknotepad/version.h"
#include "CommandPaletteDialog.h"
#include "GotoDialog.h"
#include "TransferBundleDialog.h"
#include "PosixFileInspector.h"
#include "DocumentStatisticsDialog.h"
#include "FileDiffDialog.h"
#include "TokenForensicUtils.h"
#include "SparkNotePadApplication.h"
#include "ThemeSwitcherDialog.h"
#include "features/ThemePaletteData.h"
#include "AboutDialog.h"
#include "features/ReleaseManager.h"
#include "features/DocumentationManager.h"
#include "features/ScreenDisplayManager.h"
#include "ThemeManager.h"
#include "AccessibilityManager.h"
#include "MacServicesHandler.h"
#include "MarkOccurrences.h"
#include "BookMarkDecorator.h"
#include "DefaultDirectoryManager.h"
#include "MarkerAppDecorator.h"
#include "ScintillaSorter.h"
#include "URLFinder.h"
#include "UrlUtils.h"
#include "MimeTools.h"
#include "EncodingSelectionDialog.h"
#include "CharacterInfo.h"
#include "CharacterInfoDialog.h"
#include "FileTimeUtils.h"
#include "CaseConverter.h"
#include "SessionManager.h"
#include "UndoAction.h"
#include "ModernMessageBox.h"
#include "docks/MarkdownSafePreviewDock.h"
#include "utils/MarkdownPreviewEnhancer.h"
#include "docks/ClipboardHistoryDock.h"
#include "docks/CharacterInfoDock.h"
#include "docks/DocumentMinimapDock.h"
#include "dialogs/QuickSwitcherDialog.h"
#include "features/ClosedTabsManager.h"
#include "features/TabColorManager.h"
#include "features/AutosaveRecoveryManager.h"
#include "features/DocumentExportManager.h"
#include "features/DeveloperToolsEngine.h"
#include "features/CorrespondingFileSwitcher.h"
#include "features/LocalMcpServer.h"
#include "dialogs/CrashRecoveryDialog.h"
#include "dialogs/DeveloperToolsDialog.h"
#include "dialogs/ExportOptionsDialog.h"
#include "dialogs/TimestampConverterDialog.h"
#include <QColor>
#include <QColorDialog>
#include "dialogs/HashIntegrityDialog.h"
#include "dialogs/GenerateHashDigestDialog.h"
#include "ui_MainWindow.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QStringList>
#include <QClipboard>
#include <QStandardPaths>
#include <QWindow>
#include <QPushButton>
#include <QAbstractButton>
#include <QUuid>
#include <QTimer>
#include <QInputDialog>
#include <QPrintPreviewDialog>
#include <QPrinter>
#include <QPdfWriter>
#include <QProcess>  // Required for restartApplication() (v1.3.5)
#include <QPainter>
#include <QPageSize>
#include <QDesktopServices>
#include <QUrl>
#include <QPageLayout>
#include <QDirIterator>
#include <QScreen>
#include <QFontDatabase>
#include <QCryptographicHash>

#ifdef Q_OS_WIN
#include <Windows.h>
#endif

#include "DockAreaWidget.h"

#include "ApplicationSettings.h"

#include "ScintillaNext.h"

#include "RecentFilesListManager.h"
#include "RecentFilesListMenuBuilder.h"
#include "EditorManager.h"

#include "LuaConsoleDock.h"
#include "LanguageInspectorDock.h"
#include "EditorInspectorDock.h"
#include "FolderAsWorkspaceDock.h"
#include "FileBrowserDock.h"
#include "Base64Utils.h"
#include "NumberConverter.h"
#include "GuidTimestampUtils.h"
#include "ColorPreviewCallTip.h"
#include "CodeCompressPretty.h"
#include "MathEvaluator.h"
#include "JsEvaluator.h"
#include "JsEvaluationDialog.h"
#include "FocusedView.h"
#include "FocusedViewDialog.h"
#include "LogAutoTimestamp.h"
#include "SearchResultsDock.h"
#include "DebugLogDock.h"
#include "FileListDock.h"
#include "FunctionListDock.h"
#include "ChangeHistoryDecorator.h"
#include "ExternalToolManager.h"
#include "RunDialog.h"
#include "ManageToolsDialog.h"
#include "RegexHelperDialog.h"
#include "EncryptDialog.h"
#include "DecryptDialog.h"
#include "ClipboardHistoryDialog.h"
#include "TransparencyDialog.h"
#include "MkcertDialog.h"
#include "../features/TransparentWindowManager.h"
#include "../features/ClipboardMonitor.h"
#include "../features/PythonScriptEngine.h"
#include "../features/spell/SpellCheckDecorator.h"
#include "../utils/CryptoManager.h"
#include "../features/TailMonitoringManager.h"
#include "TailOptionsDialog.h"
#include "../features/PerformanceProfiler.h"
#include "PerformanceDiagnosticsDialog.h"

#include "FindReplaceDialog.h"
#include "MacroRunDialog.h"
#include "MacroSaveDialog.h"
#include "PreferencesDialog.h"
#include "ShortcutCustomizerDialog.h"
#include "CustomizeToolbarDialog.h"
#include "../features/ToolbarIconManager.h"
#include "../widgets/PreviewTabWidget.h"
#include "ColumnEditorDialog.h"

#include "TabsQuickActionsBar.h"

#include "QuickFindWidget.h"

#include "EditorPrintPreviewRenderer.h"
#include "MacroEditorDialog.h"

#include "ZoomEventWatcher.h"
#include "ShiftMiddleClickBlocker.h"
#include "ShiftWheelToHorizontalScrollFilter.h"

#include "FileDialogHelpers.h"

#include "HtmlConverter.h"
#include "RtfConverter.h"

#include "FadingIndicator.h"

#include <algorithm>
#include <array>
#include <optional>

#include "ActionUtils.h"

namespace {
std::optional<QCryptographicHash::Algorithm> getHashAlgorithm(const QString &algStr) {
    if (algStr == QLatin1String("MD5")) {
        return QCryptographicHash::Md5;
    }
    if (algStr == QLatin1String("SHA1") || algStr == QLatin1String("SHA-1")) {
        return QCryptographicHash::Sha1;
    }
    if (algStr == QLatin1String("SHA256") || algStr == QLatin1String("SHA-256")) {
        return QCryptographicHash::Sha256;
    }
    if (algStr == QLatin1String("SHA384") || algStr == QLatin1String("SHA-384")) {
        return QCryptographicHash::Sha384;
    }
    if (algStr == QLatin1String("SHA512") || algStr == QLatin1String("SHA-512")) {
        return QCryptographicHash::Sha512;
    }
    if (algStr == QLatin1String("SHA3-1") || algStr == QLatin1String("SHA3_224") ||
        algStr == QLatin1String("SHA3-224")) {
        return QCryptographicHash::Sha3_224;
    }
    if (algStr == QLatin1String("SHA3-256") || algStr == QLatin1String("SHA3_256")) {
        return QCryptographicHash::Sha3_256;
    }
    if (algStr == QLatin1String("SHA3-384") || algStr == QLatin1String("SHA3_384")) {
        return QCryptographicHash::Sha3_384;
    }
    if (algStr == QLatin1String("SHA3-512") || algStr == QLatin1String("SHA3_512")) {
        return QCryptographicHash::Sha3_512;
    }
    return std::nullopt;
}

QString computeHashString(const QString &algStr, const QByteArray &data, const QString & /*validatorSuffix*/ = {}) {
    if (const QString digest = GenerateHashDigestDialog::computeSingleDigest(algStr, data); !digest.isEmpty()) {
        return digest;
    }
    return QObject::tr("(Unknown algorithm %1)").arg(algStr);
}

QString computeFileHash(const QString &algStr, const QString &filePath, QString *errorOut) {
    QFile f(filePath);
    if (!f.open(QFile::ReadOnly)) {
        if (errorOut) {
            *errorOut = f.errorString();
        }
        return {};
    }
    if (const auto alg = getHashAlgorithm(algStr)) {
        QCryptographicHash hasher(*alg);
        hasher.addData(&f);
        return QString::fromLatin1(hasher.result().toHex());
    }
    const QByteArray data = f.readAll();
    return GenerateHashDigestDialog::computeSingleDigest(algStr, data);
}

void executeMacroOnEditor(const Macro *macro, ScintillaNext *ed, int times) {
    if (!ed || !macro) {
        return;
    }
    if (times > 0) {
        macro->replay(ed, times);
    } else if (times == -1) {
        macro->replayTillEndOfFile(ed);
    }
}

QAction *findActionByName(const MainWindow *window, const QString &actionName, const QList<QAction *> &allActions) {
    QAction *action = window->findChild<QAction *>(QStringLiteral("action") + actionName, Qt::FindDirectChildrenOnly);
    if (!action) {
        action = window->findChild<QAction *>(actionName);
    }
    if (!action) {
        const auto it = std::ranges::find_if(allActions, [&actionName](const QAction *act) {
            return act &&
                   (act->objectName() == actionName || act->objectName() == QStringLiteral("action") + actionName);
        });
        if (it != allActions.cend()) {
            action = *it;
        }
    }
    return action;
}

QList<QKeySequence> parseShortcutSequences(const QVariant &value) {
    QStringList shortcutStrings;
    if (value.canConvert<QStringList>()) {
        shortcutStrings = value.toStringList();
    } else if (value.canConvert<QString>()) {
        shortcutStrings = QStringList{value.toString()};
    }

    QList<QKeySequence> shortcuts;
    for (const QString &shortcutString : shortcutStrings) {
        const auto sequence = QKeySequence(shortcutString);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        if (!sequence.isEmpty() && sequence[0].key() != Qt::Key_unknown) {
#else
        if (!sequence.isEmpty() && (sequence[0] & ~Qt::KeyboardModifierMask) != Qt::Key_unknown) {
#endif
            shortcuts.append(sequence);
        }
    }
    return shortcuts;
}
}  // namespace

MainWindow::MainWindow(SparkNotePadApplication *app)  // NOSONAR(cpp:S3776, cpp:S138)
    : ui(new Ui::MainWindow),                         // NOSONAR(cpp:S5025)
      app(app),
      zoomEventWatcher(new ZoomEventWatcher(this)),
      shiftMiddleClickBlocker(new ShiftMiddleClickBlocker(this)),
      shiftWheelToHorizontalScrollFilter(new ShiftWheelToHorizontalScrollFilter(this)) {
    qInfo(Q_FUNC_INFO);

    setAttribute(Qt::WA_DeleteOnClose);

    ui->setupUi(this);
    ui->mainToolBar->setIconSize(QSize(24, 24));
    ui->mainToolBar->setAttribute(Qt::WA_AlwaysShowToolTips, true);
    ui->mainToolBar->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->mainToolBar, &QToolBar::customContextMenuRequested, this, &MainWindow::onToolbarContextMenu);
    for (QAction *act : ui->mainToolBar->actions()) {
        if (!act->isSeparator()) {
            if (QWidget *w = ui->mainToolBar->widgetForAction(act)) {
                w->setAttribute(Qt::WA_AlwaysShowToolTips, true);
                w->setToolTip(act->toolTip());
            }
        }
    }

    applyCustomShortcuts();

    qInfo("setupUi Completed");

    // Create and set up the connections to the docked editor first
    dockedEditor = new DockedEditor(this);
    connect(dockedEditor, &DockedEditor::editorCloseRequested, this, &MainWindow::closeFile);
    connect(dockedEditor, &DockedEditor::editorActivated, this, &MainWindow::activateEditor);
    connect(dockedEditor, &DockedEditor::editorClosed, this, [this](ScintillaNext *) {
        if (markdownSafePreviewDock && markdownSafePreviewDock->isAutoShowEnabled()) {
            const ScintillaNext *ed = currentEditor();
            if (!ed || !isMarkdown(ed)) {
                markdownSafePreviewDock->hide();
            }
        }
    });
    connect(dockedEditor, &DockedEditor::contextMenuRequestedForEditor, this, &MainWindow::tabBarRightClicked);
    connect(dockedEditor, &DockedEditor::titleBarDoubleClicked, this, &MainWindow::newFile);
    connect(dockedEditor, &DockedEditor::newFileRequested, this, &MainWindow::newFile);

    ThemeManager::instance()->initialize(app->getSettings());

    defaultDirectoryManager = new DefaultDirectoryManager(this, app->getSettings());

    connect(this, &MainWindow::aboutToClose, this, &MainWindow::saveSettings);

    // Set up the menus
    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::newFile);
    connect(ui->actionNewWindow, &QAction::triggered, this, &MainWindow::newWindow);
    connect(ui->actionOpen, &QAction::triggered, this, &MainWindow::openFileDialog);
    connect(ui->actionReload, &QAction::triggered, this, &MainWindow::reloadFile);

    auto *actionReopenClosedTab = new QAction(tr("Reopen Closed Tab"), this);
    actionReopenClosedTab->setObjectName(QStringLiteral("actionReopenClosedTab"));
    actionReopenClosedTab->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_T));
    connect(actionReopenClosedTab, &QAction::triggered, this, &MainWindow::reopenClosedTab);
    ui->menuFile->insertAction(ui->actionClose, actionReopenClosedTab);

    auto *actionSwitchCorresponding = new QAction(tr("Switch Header / Source"), this);
    actionSwitchCorresponding->setObjectName(QStringLiteral("actionSwitchCorresponding"));
    actionSwitchCorresponding->setShortcut(QKeySequence(Qt::Key_F4));
    connect(actionSwitchCorresponding, &QAction::triggered, this, &MainWindow::switchCorrespondingFile);
    addAction(actionSwitchCorresponding);
    ui->menuView->addAction(actionSwitchCorresponding);

    connect(ui->actionClose, &QAction::triggered, this, &MainWindow::closeCurrentFile);
    connect(ui->actionCloseAll, &QAction::triggered, this, &MainWindow::closeAllFiles);
    connect(ui->actionRestart, &QAction::triggered, this, [this] { restartApplication(false); });
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::exitApplication);

    // Split editor actions
    connect(ui->actionSplitHorizontal, &QAction::triggered, this, [this] {
        newFile();
        const ScintillaNext *newEditor = currentEditor();
        if (newEditor) {
            dockedEditor->splitToRight(newEditor);
        }
    });
    connect(ui->actionSplitVertical, &QAction::triggered, this, [this] {
        newFile();
        const ScintillaNext *newEditor = currentEditor();
        if (newEditor) {
            dockedEditor->splitToBottom(newEditor);
        }
    });

    ui->actionRestart->setStatusTip(tr("Gracefully saves settings and restarts SparkNotePad"));
    ui->actionRestart->setMenuRole(QAction::ApplicationSpecificRole);
    ui->menuEdit->removeAction(ui->actionRestart);
    ui->actionExit->setStatusTip(tr("Prompts to save open documents and quits SparkNotePad"));

#ifdef Q_OS_WIN
    ui->actionExit->setShortcut(QKeySequence("Alt+F4"));
#else
    ui->actionExit->setShortcut(QKeySequence::Quit);
#endif

    connect(ui->actionOpenFolderasWorkspace, &QAction::triggered, this, &MainWindow::openFolderAsWorkspaceDialog);

    connect(ui->actionCloseAllExceptActive, &QAction::triggered, this, &MainWindow::closeAllExceptActive);
    connect(ui->actionCloseAllToLeft, &QAction::triggered, this, &MainWindow::closeAllToLeft);
    connect(ui->actionCloseAllToRight, &QAction::triggered, this, &MainWindow::closeAllToRight);

    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveCurrentFile);
    connect(ui->actionSaveAs, &QAction::triggered, this, &MainWindow::saveCurrentFileAsDialog);
    connect(ui->actionSaveCopyAs, &QAction::triggered, this, &MainWindow::saveCopyAsDialog);
    connect(ui->actionSaveWithOriginalTime, &QAction::triggered, this, &MainWindow::saveCurrentFileWithOriginalTime);
    connect(ui->actionSaveAll, &QAction::triggered, this, &MainWindow::saveAll);
    connect(ui->actionUpdateFileTime, &QAction::triggered, this, &MainWindow::updateCurrentFileTime);
    connect(ui->actionPreserveFileTime, &QAction::toggled, this, &MainWindow::togglePreserveFileTime);

    ui->actionPreserveFileTime->setChecked(app->getSettings()->preserveFileTime());
    connect(app->getSettings(), &ApplicationSettings::preserveFileTimeChanged, ui->actionPreserveFileTime,
            &QAction::setChecked);
    connect(ui->actionRename, &QAction::triggered, this, &MainWindow::renameFile);

    connect(ui->actionExportHtml, &QAction::triggered, this, &MainWindow::exportHtmlDocument);

    connect(ui->actionExportRtf, &QAction::triggered, this, [this] {
        RtfConverter rtf(currentEditor());
        exportAsFormat(&rtf, QStringLiteral("RTF Files (*.rtf)"));
    });

    connect(ui->actionExportPdf, &QAction::triggered, this, &MainWindow::exportPdf);

    // System Transfer: Export / Import Workspace Bundle (.sparkbundle)
    auto *menuSystemTransfer = new QMenu(tr("System Transfer"), this);
    const auto *actTransferBundle =
        menuSystemTransfer->addAction(tr("Export / Import Workspace Bundle (.sparkbundle)..."));
    connect(actTransferBundle, &QAction::triggered, this, [this] {
        TransferBundleDialog dlg(this);
        dlg.exec();
    });
    ui->menuFile->insertMenu(ui->actionPrint, menuSystemTransfer);

    // File Permissions: chmod +x, chmod 0600
    auto *menuPermissions = new QMenu(tr("File Permissions"), this);
    const auto *actToggleExec = menuPermissions->addAction(tr("Toggle Executable Bit (chmod +x)"));
    connect(actToggleExec, &QAction::triggered, this, [this] {
        if (const auto *editor = currentEditor(); editor && editor->isFile()) {
            QString err;
            if (PosixFileInspector::toggleExecutable(editor->getFilePath(), &err)) {
                ui->statusBar->showMessage(tr("Updated executable bit for \"%1\"").arg(editor->getName()), 3000);
            } else {
                ui->statusBar->showMessage(tr("Failed to update executable bit: %1").arg(err), 4000);
            }
        }
    });
    const auto *actSetOwnerOnly = menuPermissions->addAction(tr("Enforce Owner-Only Private Mode (chmod 0600)"));
    connect(actSetOwnerOnly, &QAction::triggered, this, [this] {
        if (const auto *editor = currentEditor(); editor && editor->isFile()) {
            QString err;
            if (PosixFileInspector::setOwnerOnly(editor->getFilePath(), &err)) {
                ui->statusBar->showMessage(tr("Enforced owner-only 0600 permissions for \"%1\"").arg(editor->getName()),
                                           3000);
            } else {
                ui->statusBar->showMessage(tr("Failed to set 0600 permissions: %1").arg(err), 4000);
            }
        }
    });
    ui->menuFile->insertMenu(ui->actionPrint, menuPermissions);

    connect(ui->actionPrint, &QAction::triggered, this, &MainWindow::print);

    connectEditorAction(ui->actionToggleSingleLineComment, &ScintillaNext::toggleCommentSelection);
    connectEditorAction(ui->actionSingleLineComment, &ScintillaNext::commentLineSelection);
    connectEditorAction(ui->actionSingleLineUncomment, &ScintillaNext::uncommentLineSelection);

    connect(ui->actionConvertToHex, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = NumberConverter::convert(editor, NumberConverter::TargetBase::ToHex);
        if (result.success) {
            ui->statusBar->showMessage(tr("Converted '%1' → %2").arg(result.original, result.converted), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });

    connect(ui->actionInsertDateTimeShort, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result =
            GuidTimestampUtils::insertTimestamp(editor, GuidTimestampUtils::TimestampFormat::DateTimeShort);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted timestamp: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertDateTimeLong, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result =
            GuidTimestampUtils::insertTimestamp(editor, GuidTimestampUtils::TimestampFormat::DateTimeLong);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted timestamp: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertTimestampIso, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result =
            GuidTimestampUtils::insertTimestamp(editor, GuidTimestampUtils::TimestampFormat::Iso8601Local);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted ISO timestamp: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertTimestampUnix, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result =
            GuidTimestampUtils::insertTimestamp(editor, GuidTimestampUtils::TimestampFormat::UnixTimestampSecs);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted Unix timestamp: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertDateOnly, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = GuidTimestampUtils::insertTimestamp(editor, GuidTimestampUtils::TimestampFormat::DateOnly);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted date: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertTimeOnly, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = GuidTimestampUtils::insertTimestamp(editor, GuidTimestampUtils::TimestampFormat::TimeOnly);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted time: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertGuidHyphens, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = GuidTimestampUtils::insertGuid(editor, GuidTimestampUtils::GuidFormat::GuidHyphenatedLower);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted GUID: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertGuidBraces, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = GuidTimestampUtils::insertGuid(editor, GuidTimestampUtils::GuidFormat::GuidWithBracesUpper);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted GUID: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionInsertGuidCompact, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = GuidTimestampUtils::insertGuid(editor, GuidTimestampUtils::GuidFormat::GuidCompactUpper);
        if (result.success) {
            ui->statusBar->showMessage(tr("Inserted GUID: %1").arg(result.insertedText), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionConvertToDec, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = NumberConverter::convert(editor, NumberConverter::TargetBase::ToDec);
        if (result.success) {
            ui->statusBar->showMessage(tr("Converted '%1' → %2").arg(result.original, result.converted), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionConvertToBin, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = NumberConverter::convert(editor, NumberConverter::TargetBase::ToBin);
        if (result.success) {
            ui->statusBar->showMessage(tr("Converted '%1' → %2").arg(result.original, result.converted), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionConvertToOct, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = NumberConverter::convert(editor, NumberConverter::TargetBase::ToOct);
        if (result.success) {
            ui->statusBar->showMessage(tr("Converted '%1' → %2").arg(result.original, result.converted), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });

    const auto handleFormat = [this](CodeCompressPretty::Language lang, bool minify) {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result =
            minify ? CodeCompressPretty::compress(editor, lang) : CodeCompressPretty::prettify(editor, lang);
        if (result.success) {
            const QString actionName = minify ? tr("Minified") : tr("Prettified");
            const QString target = result.wholeDocument ? tr("entire document") : tr("selection");
            const QString langStr = CodeCompressPretty::languageName(result.detectedLanguage);
            ui->statusBar->showMessage(tr("%1 %2 as %3").arg(actionName, target, langStr), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 5000);
        }
    };

    connect(ui->actionFormatAuto, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Auto, false); });
    connect(ui->actionMinifyAuto, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Auto, true); });
    connect(ui->actionFormatJson, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Json, false); });
    connect(ui->actionMinifyJson, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Json, true); });
    connect(ui->actionFormatJson5, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Json5, false); });
    connect(ui->actionMinifyJson5, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Json5, true); });
    connect(ui->actionFormatCss, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Css, false); });
    connect(ui->actionMinifyCss, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Css, true); });
    connect(ui->actionFormatJs, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::JavaScript, false); });
    connect(ui->actionMinifyJs, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::JavaScript, true); });

    ui->menuCodeFormatter->addSeparator();

    auto *actionFormatXml = new QAction(tr("Prettify XML / HTML"), this);
    connect(actionFormatXml, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Xml, false); });
    ui->menuCodeFormatter->addAction(actionFormatXml);

    auto *actionMinifyXml = new QAction(tr("Minify XML / HTML"), this);
    connect(actionMinifyXml, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Xml, true); });
    ui->menuCodeFormatter->addAction(actionMinifyXml);

    ui->menuCodeFormatter->addSeparator();

    auto *actionFormatSql = new QAction(tr("Prettify SQL Query"), this);
    connect(actionFormatSql, &QAction::triggered, this,
            [handleFormat] { handleFormat(CodeCompressPretty::Language::Sql, false); });
    ui->menuCodeFormatter->addAction(actionFormatSql);

    // Document Statistics & Forensics (Pluma style + Shannon Entropy)
    auto *actionDocStats = new QAction(tr("&Document Statistics & Forensics..."), this);
    actionDocStats->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_D));
    actionDocStats->setStatusTip(tr("View document lines, words, characters, reading time, and Shannon entropy"));
    connect(actionDocStats, &QAction::triggered, this, &MainWindow::showDocumentStatistics);
    ui->menuView->addAction(actionDocStats);

    // Side-by-side Visual Diff (Notepad-- / Kate DiffWidget style)
    auto *actionCompareFiles = new QAction(tr("&Compare Files / Tabs (Diff)..."), this);
    actionCompareFiles->setObjectName(QStringLiteral("actionCompareFiles"));
    actionCompareFiles->setIcon(QIcon(QStringLiteral(":/icons/list_with_icons.svg")));
    actionCompareFiles->setIconVisibleInMenu(true);
    actionCompareFiles->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_C));
    actionCompareFiles->setStatusTip(tr("Compare two open tabs or files side-by-side with synchronized scrolling"));
    connect(actionCompareFiles, &QAction::triggered, this, [this] { showFileDiffDialog(); });
    ui->menuView->addAction(actionCompareFiles);
    ui->menuView->addAction(ui->actionToggleHexBinaryView);

    // JWT Decoder action
    auto *actionDecodeJwt = new QAction(tr("&Decode JSON Web Token (JWT)"), this);
    actionDecodeJwt->setStatusTip(tr("Decode selected JWT token or current document into formatted JSON"));
    connect(actionDecodeJwt, &QAction::triggered, this, &MainWindow::decodeJwtToken);
    ui->menuEdit->addAction(actionDecodeJwt);

    ui->actionEvaluateMathAppend->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_E));
    ui->actionEvaluateMathReplace->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_E));

    connect(ui->actionEvaluateMathAppend, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result = MathEvaluator::evaluateInEditor(editor, MathEvaluator::Action::AppendResult);
        if (result.success) {
            ui->statusBar->showMessage(tr("Calculated: %1 = %2").arg(result.expression, result.formattedResult), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });

    connect(ui->actionEvaluateMathReplace, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result = MathEvaluator::evaluateInEditor(editor, MathEvaluator::Action::ReplaceExpression);
        if (result.success) {
            ui->statusBar->showMessage(tr("Calculated: %1 → %2").arg(result.expression, result.formattedResult), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });

    connect(ui->actionEvaluateJsReplace, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result = JsEvaluator::evaluateInEditor(editor, JsEvaluator::ReplaceSelection);
        if (result.success) {
            ui->statusBar->showMessage(tr("JS Evaluated in %1 ms: %2")
                                           .arg(QString::number(result.executionTimeMs, 'f', 2), result.resultString),
                                       3000);
        } else {
            ui->statusBar->showMessage(tr("JS Error: %1").arg(result.errorMessage), 4000);
        }
    });

    connect(ui->actionEvaluateJsAppend, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result = JsEvaluator::evaluateInEditor(editor, JsEvaluator::AppendComment);
        if (result.success) {
            ui->statusBar->showMessage(tr("JS Evaluated in %1 ms").arg(QString::number(result.executionTimeMs, 'f', 2)),
                                       3000);
        } else {
            ui->statusBar->showMessage(tr("JS Error: %1").arg(result.errorMessage), 4000);
        }
    });

    connect(ui->actionEvaluateJsDialog, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        QString initialCode;
        if (editor && editor->selectionStart() != editor->selectionEnd()) {
            initialCode = QString::fromUtf8(editor->get_text_range(static_cast<int>(editor->selectionStart()),
                                                                   static_cast<int>(editor->selectionEnd())));
        }
        JsEvaluationDialog dlg(this, editor, initialCode);
        dlg.exec();
    });

    connect(ui->actionColorPreview, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }

        auto *cp = editor->findChild<ColorPreviewCallTip *>(QString(), Qt::FindDirectChildrenOnly);
        if (cp) {
            const auto pos = static_cast<int>(
                (editor->selectionStart() != editor->selectionEnd()) ? editor->selectionStart() : editor->currentPos());
            if (cp->showPreviewAt(pos)) {
                cp->openColorDialogAndReplace();
            } else {
                ui->statusBar->showMessage(tr("No color code found under cursor (supports #HEX, rgb(), rgba(), hsl())"),
                                           4000);
            }
        }
    });

    connect(ui->actionBase64Encode, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = Base64Utils::encode(editor);
        if (result.success) {
            ui->statusBar->showMessage(
                result.wholeDocument ? tr("Base64 encoded entire document") : tr("Base64 encoded selection"), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionURLEncode, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const QByteArray selection = editor->getSelText();
        editor->replaceSel(selection.toPercentEncoding().constData());
    });
    connect(ui->actionBase64Decode, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const auto result = Base64Utils::decode(editor);
        if (result.success) {
            ui->statusBar->showMessage(
                result.wholeDocument ? tr("Base64 decoded entire document") : tr("Base64 decoded selection"), 3000);
        } else {
            ui->statusBar->showMessage(result.errorMessage, 4000);
        }
    });
    connect(ui->actionURLDecode, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        const QByteArray selection = editor->getSelText();
        editor->replaceSel(QByteArray::fromPercentEncoding(selection).constData());
    });
    connect(ui->actionCopyURL, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const auto pos = static_cast<int>((contextMenuPos != -1) ? contextMenuPos : editor->currentPos());
        contextMenuPos = -1;
        UrlUtils::copyUrlAtPosition(editor, pos);
    });

    connect(ui->actionOpenURL, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const auto pos = static_cast<int>((contextMenuPos != -1) ? contextMenuPos : editor->currentPos());
        contextMenuPos = -1;
        UrlUtils::openUrlAtPosition(editor, pos);
    });

    // Encoding actions
    connect(ui->actionShowEncodingInfo, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            EncodingSelectionDialog dlg(ed, this);
            if (dlg.exec() == QDialog::Accepted) {
                ui->statusBar->refresh(ed);
            }
        }
    });

    connect(ui->actionConvertToUtf8, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->convertToEncoding(QStringLiteral("UTF-8"), ScintillaNext::BomType::None);
            ui->statusBar->refresh(ed);
        }
    });
    connect(ui->actionConvertToUtf8Bom, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->convertToEncoding(QStringLiteral("UTF-8"), ScintillaNext::BomType::Utf8);
            ui->statusBar->refresh(ed);
        }
    });
    connect(ui->actionConvertToAnsi, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->convertToEncoding(QStringLiteral("windows-1252"), ScintillaNext::BomType::None);
            ui->statusBar->refresh(ed);
        }
    });
    connect(ui->actionConvertToUtf16Le, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->convertToEncoding(QStringLiteral("UTF-16LE"), ScintillaNext::BomType::Utf16LE);
            ui->statusBar->refresh(ed);
        }
    });
    connect(ui->actionConvertToUtf16Be, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->convertToEncoding(QStringLiteral("UTF-16BE"), ScintillaNext::BomType::Utf16BE);
            ui->statusBar->refresh(ed);
        }
    });

    const auto reopenWith = [this](const QString &enc) {
        if (auto *ed = currentEditor()) {
            if (!ed->isFile()) {
                ModernMessageBox::information(this, tr("SparkNotePad"),
                                              tr("Cannot reopen unsaved new buffer from disk."));
                return;
            }
            ed->reloadWithEncoding(enc);
            ui->statusBar->refresh(ed);
        }
    };

    connect(ui->actionReopenUtf8, &QAction::triggered, this, [reopenWith] { reopenWith(QStringLiteral("UTF-8")); });
    connect(ui->actionReopenAnsi, &QAction::triggered, this,
            [reopenWith] { reopenWith(QStringLiteral("windows-1252")); });
    connect(ui->actionReopenUtf16Le, &QAction::triggered, this,
            [reopenWith] { reopenWith(QStringLiteral("UTF-16LE")); });
    connect(ui->actionReopenUtf16Be, &QAction::triggered, this,
            [reopenWith] { reopenWith(QStringLiteral("UTF-16BE")); });
    connect(ui->actionReopenShiftJis, &QAction::triggered, this,
            [reopenWith] { reopenWith(QStringLiteral("Shift-JIS")); });
    connect(ui->actionReopenGbk, &QAction::triggered, this, [reopenWith] { reopenWith(QStringLiteral("GB18030")); });
    connect(ui->actionReopenBig5, &QAction::triggered, this, [reopenWith] { reopenWith(QStringLiteral("Big5")); });
    connect(ui->actionReopenEucKr, &QAction::triggered, this, [reopenWith] { reopenWith(QStringLiteral("EUC-KR")); });
    connect(ui->actionReopenWin1251, &QAction::triggered, this,
            [reopenWith] { reopenWith(QStringLiteral("windows-1251")); });
    connect(ui->actionReopenWin1250, &QAction::triggered, this,
            [reopenWith] { reopenWith(QStringLiteral("windows-1250")); });
    connect(ui->actionReopenCp437, &QAction::triggered, this, [reopenWith] { reopenWith(QStringLiteral("IBM850")); });
    connect(ui->actionReopenMore, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            EncodingSelectionDialog dlg(ed, this);
            if (dlg.exec() == QDialog::Accepted) {
                ui->statusBar->refresh(ed);
            }
        }
    });

    connect(ui->actionShowCharacterInfo, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const CharacterInfo::Details details = CharacterInfo::getDetailsAt(editor);
        if (!details.isValid) {
            ModernMessageBox::information(this, tr("SparkNotePad"), tr("No character found at the current position."));
            return;
        }
        CharacterInfoDialog dlg(details, this);
        dlg.exec();
    });

    connect(ui->actionClearRecentFilesList, &QAction::triggered, app->getRecentFilesListManager(),
            &RecentFilesListManager::clear);

    connect(ui->actionMoveToTrash, &QAction::triggered, this, &MainWindow::moveCurrentFileToTrash);

    const auto *recentFileListMenuBuilder = new RecentFilesListMenuBuilder(app->getRecentFilesListManager());
    connect(ui->menuRecentFiles, &QMenu::aboutToShow, this, [this, recentFileListMenuBuilder] {
        // NOTE: its unfortunate that this has to be hard coded, but there's no way
        // to easily determine what should or shouldn't be there
        while (ui->menuRecentFiles->actions().size() > 4) {
            delete ui->menuRecentFiles->actions().takeLast();  // NOSONAR(cpp:S5025)
        }

        recentFileListMenuBuilder->populateMenu(ui->menuRecentFiles);
    });

    connect(ui->actionRestoreRecentlyClosedFile, &QAction::triggered, this, [this, app] {
        if (app->getRecentFilesListManager()->count() > 0) {
            openFileList(QStringList() << app->getRecentFilesListManager()->mostRecentFile());
        }
    });

    connect(ui->actionOpenAllRecentFiles, &QAction::triggered, this,
            [this, app] { openFileList(app->getRecentFilesListManager()->fileList()); });

    connect(recentFileListMenuBuilder, &RecentFilesListMenuBuilder::fileOpenRequest, this, &MainWindow::openFile);

    auto *eolActionGroup = new QActionGroup(this);
    eolActionGroup->addAction(ui->actionWindows);
    eolActionGroup->addAction(ui->actionUnix);
    eolActionGroup->addAction(ui->actionMacintosh);

    ui->actionWindows->setData(SC_EOL_CRLF);
    ui->actionUnix->setData(SC_EOL_LF);
    ui->actionMacintosh->setData(SC_EOL_CR);

    const auto handleEolTrigger = [this] {
        // qobject_cast lets us look at which specific action was clicked
        if (const auto *action = qobject_cast<QAction *>(sender())) {
            const int eolMode = action->data().toInt();
            convertEOLs(eolMode);
        }
    };

    // Connect all three to the same handler
    connect(ui->actionWindows, &QAction::triggered, this, handleEolTrigger);
    connect(ui->actionUnix, &QAction::triggered, this, handleEolTrigger);
    connect(ui->actionMacintosh, &QAction::triggered, this, handleEolTrigger);

    connect(ui->actionUpperCase, &QAction::triggered, this, &MainWindow::upperCaseSelection);
    connect(ui->actionLowerCase, &QAction::triggered, this, &MainWindow::lowerCaseSelection);
    connect(ui->actionInvertCase, &QAction::triggered, this, &MainWindow::invertCaseSelection);
    connect(ui->actionTitleCase, &QAction::triggered, this, &MainWindow::titleCaseSelection);
    connect(ui->actionSentenceCase, &QAction::triggered, this, &MainWindow::sentenceCaseSelection);

    connectEditorAction(ui->actionDuplicateCurrentLine, &ScintillaNext::lineDuplicate);
    connectEditorAction(ui->actionMoveSelectedLinesUp, &ScintillaNext::moveSelectedLinesUp);
    connectEditorAction(ui->actionMoveSelectedLinesDown, &ScintillaNext::moveSelectedLinesDown);

    connect(ui->actionSplitLines, &QAction::triggered, this, [this] {
        currentEditor()->targetFromSelection();
        currentEditor()->linesSplit(0);
    });

    connect(ui->actionJoinLines, &QAction::triggered, this, [this] {
        currentEditor()->targetFromSelection();
        currentEditor()->linesJoin();
    });

    connect(ui->actionRemoveEmptyLines, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        Finder f(editor);
        const UndoAction ua(editor);

        f.options().text = QStringLiteral("\\R\\R+");
        f.options().flags = Scintilla::FindOption::RegExp;
        f.replaceAll(editor->eolString());

        // The regex will not entirely remove a blank first line
        editor->deleteLeadingEmptyLines();

        // Regex will also not delete the final blank line
        editor->deleteTrailingEmptyLines();
    });

    connectEditorAction(ui->actionTrimTrailingSpace, &ScintillaNext::trimTrailingWhitespace);
    connectEditorAction(ui->actionRemoveDuplicateLines, &ScintillaNext::removeDuplicateLines);
    connectEditorAction(ui->actionRemoveConsecutiveDuplicateLines, &ScintillaNext::removeConsecutiveDuplicateLines);

    connect(ui->actionReverseLineOrder, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(ReverseSorter(Sorter::Direction::Ascending));
    });
    connect(ui->actionSortLinesAsc, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(CaseSensitiveSorter(Sorter::Direction::Ascending));
    });
    connect(ui->actionSortLinesAscCaseInsensitive, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(CaseInsensitiveSorter(Sorter::Direction::Ascending));
    });
    connect(ui->actionSortLinesbyLengthAsc, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(LineLengthSorter(Sorter::Direction::Ascending));
    });
    connect(ui->actionSortLinesDesc, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(CaseSensitiveSorter(Sorter::Direction::Descending));
    });
    connect(ui->actionSortLinesDescCaseInsensitive, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(CaseInsensitiveSorter(Sorter::Direction::Descending));
    });
    connect(ui->actionSortLinesbyLengthDesc, &QAction::triggered, this, [this] {
        ScintillaSorter scintillaSorter(currentEditor());
        scintillaSorter.sort(LineLengthSorter(Sorter::Direction::Descending));
    });

    connect(ui->actionColumnMode, &QAction::triggered, this, [this] {
        ColumnEditorDialog *columnEditor = findChild<ColumnEditorDialog *>(QString(), Qt::FindDirectChildrenOnly);

        if (columnEditor == Q_NULLPTR) {
            columnEditor = new ColumnEditorDialog(this);
        }

        columnEditor->show();
        columnEditor->raise();
        columnEditor->activateWindow();
    });

    connectEditorAction(ui->actionUndo, &ScintillaNext::undo);
    connectEditorAction(ui->actionRedo, &ScintillaNext::redo);
    connectEditorAction(ui->actionCut, &ScintillaNext::cutAllowLine);
    connectEditorAction(ui->actionCopy, &ScintillaNext::copyAllowLine);
    connectEditorAction(ui->actionDelete, &ScintillaNext::clear);
    connectEditorAction(ui->actionPaste, &ScintillaNext::paste);
    connect(ui->actionPasteAndMatchStyle, &QAction::triggered, this, &MainWindow::onPasteAndMatchStyleTriggered);
#ifdef Q_OS_MACOS
    ui->actionPasteAndMatchStyle->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_V));
#else
    ui->actionPasteAndMatchStyle->setShortcuts(
        {QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_V), QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_V)});
#endif
    connect(ui->actionSearchGoogle, &QAction::triggered, this, &MainWindow::onSearchGoogleTriggered);
    ui->actionSearchGoogle->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_G));
    connectEditorAction(ui->actionSelectAll, &ScintillaNext::selectAll);
    connect(ui->actionSelectNext, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();

        editor->setSearchFlags(SCFIND_NONE);
        editor->targetWholeDocument();
        editor->multipleSelectAddNext();
    });
    connect(ui->actionCopyFullPath, &QAction::triggered, this, [this] {
        const auto *editor = currentEditor();
        if (editor && editor->isFile()) {
            QApplication::clipboard()->setText(editor->getFilePath());
        }
    });
    connect(ui->actionCopyFileName, &QAction::triggered, this,
            [this] { QApplication::clipboard()->setText(currentEditor()->getName()); });
    connect(ui->actionCopyFileDirectory, &QAction::triggered, this, [this] {
        const auto *editor = currentEditor();
        if (editor && editor->isFile()) {
            QApplication::clipboard()->setText(editor->getPath());
        }
    });

    connect(ui->actionCopyAsHtml, &QAction::triggered, this, [this] {
        HtmlConverter html(currentEditor());
        copyAsFormat(&html, "text/html");
    });

    connect(ui->actionCopyAsRtf, &QAction::triggered, this, [this] {
        RtfConverter rtf(currentEditor());
        copyAsFormat(&rtf, "Rich Text Format");
    });

    connectEditorAction(ui->actionIncreaseIndent, &ScintillaNext::tab);
    connectEditorAction(ui->actionDecreaseIndent, &ScintillaNext::backTab);

    addAction(ui->actionToggleOverType);
    connect(ui->actionToggleOverType, &QAction::triggered, this, [this] {
        currentEditor()->editToggleOvertype();
        ui->statusBar->refresh(currentEditor());
    });

    auto *srDock = new SearchResultsDock(this);
    addDockWidget(Qt::BottomDockWidgetArea, srDock);
    srDock->toggleViewAction()->setShortcut(Qt::Key_F7);
    ui->menuView->addAction(srDock->toggleViewAction());

    // NOLINTBEGIN(bugprone-easily-swappable-parameters)
    connect(srDock, &SearchResultsDock::searchResultActivated, this,
            [this](ScintillaNext *editor, int lineNumber, int startPositionFromBeginning,
                   int endPositionFromBeginning)  // NOSONAR(cpp:S5817)
            {
                dockedEditor->switchToEditor(editor);

                const auto linePos = static_cast<int>(editor->positionFromLine(lineNumber));
                editor->goToRange({linePos + startPositionFromBeginning, linePos + endPositionFromBeginning});
                editor->verticalCentreCaret();

                editor->grabFocus();
            });
    // NOLINTEND(bugprone-easily-swappable-parameters)

    // NOLINTBEGIN(bugprone-easily-swappable-parameters)
    connect(srDock, &SearchResultsDock::diskSearchResultActivated, this,
            [this, app](const QString &filePath, int lineNumber, int startPositionFromBeginning,
                        int endPositionFromBeginning)  // NOSONAR(cpp:S5817)
            {
                if (!QFileInfo::exists(filePath)) {
                    ui->statusBar->showMessage(tr("File not found: %1").arg(filePath), 4000);
                    return;
                }
                openFile(filePath);
                if (ScintillaNext *editor = app->getEditorManager()->getEditorByFilePath(filePath); editor != nullptr) {
                    dockedEditor->switchToEditor(editor);
                    const auto linePos = static_cast<int>(editor->positionFromLine(lineNumber));
                    editor->goToRange({linePos + startPositionFromBeginning, linePos + endPositionFromBeginning});
                    editor->verticalCentreCaret();
                    editor->grabFocus();
                }
            });
    // NOLINTEND(bugprone-easily-swappable-parameters)

    auto *actionRegexHelper = new QAction(tr("Regular Expression &Tester && Reference..."), this);
    actionRegexHelper->setObjectName(QStringLiteral("actionRegexHelper"));
    actionRegexHelper->setIcon(QIcon(QStringLiteral(":/icons/find.svg")));
    actionRegexHelper->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_R));
    connect(actionRegexHelper, &QAction::triggered, this, &MainWindow::onRegexHelperTriggered);
    ui->menuSearch->addAction(actionRegexHelper);

    // --- Encryption (AES-256) sub-menu (will be added to Tools menu below) ---
    menuEncryption = new QMenu(tr("&Encryption (AES-256)"), this);
    actionEncryptDoc = new QAction(tr("&Encrypt Current Document..."), this);
    actionEncryptDoc->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_E));
    connect(actionEncryptDoc, &QAction::triggered, this, &MainWindow::onEncryptDocumentTriggered);
    menuEncryption->addAction(actionEncryptDoc);

    actionDecryptDoc = new QAction(tr("&Remove Encryption / Decrypt..."), this);
    actionDecryptDoc->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_D));
    connect(actionDecryptDoc, &QAction::triggered, this, &MainWindow::onDecryptDocumentTriggered);
    menuEncryption->addAction(actionDecryptDoc);

    auto *actionHashValidator = new QAction(tr("&Hash && Authenticity Validator..."), this);
    connect(actionHashValidator, &QAction::triggered, this, &MainWindow::onHashValidatorTriggered);

    markdownSafePreviewDock = new MarkdownSafePreviewDock(this);
    markdownSafePreviewDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, markdownSafePreviewDock);
    connect(markdownSafePreviewDock, &QDockWidget::visibilityChanged, this, [this](bool visible) {
        if (visible) {
            markdownSafePreviewDock->setActiveEditor(currentEditor());
        }
    });

    clipboardHistoryDock = new ClipboardHistoryDock(this);
    clipboardHistoryDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, clipboardHistoryDock);
    connect(clipboardHistoryDock, &ClipboardHistoryDock::clipSelected, this, [this](const QString &text) {
        if (ScintillaNext *ed = currentEditor()) {
            ed->replaceSel(text.toUtf8().constData());
        }
    });

    characterInfoDock = new CharacterInfoDock(this);
    characterInfoDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, characterInfoDock);
    connect(characterInfoDock, &QDockWidget::visibilityChanged, this, [this](bool visible) {
        if (visible) {
            characterInfoDock->updateFromEditor(currentEditor());
        }
    });

    documentMinimapDock = new DocumentMinimapDock(this);
    documentMinimapDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, documentMinimapDock);
    connect(documentMinimapDock, &QDockWidget::visibilityChanged, this, [this](bool visible) {
        if (visible) {
            documentMinimapDock->syncWithEditor(currentEditor());
        }
    });

    actionQuickSwitcher = new QAction(tr("&Quick Open File or Tab..."), this);
    actionQuickSwitcher->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_P));
    connect(actionQuickSwitcher, &QAction::triggered, this, &MainWindow::openQuickSwitcher);
    addAction(actionQuickSwitcher);

    // --- Tools top-level menu (Notepad++ style) ---
    menuTools = new QMenu(tr("&Tools"), this);

    auto *actionToolsHub = new QAction(tr("Tools &Hub & Utilities Suite..."), this);
    actionToolsHub->setObjectName(QStringLiteral("actionToolsHub"));
    actionToolsHub->setIcon(QIcon(QStringLiteral(":/icons/settings.svg")));
#ifdef Q_OS_MACOS
    actionToolsHub->setShortcut(QKeySequence(Qt::CTRL | Qt::META | Qt::Key_T));
#else
    actionToolsHub->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_T));
#endif
    connect(actionToolsHub, &QAction::triggered, this, [this] { onDeveloperToolsTriggered(0); });
    menuTools->addAction(actionToolsHub);
    menuTools->addSeparator();

    // Hash submenu
    auto *menuHash = new QMenu(tr("&Hash"), this);
    struct HashAlgSpec {
        const char *label;
        const char *alg;
    };
    static constexpr std::array<HashAlgSpec, 11> hashAlgs = {{
        {"&MD5", "MD5"},
        {"&CRC32", "CRC32"},
        {"&XXHASH", "XXHASH"},
        {"&SHA-1", "SHA1"},
        {"SHA-&256", "SHA256"},
        {"SHA-&384", "SHA384"},
        {"SHA-&512", "SHA512"},
        {"SHA3-&1 (SHA3-224)", "SHA3-1"},
        {"SHA3-2&56", "SHA3-256"},
        {"SHA3-3&84", "SHA3-384"},
        {"SHA3-51&2", "SHA3-512"},
    }};
    for (const auto &h : hashAlgs) {
        auto *subHash = new QMenu(tr(h.label), this);
        const QString algStr = QLatin1String(h.alg);

        auto *actGen = new QAction(tr("&Generate..."), this);
        connect(actGen, &QAction::triggered, this, [this, algStr] {
            QString text;
            if (ScintillaNext *editor = currentEditor()) {
                const QByteArray sel = editor->getSelText();
                if (!sel.isEmpty()) {
                    text = QString::fromUtf8(sel);
                } else {
                    text = QString::fromUtf8(editor->getText(editor->length() + 1));
                }
            }
            auto *dlg = new GenerateHashDigestDialog(algStr, text, this);
            dlg->setAttribute(Qt::WA_DeleteOnClose);
            dlg->show();
        });
        subHash->addAction(actGen);

        auto *actGenFile = new QAction(tr("Generate &From File..."), this);
        connect(actGenFile, &QAction::triggered, this, [this, algStr] {
            const QString path = QFileDialog::getOpenFileName(this, tr("Select File for %1 Hash").arg(algStr));
            if (path.isEmpty()) {
                return;
            }
            QString error;
            const QString hash = computeFileHash(algStr, path, &error);
            if (hash.isEmpty() && !error.isEmpty()) {
                ModernMessageBox::critical(this, tr("Error"), tr("Cannot open file: %1 (%2)").arg(path, error));
                return;
            }
            QApplication::clipboard()->setText(hash);
            ui->statusBar->showMessage(
                tr("%1 hash of file: %2")
                    .arg(algStr, hash.left(20) + (hash.size() > 20 ? QStringLiteral("...") : QString())),
                5000);
        });
        subHash->addAction(actGenFile);

        auto *actGenSel = new QAction(tr("Generate From &Selection"), this);
        connect(actGenSel, &QAction::triggered, this, [this, algStr] {
            ScintillaNext *editor = currentEditor();
            if (!editor) {
                return;
            }
            const QByteArray selBytes = editor->getSelText();
            if (const QString sel = QString::fromUtf8(selBytes); sel.isEmpty()) {
                ui->statusBar->showMessage(tr("No selection to hash."), 3000);
                return;
            }
            const QString hash = computeHashString(algStr, selBytes, QStringLiteral(" selection"));
            QApplication::clipboard()->setText(hash);
            ui->statusBar->showMessage(
                tr("%1 hash of selection copied: %2")
                    .arg(algStr, hash.left(20) + (hash.size() > 20 ? QStringLiteral("...") : QString())),
                4000);
        });
        subHash->addAction(actGenSel);

        subHash->addSeparator();
        auto *actVerify = new QAction(tr("&Verify / Hash Authenticity Validator..."), this);
        connect(actVerify, &QAction::triggered, this, &MainWindow::onHashValidatorTriggered);
        subHash->addAction(actVerify);

        menuHash->addMenu(subHash);
    }
    menuTools->addMenu(menuHash);
    menuTools->addAction(actionHashValidator);
    menuTools->addSeparator();

    // MIME Tools submenu (Full Notepad++ MIME Tools Suite)
    auto *menuMimeTools = new QMenu(tr("&MIME Tools"), this);

    const auto applyMime = [this](auto func, const QString &statusMsg) {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const bool hasSel = !editor->selectionEmpty();
        const QString text =
            hasSel ? QString::fromUtf8(editor->getSelText()) : QString::fromUtf8(editor->getText(editor->length() + 1));
        const QString result = func(text);
        if (hasSel) {
            editor->replaceSel(result.toUtf8().constData());
        } else {
            editor->setText(result.toUtf8().constData());
        }
        ui->statusBar->showMessage(statusMsg, 3000);
    };

    // 1. Base64 Encode
    auto *actB64Enc = new QAction(tr("Base64 Encode"), this);
    connect(actB64Enc, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::base64Encode(s); }, tr("Base64 encoded."));
    });
    menuMimeTools->addAction(actB64Enc);

    // 2. Base64 Encode with padding
    auto *actB64EncPad = new QAction(tr("Base64 Encode with padding"), this);
    connect(actB64EncPad, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::base64EncodeWithPadding(s); },
                  tr("Base64 encoded with padding."));
    });
    menuMimeTools->addAction(actB64EncPad);

    // 3. Base64 Encode with Unix EOL
    auto *actB64EncUnix = new QAction(tr("Base64 Encode with Unix EOL"), this);
    connect(actB64EncUnix, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::base64EncodeUnixEol(s); },
                  tr("Base64 encoded with Unix EOL."));
    });
    menuMimeTools->addAction(actB64EncUnix);

    // 4. Base64 Encode by line
    auto *actB64EncLine = new QAction(tr("Base64 Encode by line"), this);
    connect(actB64EncLine, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::base64EncodeByLine(s); }, tr("Base64 encoded by line."));
    });
    menuMimeTools->addAction(actB64EncLine);

    // 5. Base64 Decode
    auto *actB64Dec = new QAction(tr("Base64 Decode"), this);
    connect(actB64Dec, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::base64Decode(s); }, tr("Base64 decoded."));
    });
    menuMimeTools->addAction(actB64Dec);

    // 6. Base64 Decode strict
    auto *actB64DecStrict = new QAction(tr("Base64 Decode strict"), this);
    connect(actB64DecStrict, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const bool hasSel = !editor->selectionEmpty();
        const QString text =
            hasSel ? QString::fromUtf8(editor->getSelText()) : QString::fromUtf8(editor->getText(editor->length() + 1));
        bool ok = false;
        const QString result = MimeTools::base64DecodeStrict(text, &ok);
        if (!ok) {
            QMessageBox::warning(this, tr("Base64 Decode Strict Error"),
                                 tr("Invalid Base64 data, illegal character, or incorrect padding detected."));
            return;
        }
        const QByteArray bytes = result.toUtf8();
        hasSel ? editor->replaceSel(bytes.constData()) : editor->setText(bytes.constData());
        ui->statusBar->showMessage(tr("Base64 strict decoded successfully."), 3000);
    });
    menuMimeTools->addAction(actB64DecStrict);

    // 7. Base64 Decode by line
    auto *actB64DecLine = new QAction(tr("Base64 Decode by line"), this);
    connect(actB64DecLine, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::base64DecodeByLine(s); }, tr("Base64 decoded by line."));
    });
    menuMimeTools->addAction(actB64DecLine);

    menuMimeTools->addSeparator();

    // 8. Quoted-printable Encode
    auto *actQpEnc = new QAction(tr("Quoted-printable Encode"), this);
    connect(actQpEnc, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::quotedPrintableEncode(s); },
                  tr("Quoted-printable encoded."));
    });
    menuMimeTools->addAction(actQpEnc);

    // 9. Quoted-printable Decode
    auto *actQpDec = new QAction(tr("Quoted-printable Decode"), this);
    connect(actQpDec, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::quotedPrintableDecode(s); },
                  tr("Quoted-printable decoded."));
    });
    menuMimeTools->addAction(actQpDec);

    menuMimeTools->addSeparator();

    // 10. URL Encode (RFC1738)
    auto *actUrlRfcEnc = new QAction(tr("URL Encode (RFC1738)"), this);
    connect(actUrlRfcEnc, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::urlEncodeRfc1738(s); }, tr("URL encoded (RFC1738)."));
    });
    menuMimeTools->addAction(actUrlRfcEnc);

    // 11. URL Encode (RFC1738) by line
    auto *actUrlRfcEncLine = new QAction(tr("URL Encode (RFC1738) by line"), this);
    connect(actUrlRfcEncLine, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::urlEncodeRfc1738ByLine(s); },
                  tr("URL encoded (RFC1738) by line."));
    });
    menuMimeTools->addAction(actUrlRfcEncLine);

    // 12. URL Encode (Extended)
    auto *actUrlExtEnc = new QAction(tr("URL Encode (Extended)"), this);
    connect(actUrlExtEnc, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::urlEncodeExtended(s); }, tr("URL encoded (Extended)."));
    });
    menuMimeTools->addAction(actUrlExtEnc);

    // 13. URL Encode (Extended) by line
    auto *actUrlExtEncLine = new QAction(tr("URL Encode (Extended) by line"), this);
    connect(actUrlExtEncLine, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::urlEncodeExtendedByLine(s); },
                  tr("URL encoded (Extended) by line."));
    });
    menuMimeTools->addAction(actUrlExtEncLine);

    // 14. URL Encode (Full)
    auto *actUrlFullEnc = new QAction(tr("URL Encode (Full)"), this);
    connect(actUrlFullEnc, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::urlEncodeFull(s); }, tr("URL encoded (Full)."));
    });
    menuMimeTools->addAction(actUrlFullEnc);

    // 15. URL Encode (Full) by line
    auto *actUrlFullEncLine = new QAction(tr("URL Encode (Full) by line"), this);
    connect(actUrlFullEncLine, &QAction::triggered, this, [applyMime] {
        applyMime([](const QString &s) { return MimeTools::urlEncodeFullByLine(s); },
                  tr("URL encoded (Full) by line."));
    });
    menuMimeTools->addAction(actUrlFullEncLine);

    // 16. URL Decode
    auto *actUrlDec = new QAction(tr("URL Decode"), this);
    connect(actUrlDec, &QAction::triggered, this,
            [applyMime] { applyMime([](const QString &s) { return MimeTools::urlDecode(s); }, tr("URL decoded.")); });
    menuMimeTools->addAction(actUrlDec);

    menuTools->addMenu(menuMimeTools);
    menuTools->addSeparator();

    // Converter submenu (ASCII <-> HEX)
    auto *menuConverter = new QMenu(tr("&Converter"), this);

    auto *actAsciiToHex = new QAction(tr("&ASCII to HEX"), this);
    connect(actAsciiToHex, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const QByteArray src = editor->getSelText();
        if (src.isEmpty()) {
            ui->statusBar->showMessage(tr("No selection."), 3000);
            return;
        }
        const QString hex = QString::fromLatin1(src.toHex(' '));
        editor->replaceSel(hex.toUtf8().constData());
        ui->statusBar->showMessage(tr("ASCII converted to HEX."), 3000);
    });
    menuConverter->addAction(actAsciiToHex);

    auto *actHexToAscii = new QAction(tr("&HEX to ASCII"), this);
    connect(actHexToAscii, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const QString sel = QString::fromUtf8(editor->getSelText()).trimmed().remove(QLatin1Char(' '));
        const auto bytes = QByteArray::fromHex(sel.toLatin1());
        if (bytes.isEmpty() && !sel.isEmpty()) {
            ui->statusBar->showMessage(tr("Invalid HEX input."), 3000);
            return;
        }
        editor->replaceSel(bytes.constData());
        ui->statusBar->showMessage(tr("HEX converted to ASCII."), 3000);
    });
    menuConverter->addAction(actHexToAscii);

    menuConverter->addSeparator();

    auto *actDecToHex = new QAction(tr("&Decimal to HEX"), this);
    connect(actDecToHex, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        bool ok;
        const long long val = QString::fromUtf8(editor->getSelText().trimmed()).toLongLong(&ok);
        if (!ok) {
            ui->statusBar->showMessage(tr("Selection is not a valid decimal number."), 3000);
            return;
        }
        const QString hex = QStringLiteral("0x") + QString::number(val, 16).toUpper();
        editor->replaceSel(hex.toUtf8().constData());
        ui->statusBar->showMessage(tr("Decimal converted to HEX: %1").arg(hex), 3000);
    });
    menuConverter->addAction(actDecToHex);

    auto *actHexToDec = new QAction(tr("HEX to &Decimal"), this);
    connect(actHexToDec, &QAction::triggered, this, [this] {
        ScintillaNext *const editor = currentEditor();
        if (!editor) {
            return;
        }
        bool ok;
        QString sel = QString::fromUtf8(editor->getSelText().trimmed());
        if (sel.startsWith(QLatin1String("0x"), Qt::CaseInsensitive)) {
            sel = sel.mid(2);
        }
        const long long val = sel.toLongLong(&ok, 16);
        if (!ok) {
            ui->statusBar->showMessage(tr("Selection is not a valid HEX number."), 3000);
            return;
        }
        const QString dec = QString::number(val);
        editor->replaceSel(dec.toUtf8().constData());
        ui->statusBar->showMessage(tr("HEX converted to Decimal: %1").arg(dec), 3000);
    });
    menuConverter->addAction(actHexToDec);

    menuTools->addMenu(menuConverter);
    menuTools->addSeparator();

    // Encryption (AES-256) moved into Tools
    menuTools->addMenu(menuEncryption);

    menuTools->addSeparator();

    // Developer Tools submenu
    auto *const menuDevTools = menuTools->addMenu(tr("&Developer Tools"));
    menuDevTools->setIcon(QIcon(QStringLiteral(":/icons/settings.svg")));

    auto *actionDevToolsHub = new QAction(tr("Developer Tools &Hub..."), this);
#ifdef Q_OS_MACOS
    actionDevToolsHub->setShortcut(QKeySequence(Qt::CTRL | Qt::META | Qt::Key_D));
#else
    actionDevToolsHub->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_D));
#endif
    connect(actionDevToolsHub, &QAction::triggered, this, [this] { onDeveloperToolsTriggered(4); });
    menuDevTools->addAction(actionDevToolsHub);

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("JSON Format / Prettify")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::formatJson(in, 4, err); },
            tr("JSON Prettify"));
    });

    connect(menuDevTools->addAction(tr("JSON Minify / Compact")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::minifyJson(in, err); },
            tr("JSON Minify"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("HTML Format / Prettify")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::formatHtml(in, 2, err); },
            tr("HTML Prettify"));
    });

    connect(menuDevTools->addAction(tr("HTML Minify / Compact")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::minifyHtml(in, err); },
            tr("HTML Minify"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("XML Format / Prettify")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::formatXml(in, 2, err); },
            tr("XML Prettify"));
    });

    connect(menuDevTools->addAction(tr("XML Minify / Compact")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::minifyXml(in, err); }, tr("XML Minify"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("CSS Format / Prettify")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::formatCss(in, err); },
            tr("CSS Prettify"));
    });

    connect(menuDevTools->addAction(tr("CSS Minify / Compact")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::minifyCss(in, err); }, tr("CSS Minify"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("JavaScript Format / Prettify")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::formatJs(in, err); }, tr("JS Prettify"));
    });

    connect(menuDevTools->addAction(tr("JavaScript Minify / Compact")), &QAction::triggered, this, [this] {
        applyEditorTextTransform(
            [](const QString &in, QString *err) { return DeveloperToolsEngine::minifyJs(in, err); }, tr("JS Minify"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("URL Encode")), &QAction::triggered, this, [this] {
        applyEditorTextTransform([](const QString &in, QString *) { return DeveloperToolsEngine::urlEncode(in); },
                                 tr("URL Encode"));
    });

    connect(menuDevTools->addAction(tr("URL Decode")), &QAction::triggered, this, [this] {
        applyEditorTextTransform([](const QString &in, QString *) { return DeveloperToolsEngine::urlDecode(in); },
                                 tr("URL Decode"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("Unicode Escape (\\uXXXX)")), &QAction::triggered, this, [this] {
        applyEditorTextTransform([](const QString &in, QString *) { return DeveloperToolsEngine::unicodeEscape(in); },
                                 tr("Unicode Escape"));
    });

    connect(menuDevTools->addAction(tr("Unicode Unescape")), &QAction::triggered, this, [this] {
        applyEditorTextTransform([](const QString &in, QString *) { return DeveloperToolsEngine::unicodeUnescape(in); },
                                 tr("Unicode Unescape"));
    });

    menuDevTools->addSeparator();

    connect(menuDevTools->addAction(tr("Generate UUID v4")), &QAction::triggered, this, [this] {
        ScintillaNext *const editor = currentEditor();
        if (!editor) {
            return;
        }
        const QString uuid = DeveloperToolsEngine::generateUuidV4(false, false, true);
        editor->beginUndoAction();
        editor->replaceSel(uuid.toUtf8().constData());
        editor->endUndoAction();
        ui->statusBar->showMessage(tr("Generated UUID: %1").arg(uuid), 3000);
    });

    connect(menuDevTools->addAction(tr("Timestamp Converter...")), &QAction::triggered, this, [this] {
        TimestampConverterDialog dlg(this);
        dlg.exec();
    });

    menuTools->addSeparator();

    // Markdown Live Preview submenu
    auto *menuPreview = menuTools->addMenu(tr("&Markdown Preview"));
    menuPreview->setIcon(QIcon(QStringLiteral(":/icons/view.svg")));

    auto *togglePreviewAction = markdownSafePreviewDock->toggleViewAction();
    togglePreviewAction->setText(tr("&Live Preview (Markdown)"));
    togglePreviewAction->setIcon(QIcon(QStringLiteral(":/icons/view.svg")));
    togglePreviewAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_M));
    menuPreview->addAction(togglePreviewAction);

    auto *actionOpenPreviewTab = new QAction(tr("Open Preview in &New Tab"), this);
    actionOpenPreviewTab->setIcon(QIcon(QStringLiteral(":/icons/view.svg")));
    actionOpenPreviewTab->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_P));
    connect(actionOpenPreviewTab, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            openPreviewInNewTab(ed);
        }
    });
    menuPreview->addAction(actionOpenPreviewTab);

    auto *actionAutoShowPreview = new QAction(tr("&Auto-Show Preview on Markdown Tabs"), this);
    actionAutoShowPreview->setCheckable(true);
    actionAutoShowPreview->setChecked(markdownSafePreviewDock->isAutoShowEnabled());
    connect(actionAutoShowPreview, &QAction::toggled, markdownSafePreviewDock,
            &MarkdownSafePreviewDock::setAutoShowEnabled);
    menuPreview->addAction(actionAutoShowPreview);

    menuPreview->addSeparator();

    auto *actionCopyPreviewHtml = new QAction(tr("&Copy Formatted HTML"), this);
    actionCopyPreviewHtml->setIcon(QIcon(QStringLiteral(":/icons/copy.svg")));
    connect(actionCopyPreviewHtml, &QAction::triggered, markdownSafePreviewDock, &MarkdownSafePreviewDock::copyHtml);
    menuPreview->addAction(actionCopyPreviewHtml);

    auto *actionExportPreviewHtml = new QAction(tr("&Export as HTML Document..."), this);
    actionExportPreviewHtml->setIcon(QIcon(QStringLiteral(":/icons/export.svg")));
    connect(actionExportPreviewHtml, &QAction::triggered, markdownSafePreviewDock,
            &MarkdownSafePreviewDock::exportHtml);
    menuPreview->addAction(actionExportPreviewHtml);

    // Also place Markdown Preview prominently in the View menu
    ui->menuView->addSeparator();
    ui->menuView->addMenu(menuPreview);

    menuTools->addSeparator();
    actionCustomizeToolbar = menuTools->addAction(tr("Customize Toolbar Buttons..."));
    actionCustomizeToolbar->setObjectName(QStringLiteral("actionCustomizeToolbar"));
    actionCustomizeToolbar->setIcon(QIcon(QStringLiteral(":/icons/settings.svg")));
    connect(actionCustomizeToolbar, &QAction::triggered, this, [this] {
        CustomizeToolbarDialog dlg(this, this);
        dlg.exec();
    });

    // Insert Tools menu before Macro in menubar
    menuBar()->insertMenu(ui->menuMacro->menuAction(), menuTools);

    menuClipboardMonitoring = new QMenu(tr("Clipboard &Monitoring"), this);
    actionToggleClipboardMonitoring = new QAction(tr("&Monitor Clipboard (Append to Document)"), this);
    actionToggleClipboardMonitoring->setCheckable(true);
    actionToggleClipboardMonitoring->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_B));
    connect(actionToggleClipboardMonitoring, &QAction::triggered, this,
            &MainWindow::onToggleClipboardMonitoringTriggered);
    menuClipboardMonitoring->addAction(actionToggleClipboardMonitoring);

    actionClipboardHistory = new QAction(tr("View Clipboard &History..."), this);
    connect(actionClipboardHistory, &QAction::triggered, this, &MainWindow::onClipboardHistoryTriggered);
    menuClipboardMonitoring->addAction(actionClipboardHistory);

    ui->menuEdit->addSeparator();
    ui->menuEdit->addMenu(menuClipboardMonitoring);

    // Setup Python Scripting (3.13+) Menu
    auto *menuPython = new QMenu(tr("&Python Scripting (3.13+)"), this);
    auto *actionRunPython = new QAction(tr("&Run Script / Selection"), this);
    actionRunPython->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_R));
    connect(actionRunPython, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        ui->statusBar->showMessage(tr("Running Python script..."), 2000);
        auto *task = PythonScriptEngine::startExecuteInEditorAsync(
            editor, false, [this](bool ok, const QString &msg) { ui->statusBar->showMessage(msg, ok ? 4000 : 6000); },
            10000, this);
        if (task) {
            connect(task, &PythonScriptTask::finished, task, &QObject::deleteLater);
        }
    });

    auto *actionRunPythonFile = new QAction(tr("Run Python &File..."), this);
    connect(actionRunPythonFile, &QAction::triggered, this, [this] {
        const QString filePath = QFileDialog::getOpenFileName(this, tr("Select Python Script"), QString(),
                                                              tr("Python Scripts (*.py);;All Files (*)"));
        if (filePath.isEmpty()) {
            return;
        }
        ui->statusBar->showMessage(tr("Running Python file..."), 2000);
        const QPointer<ScintillaNext> targetEditor(currentEditor());
        auto *task = PythonScriptEngine::startExecuteFileAsync(filePath, {}, this);
        connect(task, &PythonScriptTask::finished, this, [this, targetEditor, task](const PythonExecutionResult &res) {
            if (targetEditor && !res.combinedOutput.isEmpty()) {
                const QByteArray outBytes = ("\n" + res.combinedOutput).toUtf8();
                targetEditor->insertText(targetEditor->length(), outBytes.constData());
            }
            ui->statusBar->showMessage(res.success ? tr("Script executed successfully.")
                                                   : tr("Script finished with exit code %1").arg(res.exitCode),
                                       4000);
            task->deleteLater();
        });
    });

    menuPython->addAction(actionRunPython);
    menuPython->addAction(actionRunPythonFile);
    ui->menuEdit->addMenu(menuPython);

    // Setup Tail Monitoring (tail -f) Menu
    menuTailMonitoring = new QMenu(tr("Monitoring (tail -f)"), this);
    actionToggleTailMonitoring = new QAction(tr("&Monitoring (tail -f)"), this);
    actionToggleTailMonitoring->setCheckable(true);
    actionToggleTailMonitoring->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Y));
    actionToggleTailMonitoring->setToolTip(
        tr("Live disk tail monitoring: streaming appended log lines without modal dialogs"));
    actionToggleTailMonitoring->setStatusTip(
        tr("Live disk tail monitoring: streaming appended log lines without modal dialogs"));
    connect(actionToggleTailMonitoring, &QAction::triggered, this, &MainWindow::onToggleTailMonitoringTriggered);

    actionTailAutoScroll = new QAction(tr("&Auto-scroll to End on Update"), this);
    actionTailAutoScroll->setCheckable(true);
    actionTailAutoScroll->setChecked(true);
    connect(actionTailAutoScroll, &QAction::toggled, this,
            [this](bool checked) { TailMonitoringManager::instance()->setAutoScrollToEnd(currentEditor(), checked); });

    actionTailReloadNow = new QAction(tr("&Force Check / Reload Now"), this);
    connect(actionTailReloadNow, &QAction::triggered, this,
            [this] { TailMonitoringManager::instance()->forceCheck(currentEditor()); });

    actionTailOptions = new QAction(tr("Tail Monitoring &Options..."), this);
    connect(actionTailOptions, &QAction::triggered, this, [this] {
        TailOptionsDialog dlg(this, currentEditor());
        dlg.exec();
    });

    menuTailMonitoring->addAction(actionToggleTailMonitoring);
    menuTailMonitoring->addAction(actionTailAutoScroll);
    menuTailMonitoring->addAction(actionTailReloadNow);
    menuTailMonitoring->addSeparator();
    menuTailMonitoring->addAction(actionTailOptions);

    ui->menuView->addMenu(menuTailMonitoring);

    connect(TailMonitoringManager::instance(), &TailMonitoringManager::monitoringStateChanged, this,
            &MainWindow::onTailMonitoringStateChanged);
    connect(TailMonitoringManager::instance(), &TailMonitoringManager::statusMessage, this,
            [this](const QString &msg) { ui->statusBar->showMessage(msg, 4000); });

    transparentWindowManager = new TransparentWindowManager(this, this);
    connect(transparentWindowManager, &TransparentWindowManager::transparencyChanged, this,
            &MainWindow::onTransparencyChanged);

    menuTransparency = new QMenu(tr("&Window Transparency"), this);
    actionToggleTransparency = new QAction(tr("&Toggle Transparent Mode"), this);
    actionToggleTransparency->setCheckable(true);
    actionToggleTransparency->setChecked(transparentWindowManager->isEnabled());
    actionToggleTransparency->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_T));
    connect(actionToggleTransparency, &QAction::triggered, this, &MainWindow::onToggleTransparencyTriggered);
    menuTransparency->addAction(actionToggleTransparency);

    actionIncreaseOpacity = new QAction(tr("&Increase Opacity (+10%)"), this);
    actionIncreaseOpacity->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Up));
    connect(actionIncreaseOpacity, &QAction::triggered, this, &MainWindow::onIncreaseOpacityTriggered);
    menuTransparency->addAction(actionIncreaseOpacity);

    actionDecreaseOpacity = new QAction(tr("&Decrease Opacity (-10%)"), this);
    actionDecreaseOpacity->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Down));
    connect(actionDecreaseOpacity, &QAction::triggered, this, &MainWindow::onDecreaseOpacityTriggered);
    menuTransparency->addAction(actionDecreaseOpacity);

    auto *menuPresets = new QMenu(tr("Opacity &Presets"), this);
    const QVector presets = {100, 90, 80, 75, 60, 50, 40, 25};
    for (const int p : presets) {
        auto *act = new QAction(QStringLiteral("%1%").arg(p), this);
        connect(act, &QAction::triggered, this, [this, p] {
            transparentWindowManager->setOpacity(p);
            if (!transparentWindowManager->isEnabled()) {
                transparentWindowManager->setEnabled(true);
            }
        });
        menuPresets->addAction(act);
    }
    menuTransparency->addMenu(menuPresets);

    menuTransparency->addSeparator();
    actionTransparencyOptions = new QAction(tr("Transparency &Options..."), this);
    connect(actionTransparencyOptions, &QAction::triggered, this, &MainWindow::onTransparencyOptionsTriggered);
    menuTransparency->addAction(actionTransparencyOptions);

    ui->menuView->addSeparator();
    ui->menuView->addMenu(menuTransparency);

    // View toggles ported from NotepadMac
    ui->menuView->addSeparator();

    auto *actionToggleLineNumbers = new QAction(tr("Toggle &Line Numbers"), this);
    actionToggleLineNumbers->setCheckable(true);
    actionToggleLineNumbers->setChecked(true);
    connect(actionToggleLineNumbers, &QAction::toggled, this, [this](bool visible) {
        if (auto *ed = currentEditor()) {
            ed->setMarginWidthN(0, visible ? ed->textWidth(STYLE_LINENUMBER, "_9999") : 0);
        }
    });
    ui->menuView->addAction(actionToggleLineNumbers);

    auto *actionToggleFolding = new QAction(tr("Toggle Code &Folding Margin"), this);
    actionToggleFolding->setCheckable(true);
    actionToggleFolding->setChecked(true);
    connect(actionToggleFolding, &QAction::toggled, this, [this](bool visible) {
        if (auto *ed = currentEditor()) {
            ed->setMarginWidthN(2, visible ? 14 : 0);
        }
    });
    ui->menuView->addAction(actionToggleFolding);

    auto *actionToggleIndentGuides = new QAction(tr("Toggle &Indentation Guides"), this);
    actionToggleIndentGuides->setCheckable(true);
    actionToggleIndentGuides->setChecked(false);
    connect(actionToggleIndentGuides, &QAction::toggled, this, [this](bool visible) {
        if (auto *ed = currentEditor()) {
            ed->setIndentationGuides(visible ? SC_IV_LOOKBOTH : SC_IV_NONE);
        }
    });
    ui->menuView->addAction(actionToggleIndentGuides);

    auto *actionToggleCaretLine = new QAction(tr("Toggle &Caret Line Highlight"), this);
    actionToggleCaretLine->setCheckable(true);
    actionToggleCaretLine->setChecked(true);
    connect(actionToggleCaretLine, &QAction::toggled, this, [this](bool visible) {
        if (auto *ed = currentEditor()) {
            ed->setCaretLineVisible(visible);
        }
    });
    ui->menuView->addAction(actionToggleCaretLine);

    auto *actionToggleReadOnly = new QAction(tr("Toggle &Read-Only"), this);
    actionToggleReadOnly->setCheckable(true);
    actionToggleReadOnly->setChecked(false);
    connect(actionToggleReadOnly, &QAction::toggled, this, [this](bool readOnly) {
        if (auto *ed = currentEditor()) {
            ed->setReadOnly(readOnly);
            ui->statusBar->refresh(ed);
        }
    });
    ui->menuView->addAction(actionToggleReadOnly);

    ui->menuView->addSeparator();

    auto *actionZoomIn = new QAction(tr("Zoom &In"), this);
    actionZoomIn->setShortcut(QKeySequence::ZoomIn);
    connect(actionZoomIn, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->zoomIn();
        }
    });
    ui->menuView->addAction(actionZoomIn);

    auto *actionZoomOut = new QAction(tr("Zoom &Out"), this);
    actionZoomOut->setShortcut(QKeySequence::ZoomOut);
    connect(actionZoomOut, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->zoomOut();
        }
    });
    ui->menuView->addAction(actionZoomOut);

    auto *actionResetZoom = new QAction(tr("&Reset Zoom (100%)"), this);
    actionResetZoom->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_0));
    connect(actionResetZoom, &QAction::triggered, this, [this] {
        if (auto *ed = currentEditor()) {
            ed->setZoom(0);
        }
    });
    ui->menuView->addAction(actionResetZoom);

    // Format top-level menu grouping File Encoding and Line Endings
    auto *menuFormat = new QMenu(tr("F&ormat"), this);
    ui->menuEncodings->setTitle(tr("File &Encoding"));
    menuFormat->addMenu(ui->menuEncodings);
    ui->menuEOLConversion->setTitle(tr("&Line Endings"));
    menuFormat->addMenu(ui->menuEOLConversion);
    menuBar()->insertMenu(ui->menuView->menuAction(), menuFormat);

    connect(ClipboardMonitor::instance(), &ClipboardMonitor::monitoringStateChanged, this,
            &MainWindow::onClipboardMonitoringStateChanged);
    connect(ClipboardMonitor::instance(), &ClipboardMonitor::clipCaptured, this, &MainWindow::onClipboardClipCaptured);

    connect(ui->actionFind, &QAction::triggered, this, [this] { showFindReplaceDialog(FindReplaceDialog::FIND_TAB); });
    connect(ui->actionFindInFiles, &QAction::triggered, this,
            [this] { showFindReplaceDialog(FindReplaceDialog::FIND_IN_FILES_TAB); });

    connect(ui->actionFindNext, &QAction::triggered, this, [this] {
        FindReplaceDialog *f = findChild<FindReplaceDialog *>(QString(), Qt::FindDirectChildrenOnly);

        if (f) {
            f->performNextSearch();
        }
    });

    connect(ui->actionFindPrevious, &QAction::triggered, this, [this] {
        FindReplaceDialog *f = findChild<FindReplaceDialog *>(QString(), Qt::FindDirectChildrenOnly);

        if (f) {
            f->performPrevSearch();
        }
    });

    const auto selectAndFind = [this](bool forward) {
        auto *editor = currentEditor();
        const auto range = editor->getContextText();

        if (range.cpMin == range.cpMax) {
            return;
        }

        const auto text = editor->get_text_range(static_cast<int>(range.cpMin), static_cast<int>(range.cpMax));

        Finder f(editor);
        f.options().text = QString::fromUtf8(text);
        f.options().wrapAround = true;

        const FindResult result = forward ? f.findNext() : f.findPrev();

        if (result) {
            editor->goToRange(result.range);
        }
    };

    connect(ui->actionSelectandFindNext, &QAction::triggered, this, [selectAndFind] { selectAndFind(true); });

    connect(ui->actionSelectandFindPrevious, &QAction::triggered, this, [selectAndFind] { selectAndFind(false); });

    connect(ui->actionQuickFind, &QAction::triggered, this, [this] {
        QuickFindWidget *quickFind = findChild<QuickFindWidget *>(QString(), Qt::FindDirectChildrenOnly);

        if (quickFind == Q_NULLPTR) {
            quickFind = new QuickFindWidget(this);
        }

        quickFind->setEditor(currentEditor());
        quickFind->setFocus();
        quickFind->show();
    });

    connect(ui->actionReplace, &QAction::triggered, this,
            [this] { showFindReplaceDialog(FindReplaceDialog::REPLACE_TAB); });

    connect(ui->actionSearchAndBookmark, &QAction::triggered, this,
            [this] { showFindReplaceDialog(FindReplaceDialog::MARK_TAB); });

    connect(ui->actionGoToLine, &QAction::triggered, this, [this] {
        if (ScintillaNext *editor = currentEditor()) {
            GotoDialog dlg(editor, this);
            dlg.exec();
        }
    });

    // Style all actions that have a MarkerNumber and interpret that as the color needed
    const auto *markerAppDecorator = app->findChild<MarkerAppDecorator *>(QString(), Qt::FindDirectChildrenOnly);
    for (QAction *action : findChildren<QAction *>()) {
        if (action->property("MarkerNumber").isValid()) {
            const int markerNumber = action->property("MarkerNumber").toInt();
            action->setIcon(ActionUtils::createSolidIcon(markerAppDecorator->markerColor(markerNumber)));
        }
    }

    const auto mark_callback = [this, app] {
        if (const auto *decorator = app->findChild<MarkerAppDecorator *>(QString(), Qt::FindDirectChildrenOnly);
            decorator && decorator->isEnabled() && sender()->property("MarkerNumber").isValid()) {
            ScintillaNext *editor = currentEditor();
            decorator->mark(editor, sender()->property("MarkerNumber").toInt());
        }
    };

    const auto clear_mark_callback = [this, app] {
        if (const auto *decorator = app->findChild<MarkerAppDecorator *>(QString(), Qt::FindDirectChildrenOnly);
            decorator && decorator->isEnabled() && sender()->property("MarkerNumber").isValid()) {
            ScintillaNext *editor = currentEditor();
            decorator->clear(editor, sender()->property("MarkerNumber").toInt());
        }
    };

    focusedView = new FocusedView(this);

    const auto showFocusedViewDialog = [this](ScintillaNext *editor) {
        if (!focusedViewDialog) {
            focusedViewDialog = new FocusedViewDialog(focusedView, this, this);
        }
        focusedViewDialog->prepareForEditor(editor);
        focusedViewDialog->show();
        focusedViewDialog->raise();
        focusedViewDialog->activateWindow();
    };

    connect(ui->actionToggleFocusedView, &QAction::triggered, this, [this, showFocusedViewDialog] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        bool dialogNeeded = false;
        const auto result = focusedView->toggleFocusedView(editor, &dialogNeeded);
        if (!dialogNeeded) {
            ui->statusBar->showMessage(result.message, 4000);
            updateContentBasedUi(editor);
            return;
        }
        showFocusedViewDialog(editor);
    });

    connect(ui->actionFocusedViewFilterDialog, &QAction::triggered, this, [this, showFocusedViewDialog] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        showFocusedViewDialog(editor);
    });

    connect(ui->actionFocusedViewBookmarks, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result = focusedView->filterByBookmarks(editor);
        ui->statusBar->showMessage(result.message, 4000);
        updateContentBasedUi(editor);
    });

    connect(ui->actionFocusedViewClear, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        const auto result = focusedView->clearFilter(editor);
        ui->statusBar->showMessage(result.message, 4000);
        updateContentBasedUi(editor);
    });

    connect(ui->actionCustomizeStatusBarFields, &QAction::triggered, this,
            [this] { ui->statusBar->showCustomizerDialog(); });

    ui->actionToggleAutoLogTimestamp->setChecked(LogAutoTimestamp::isAutoLogEnabled());
    connect(ui->actionToggleAutoLogTimestamp, &QAction::toggled, this,
            [](bool checked) { LogAutoTimestamp::setAutoLogEnabled(checked); });

    connect(ui->actionInsertLogHeader, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        if (LogAutoTimestamp::insertLogHeader(editor)) {
            ui->statusBar->showMessage(tr("Inserted .LOG header at line 1"), 3000);
        } else {
            ui->statusBar->showMessage(tr("Document already contains .LOG header"), 3000);
        }
    });

    connect(ui->actionAppendLogTimestamp, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            ui->statusBar->showMessage(tr("No active editor"), 3000);
            return;
        }
        if (LogAutoTimestamp::appendLogTimestamp(editor)) {
            ui->statusBar->showMessage(tr("Appended log timestamp at end of document"), 3000);
        }
    });

    markOccurrences = new MarkOccurrences(this);
    connect(markOccurrences, &MarkOccurrences::occurrencesMarked, ui->statusBar,
            &EditorInfoStatusBar::setOccurrencesCount);
    connect(markOccurrences, &MarkOccurrences::marksCleared, ui->statusBar,
            &EditorInfoStatusBar::clearOccurrencesCount);

    connect(ui->actionMarkAllOccurrences, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        const int count = markOccurrences->markAll(editor);
        const QString query = markOccurrences->lastQuery();
        if (count > 0) {
            ui->statusBar->showMessage(tr("Marked %1 occurrence(s) of \"%2\"").arg(count).arg(query), 5000);
        } else if (!query.isEmpty()) {
            ui->statusBar->showMessage(tr("No occurrences found for \"%1\"").arg(query), 4000);
        } else {
            ui->statusBar->showMessage(tr("No text selected to mark"), 3000);
        }
    });

    connect(ui->actionClearAllOccurrencesMarks, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        markOccurrences->clearMarks(editor);
        ui->statusBar->showMessage(tr("Occurrence marks cleared"), 3000);
    });

    connect(ui->actionMarkStyle1, &QAction::triggered, this, mark_callback);
    connect(ui->actionMarkStyle2, &QAction::triggered, this, mark_callback);
    connect(ui->actionMarkStyle3, &QAction::triggered, this, mark_callback);

    connect(ui->actionClearStyle1, &QAction::triggered, this, clear_mark_callback);
    connect(ui->actionClearStyle2, &QAction::triggered, this, clear_mark_callback);
    connect(ui->actionClearStyle3, &QAction::triggered, this, clear_mark_callback);

    connect(ui->actionClearAllStyles, &QAction::triggered, this, [this, app] {
        if (const auto *decorator = app->findChild<MarkerAppDecorator *>(QString(), Qt::FindDirectChildrenOnly);
            decorator && decorator->isEnabled()) {
            decorator->clearAll(currentEditor());
        }
    });

    connect(ui->actionToggleBookmark, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            editor->forEachLineInSelection(static_cast<int>(editor->mainSelection()),
                                           [bookMarkDecorator](int line) { bookMarkDecorator->toggleBookmark(line); });
        }
    });

    connect(ui->actionNextBookmark, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            const auto currentLine = static_cast<int>(editor->lineFromPosition(editor->currentPos()));
            const int nextBookmarkedLine = bookMarkDecorator->nextBookmarkAfter(currentLine + 1);

            if (nextBookmarkedLine != -1) {
                editor->ensureVisibleEnforcePolicy(nextBookmarkedLine);
                editor->gotoLine(nextBookmarkedLine);
            }
        }
    });

    connect(ui->actionClearBookmarks, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            bookMarkDecorator->clearAllBookmarks();
        }
    });

    connect(ui->actionInvertBookmarks, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            for (int line = 0; line < editor->lineCount(); line++) {
                bookMarkDecorator->toggleBookmark(line);
            }
        }
    });

    connect(ui->actionPreviousBookmark, &QAction::triggered, this, [this] {
        ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            const auto currentLine = static_cast<int>(editor->lineFromPosition(editor->currentPos()));
            const int prevBookmarkedLine = bookMarkDecorator->previousBookMarkBefore(currentLine - 1);

            if (prevBookmarkedLine != -1) {
                editor->ensureVisibleEnforcePolicy(prevBookmarkedLine);
                editor->gotoLine(prevBookmarkedLine);
            }
        }
    });

    connect(ui->actionCutBookmarkedLines, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            const QString s = bookMarkDecorator->cutBookMarkedLines();

            if (!s.isEmpty()) {
                QApplication::clipboard()->setText(s);
            }
        }
    });

    connect(ui->actionCopyBookmarkedLines, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            const QString s = bookMarkDecorator->copyBookMarkedLines();

            if (!s.isEmpty()) {
                QApplication::clipboard()->setText(s);
            }
        }
    });

    connect(ui->actionDeleteBookmarkedLines, &QAction::triggered, this, [this] {
        const ScintillaNext *editor = currentEditor();
        if (!editor) {
            return;
        }
        auto *bookMarkDecorator = editor->findChild<BookMarkDecorator *>(QString(), Qt::FindDirectChildrenOnly);

        if (bookMarkDecorator && bookMarkDecorator->isEnabled()) {
            bookMarkDecorator->deleteBookMarkedLines();
        }
    });

    // The action needs added to the window so it can be triggered via the keyboard
    addAction(ui->actionNextTab);
    ui->actionNextTab->setShortcuts(ui->actionNextTab->shortcuts() << QKeySequence(Qt::CTRL | Qt::Key_PageDown));
    connect(ui->actionNextTab, &QAction::triggered, this, [this] {
        int index = dockedEditor->currentDockArea()->currentIndex();
        const int total = dockedEditor->currentDockArea()->dockWidgetsCount();

        index++;
        dockedEditor->currentDockArea()->setCurrentIndex(index < total ? index : 0);
    });

    // The action needs added to the window so it can be triggered via the keyboard
    addAction(ui->actionPreviousTab);
    ui->actionPreviousTab->setShortcuts(ui->actionPreviousTab->shortcuts() << QKeySequence(Qt::CTRL | Qt::Key_PageUp));
    connect(ui->actionPreviousTab, &QAction::triggered, this, [this] {
        int index = dockedEditor->currentDockArea()->currentIndex();
        const int total = dockedEditor->currentDockArea()->dockWidgetsCount();

        index--;
        dockedEditor->currentDockArea()->setCurrentIndex(index >= 0 ? index : total - 1);
    });

    ui->pushExitFullScreen->setParent(this);  // This is important
    ui->pushExitFullScreen->setVisible(false);
#ifdef Q_OS_MACOS
    ui->actionFullScreen->setShortcuts({QKeySequence(Qt::META | Qt::CTRL | Qt::Key_F), QKeySequence(Qt::Key_F11)});
#else
    ui->actionFullScreen->setShortcut(QKeySequence::FullScreen);
#endif
    connect(ui->pushExitFullScreen, &QPushButton::clicked, ui->actionFullScreen, &QAction::trigger);
    connect(ui->actionFullScreen, &QAction::triggered, this, [this](bool b) {
        static bool wasMaximized;
        if (b) {
            ui->menuBar->setMaximumHeight(0);
            ui->mainToolBar->setMaximumHeight(0);
            wasMaximized = isMaximized();
            if (wasMaximized) {
                setGeometry(screen()->availableGeometry());
            }
            showFullScreen();
            ui->pushExitFullScreen->setGeometry(width() - 20, 0, 20, 20);
            ui->pushExitFullScreen->show();
            ui->pushExitFullScreen->raise();
        } else {
            ui->menuBar->setMaximumHeight(QWIDGETSIZE_MAX);
            ui->mainToolBar->setMaximumHeight(QWIDGETSIZE_MAX);
            wasMaximized ? showMaximized() : showNormal();
            ui->pushExitFullScreen->hide();
        }
    });

    // Show All Characters is just a short cut to toggle whitespace and EOL on
    ui->actionShowAllCharacters->setChecked(app->getSettings()->showWhitespace() &&
                                            app->getSettings()->showEndOfLine());
    connect(ui->actionShowAllCharacters, &QAction::triggered, app->getSettings(),
            &ApplicationSettings::setShowWhitespace);
    connect(ui->actionShowAllCharacters, &QAction::triggered, app->getSettings(),
            &ApplicationSettings::setShowEndOfLine);

    // Show White Space
    ui->actionShowWhitespace->setChecked(app->getSettings()->showWhitespace());
    connect(app->getSettings(), &ApplicationSettings::showWhitespaceChanged, ui->actionShowWhitespace,
            &QAction::setChecked);
    connect(ui->actionShowWhitespace, &QAction::toggled, app->getSettings(), &ApplicationSettings::setShowWhitespace);
    // Update the "Show All Character" action
    connect(ui->actionShowWhitespace, &QAction::toggled, this,
            [this](bool b) { ui->actionShowAllCharacters->setChecked(b && ui->actionShowEndofLine->isChecked()); });

    // Show EOL
    ui->actionShowEndofLine->setChecked(app->getSettings()->showEndOfLine());
    connect(app->getSettings(), &ApplicationSettings::showEndOfLineChanged, ui->actionShowEndofLine,
            &QAction::setChecked);
    connect(ui->actionShowEndofLine, &QAction::toggled, app->getSettings(), &ApplicationSettings::setShowEndOfLine);
    // Update the "Show All Character" action
    connect(ui->actionShowEndofLine, &QAction::toggled, this,
            [this](bool b) { ui->actionShowAllCharacters->setChecked(b && ui->actionShowWhitespace->isChecked()); });

    // Show Wrap Symbol
    ui->actionShowWrapSymbol->setChecked(app->getSettings()->showWrapSymbol());
    connect(app->getSettings(), &ApplicationSettings::showWrapSymbolChanged, ui->actionShowWrapSymbol,
            &QAction::setChecked);
    connect(ui->actionShowWrapSymbol, &QAction::toggled, app->getSettings(), &ApplicationSettings::setShowWrapSymbol);

    // Show Indentation Guide
    ui->actionShowIndentGuide->setChecked(app->getSettings()->showIndentGuide());
    connect(app->getSettings(), &ApplicationSettings::showIndentGuideChanged, ui->actionShowIndentGuide,
            &QAction::setChecked);
    connect(ui->actionShowIndentGuide, &QAction::toggled, app->getSettings(), &ApplicationSettings::setShowIndentGuide);

    // Word Wrap
    ui->actionWordWrap->setChecked(app->getSettings()->wordWrap());
    connect(app->getSettings(), &ApplicationSettings::wordWrapChanged, ui->actionWordWrap, &QAction::setChecked);
    connect(ui->actionWordWrap, &QAction::toggled, app->getSettings(), &ApplicationSettings::setWordWrap);

    // URL Highlighting
    ui->actionToggleURLHighlighting->setChecked(app->getSettings()->urlHighlighting());
    connect(app->getSettings(), &ApplicationSettings::urlHighlightingChanged, ui->actionToggleURLHighlighting,
            &QAction::setChecked);
    connect(ui->actionToggleURLHighlighting, &QAction::toggled, app->getSettings(),
            &ApplicationSettings::setURLHighlighting);

    // Change History Margin
    auto *actionChangeHistory = new QAction(tr("Change &History Margin"), this);
    actionChangeHistory->setCheckable(true);
    actionChangeHistory->setChecked(app->getSettings()->showChangeHistory());
    actionChangeHistory->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_H));
    connect(app->getSettings(), &ApplicationSettings::showChangeHistoryChanged, actionChangeHistory,
            &QAction::setChecked);
    connect(actionChangeHistory, &QAction::toggled, app->getSettings(), &ApplicationSettings::setShowChangeHistory);
    ui->menuView->addAction(actionChangeHistory);

    auto *actionNextChange = new QAction(tr("&Next Change"), this);
    actionNextChange->setShortcut(QKeySequence(Qt::ALT | Qt::Key_F7));
    connect(actionNextChange, &QAction::triggered, this, [this] {
        auto *ed = currentEditor();
        if (auto *dec = ed ? ed->findChild<ChangeHistoryDecorator *>(QString(), Qt::FindDirectChildrenOnly) : nullptr) {
            const auto curLine = static_cast<int>(ed->lineFromPosition(ed->currentPos()));
            const int targetLine = dec->nextChangeAfter(curLine);
            if (targetLine != -1) {
                ed->gotoLine(targetLine);
                ed->scrollVertical(targetLine, 0);
                ed->setFocus();
            }
        }
    });
    ui->menuView->addAction(actionNextChange);

    auto *actionPrevChange = new QAction(tr("&Previous Change"), this);
    actionPrevChange->setShortcut(QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_F7));
    connect(actionPrevChange, &QAction::triggered, this, [this] {
        auto *ed = currentEditor();
        if (auto *dec = ed ? ed->findChild<ChangeHistoryDecorator *>(QString(), Qt::FindDirectChildrenOnly) : nullptr) {
            const auto curLine = static_cast<int>(ed->lineFromPosition(ed->currentPos()));
            const int targetLine = dec->previousChangeBefore(curLine);
            if (targetLine != -1) {
                ed->gotoLine(targetLine);
                ed->scrollVertical(targetLine, 0);
                ed->setFocus();
            }
        }
    });
    ui->menuView->addAction(actionPrevChange);

    // Quick Open: inserted directly after actionOpen in the File menu
    auto *actionQuickOpen = new QAction(tr("&Quick Open..."), this);
    actionQuickOpen->setObjectName(QStringLiteral("actionQuickOpen"));
    actionQuickOpen->setShortcuts({QKeySequence(Qt::CTRL | Qt::Key_P), QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_O)});
    actionQuickOpen->setStatusTip(tr("Quickly switch open tabs, recent files, or jump to line"));
    connect(actionQuickOpen, &QAction::triggered, this, [this] { showCommandPalette(false); });
    // Insert Quick Open directly after the Open action
    ui->menuFile->insertAction(ui->actionOpenFolderasWorkspace, actionQuickOpen);

    // Command Palette (Cmd+Shift+P / Ctrl+Shift+P, Kate: Ctrl+Alt+I)
    auto *actionCommandPalette = new QAction(tr("&Command Palette..."), this);
    actionCommandPalette->setObjectName(QStringLiteral("actionCommandPalette"));
    actionCommandPalette->setShortcuts(
        {QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_P), QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_I)});
    actionCommandPalette->setStatusTip(tr("Search and execute any editor command"));
    connect(actionCommandPalette, &QAction::triggered, this, [this] { showCommandPalette(true); });
    ui->menuView->addAction(actionCommandPalette);

    // Zooming controls all editors simulaneously
    connect(ui->actionZoomIn, &QAction::triggered, this, [this] {
        for (ScintillaNext *editor : editors()) {
            editor->zoomIn();
        }
        zoomLevel = static_cast<int>(currentEditor()->zoom());

        showEditorZoomLevelIndicator();
    });
    connect(ui->actionZoomOut, &QAction::triggered, this, [this] {
        // Scintilla can zoom out to "-10" but on a screen with fractional scaling it throws a lot of Qt warnings
        if (zoomLevel == -9) {
            return;
        }

        for (ScintillaNext *editor : editors()) {
            editor->zoomOut();
        }
        zoomLevel = static_cast<int>(currentEditor()->zoom());

        showEditorZoomLevelIndicator();
    });
    connect(ui->actionZoomReset, &QAction::triggered, this, [this] {
        for (ScintillaNext *editor : editors()) {
            editor->setZoom(0);
        }
        zoomLevel = 0;

        showEditorZoomLevelIndicator();
    });

    // Zoom watcher has detected a zoom event, so just trigger the UI action
    connect(zoomEventWatcher, &ZoomEventWatcher::zoomIn, ui->actionZoomIn, &QAction::trigger);
    connect(zoomEventWatcher, &ZoomEventWatcher::zoomOut, ui->actionZoomOut, &QAction::trigger);

    connectEditorAction(ui->actionFoldAll, &ScintillaNext::foldAll,
                        SC_FOLDACTION_CONTRACT | SC_FOLDACTION_CONTRACT_EVERY_LEVEL);
    connectEditorAction(ui->actionUnfoldAll, &ScintillaNext::foldAll,
                        SC_FOLDACTION_EXPAND | SC_FOLDACTION_CONTRACT_EVERY_LEVEL);

    connectEditorAction(ui->actionFoldLevel1, &ScintillaNext::foldAllLevels, 0);
    connectEditorAction(ui->actionFoldLevel2, &ScintillaNext::foldAllLevels, 1);
    connectEditorAction(ui->actionFoldLevel3, &ScintillaNext::foldAllLevels, 2);
    connectEditorAction(ui->actionFoldLevel4, &ScintillaNext::foldAllLevels, 3);
    connectEditorAction(ui->actionFoldLevel5, &ScintillaNext::foldAllLevels, 4);
    connectEditorAction(ui->actionFoldLevel6, &ScintillaNext::foldAllLevels, 5);
    connectEditorAction(ui->actionFoldLevel7, &ScintillaNext::foldAllLevels, 6);
    connectEditorAction(ui->actionFoldLevel8, &ScintillaNext::foldAllLevels, 7);
    connectEditorAction(ui->actionFoldLevel9, &ScintillaNext::foldAllLevels, 8);

    connectEditorAction(ui->actionUnfoldLevel1, &ScintillaNext::unFoldAllLevels, 0);
    connectEditorAction(ui->actionUnfoldLevel2, &ScintillaNext::unFoldAllLevels, 1);
    connectEditorAction(ui->actionUnfoldLevel3, &ScintillaNext::unFoldAllLevels, 2);
    connectEditorAction(ui->actionUnfoldLevel4, &ScintillaNext::unFoldAllLevels, 3);
    connectEditorAction(ui->actionUnfoldLevel5, &ScintillaNext::unFoldAllLevels, 4);
    connectEditorAction(ui->actionUnfoldLevel6, &ScintillaNext::unFoldAllLevels, 5);
    connectEditorAction(ui->actionUnfoldLevel7, &ScintillaNext::unFoldAllLevels, 6);
    connectEditorAction(ui->actionUnfoldLevel8, &ScintillaNext::unFoldAllLevels, 7);
    connectEditorAction(ui->actionUnfoldLevel9, &ScintillaNext::unFoldAllLevels, 8);

    languageActionGroup = new QActionGroup(this);
    languageActionGroup->setExclusive(true);

    connect(ui->actionPreferences, &QAction::triggered, this, [this, app] {
        PreferencesDialog *pd = findChild<PreferencesDialog *>(QString(), Qt::FindDirectChildrenOnly);

        if (pd == Q_NULLPTR) {
            pd = new PreferencesDialog(app->getSettings(), this);
            connect(pd, &PreferencesDialog::shortcutsChanged, this, &MainWindow::applyCustomShortcuts);
        }

        pd->setCurrentTab(0);
        pd->show();
        pd->raise();
        pd->activateWindow();
    });

    auto *actionCustomizeShortcuts = new QAction(tr("Shortcut &Mapper / Customize Shortcuts..."), this);
    actionCustomizeShortcuts->setObjectName(QStringLiteral("actionCustomizeShortcuts"));
    actionCustomizeShortcuts->setIcon(QIcon(QStringLiteral(":/icons/list_with_icons.svg")));
    connect(actionCustomizeShortcuts, &QAction::triggered, this, &MainWindow::onCustomizeShortcutsTriggered);
    addAction(actionCustomizeShortcuts);

    // The macro manager has already loaded any saved macros, so it might have some already
    ui->actionRunMacroMultipleTimes->setEnabled(!macroManager.availableMacros().empty());
    ui->actionEditMacros->setEnabled(!macroManager.availableMacros().empty());

    connect(ui->actionMacroRecording, &QAction::triggered, this, [this](bool b) {
        if (b) {
            macroManager.startRecording(currentEditor());
        } else {
            macroManager.stopRecording();
        }
    });

    connect(&macroManager, &MacroManager::recordingStarted, this, [this] {
        ui->actionMacroRecording->setText(tr("Stop Recording"));

        // A macro is being recorded so disable some macro options
        ui->actionPlayback->setEnabled(false);
        ui->actionRunMacroMultipleTimes->setEnabled(false);
        ui->actionSaveCurrentRecordedMacro->setEnabled(false);
    });

    connect(&macroManager, &MacroManager::recordingStopped, this, [this] {
        ui->actionMacroRecording->setText(tr("Start Recording"));

        // Only enable these if the macro manager recorded a valid macro
        ui->actionPlayback->setEnabled(macroManager.hasCurrentUnsavedMacro());
        ui->actionSaveCurrentRecordedMacro->setEnabled(macroManager.hasCurrentUnsavedMacro());

        // The macro manager might have other macros
        ui->actionRunMacroMultipleTimes->setEnabled(!macroManager.availableMacros().empty() ||
                                                    macroManager.hasCurrentUnsavedMacro());
    });

    connect(ui->actionPlayback, &QAction::triggered, this,
            [this] { macroManager.replayCurrentMacro(currentEditor()); });

    const auto rebuildMacroShortcutActions = [this] {
        const auto existingActions = findChildren<QAction *>(QString(), Qt::FindDirectChildrenOnly);
        for (QAction *act : existingActions) {
            if (act->property("snp_macro_shortcut").toBool()) {
                removeAction(act);
                act->deleteLater();
            }
        }
        for (const Macro *m : macroManager.availableMacros()) {
            if (m == Q_NULLPTR) {
                continue;
            }
            const QKeySequence seq = macroManager.macroShortcut(m->getName());
            if (seq.isEmpty()) {
                continue;
            }
            auto *act = new QAction(m->getName(), this);
            act->setProperty("snp_macro_shortcut", true);
            act->setShortcut(seq);
            act->setShortcutContext(Qt::WindowShortcut);
            connect(act, &QAction::triggered, this, [this, m] {
                if (ScintillaNext *ed = currentEditor()) {
                    m->replay(ed);
                }
            });
            addAction(act);
        }
    };
    rebuildMacroShortcutActions();

    connect(ui->actionSaveCurrentRecordedMacro, &QAction::triggered, this, [this, rebuildMacroShortcutActions] {
        MacroSaveDialog macroSaveDialog(this);

        macroSaveDialog.show();
        macroSaveDialog.raise();
        macroSaveDialog.activateWindow();

        while (macroSaveDialog.exec() == QDialog::Accepted) {
            const QString macroName = macroSaveDialog.getName().trimmed();
            if (macroName.isEmpty()) {
                continue;
            }
            if (macroManager.hasMacroNamed(macroName)) {
                ModernMessageBox::warning(
                    this, tr("Duplicate Macro Name"),
                    tr("A macro named '%1' already exists. Please choose a different name.").arg(macroName));
                continue;
            }

            // We have at least 1 saved macro at this point
            ui->actionEditMacros->setEnabled(true);

            // The macro has been saved so disable save option
            ui->actionSaveCurrentRecordedMacro->setEnabled(false);

            macroManager.saveCurrentMacro(macroName);

            if (!macroSaveDialog.getShortcut().isEmpty()) {
                macroManager.setMacroShortcut(macroName, macroSaveDialog.getShortcut());
            }
            rebuildMacroShortcutActions();
            break;
        }
    });

    connect(ui->actionRunMacroMultipleTimes, &QAction::triggered, this, [this] {
        MacroRunDialog *macroRunDialog = findChild<MacroRunDialog *>(QString(), Qt::FindDirectChildrenOnly);

        if (macroRunDialog == Q_NULLPTR) {
            macroRunDialog = new MacroRunDialog(this, &macroManager);

            connect(macroRunDialog, &MacroRunDialog::executeBatch, this,
                    [this](const Macro *macro, int times, int scope) {
                        if (scope == 1) {
                            for (auto *ed : editors()) {
                                executeMacroOnEditor(macro, ed, times);
                            }
                        } else {
                            executeMacroOnEditor(macro, currentEditor(), times);
                        }
                    });
        }

        macroRunDialog->show();
        macroRunDialog->raise();
        macroRunDialog->activateWindow();
    });

    connect(ui->actionEditMacros, &QAction::triggered, this, [this, rebuildMacroShortcutActions] {
        MacroEditorDialog med(this, &macroManager);

        med.show();
        med.raise();
        med.activateWindow();

        med.exec();

        ui->actionEditMacros->setEnabled(!macroManager.availableMacros().empty());
        rebuildMacroShortcutActions();
    });

    connect(ui->menuMacro, &QMenu::aboutToShow, this, [this] {
        // NOTE: its unfortunate that this has to be hard coded, but there's no way
        // to easily determine what should or shouldn't be there
        while (ui->menuMacro->actions().size() > 6) {
            delete ui->menuMacro->actions().takeLast();  // NOSONAR(cpp:S5025)
        }

        for (const Macro *m : macroManager.availableMacros()) {
            if (m == Q_NULLPTR) {
                continue;
            }
            const QKeySequence seq = macroManager.macroShortcut(m->getName());
            // Display shortcut hint without registering a duplicate window-level QAction shortcut.
            const QString label = seq.isEmpty() ? m->getName()
                                                : QStringLiteral("%1\t%2").arg(
                                                      m->getName(), seq.toString(QKeySequence::NativeText));
            ui->menuMacro->addAction(label, [this, m] {
                if (ScintillaNext *ed = currentEditor()) {
                    m->replay(ed);
                }
            });
        }
        ensureMenuIconsVisible(ui->menuMacro);
    });

    ui->actionAboutQt->setIcon(QPixmap(QLatin1String(":/qt-project.org/qmessagebox/images/qtlogo-64.png")));
    connect(ui->actionAboutQt, &QAction::triggered, &QApplication::aboutQt);
    connect(ui->actionToggleHexBinaryView, &QAction::toggled, this, &MainWindow::onToggleHexBinaryView);

    // Keyboard Shortcuts & Accessibility Guide
    actionAccessibilityHelp = new QAction(tr("&Keyboard Shortcuts && Accessibility..."), this);
#ifdef Q_OS_MACOS
    actionAccessibilityHelp->setShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F1));
#else
    actionAccessibilityHelp->setShortcut(QKeySequence(Qt::Key_F1));
#endif
    connect(actionAccessibilityHelp, &QAction::triggered, this,
            [this] { AccessibilityManager::openAccessibilityHelp(this); });
    ui->menuHelp->insertAction(ui->actionAboutSparkNotePad, actionAccessibilityHelp);

    // User & Developer Documentation
    auto *actionUserGuide = new QAction(tr("SparkNotePad &User Guide"), this);
#ifdef Q_OS_MACOS
    actionUserGuide->setShortcut(QKeySequence(Qt::Key_F1));
#else
    actionUserGuide->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_F1));
#endif
    connect(actionUserGuide, &QAction::triggered, this, &MainWindow::onUserGuideTriggered);
    ui->menuHelp->insertAction(ui->actionAboutSparkNotePad, actionUserGuide);

    auto *actionDeveloperGuide = new QAction(tr("SparkNotePad &Developer Guide"), this);
    actionDeveloperGuide->setShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F12));
    connect(actionDeveloperGuide, &QAction::triggered, this, &MainWindow::onDeveloperGuideTriggered);
    ui->menuHelp->insertAction(ui->actionAboutSparkNotePad, actionDeveloperGuide);

    // Docnote & Changelog submenu
    connect(ui->actionDocnote, &QAction::triggered, this, &MainWindow::onDocnoteTriggered);
    connect(ui->actionChangelog, &QAction::triggered, this, &MainWindow::onChangelogTriggered);
    ui->menuHelp->insertMenu(ui->actionAboutSparkNotePad, ui->menuDocnoteAndChangelog);

    ui->actionAboutSparkNotePad->setShortcut(QKeySequence::HelpContents);
    connect(ui->actionAboutSparkNotePad, &QAction::triggered, this, [this] {
        AboutDialog dlg(this);
        dlg.exec();
    });

    connect(ui->actionPerformanceDiagnostics, &QAction::triggered, this, [this] {
        PerformanceDiagnosticsDialog dlg(this, currentEditor());
        dlg.exec();
    });

    connect(ui->actionDebugInfo, &QAction::triggered, this,
            [this, app] { ModernMessageBox::information(this, tr("Debug Info"), app->debugInfo().join('\n')); });

    tabsQuickActionsBar = new TabsQuickActionsBar(ui->menuBar);  // NOSONAR(cpp:S5025)
    ui->menuBar->setCornerWidget(tabsQuickActionsBar, Qt::TopRightCorner);
    connect(tabsQuickActionsBar, &TabsQuickActionsBar::createNewTabClicked, this, &MainWindow::newFile);
    connect(tabsQuickActionsBar, &TabsQuickActionsBar::closeCurrentTabClicked, this, &MainWindow::closeCurrentFile);
    connect(tabsQuickActionsBar, &TabsQuickActionsBar::tabsMenuAboutToShow, this, [this](QMenu *editorsMenu) {
        const auto editorsList = editors();

        editorsMenu->clear();

        for (const auto *editor : editorsList) {
            const auto *const iconPath = editor->isSavedToDisk() ? ":/icons/saved.svg" : ":/icons/unsaved.svg";
            auto *const action = editorsMenu->addAction(QIcon(iconPath), editor->getName());

            if (editor->isActiveWindow()) {
                auto font = action->font();
                font.setBold(true);
                action->setFont(font);
            }

            connect(action, &QAction::triggered, this, [this, editor] { switchToEditor(editor); });
        }
        ensureMenuIconsVisible(editorsMenu);
    });

    connect(ui->actionShowInExplorer, &QAction::triggered, this, &MainWindow::onRevealInFileManagerTriggered);
    connect(ui->actionOpenTerminalHere, &QAction::triggered, this, &MainWindow::onOpenTerminalHereTriggered);

    auto *editorInspectorDock = new EditorInspectorDock(this);
    editorInspectorDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, editorInspectorDock);

    languageInspectorDock = new LanguageInspectorDock(this);
    languageInspectorDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, languageInspectorDock);
    auto *toggleLanguageInspectorAction = languageInspectorDock->toggleViewAction();
    toggleLanguageInspectorAction->setText(tr("Language Inspector"));
    toggleLanguageInspectorAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_I));

    auto *luaConsoleDock = new LuaConsoleDock(app->getLuaState(), this);
    luaConsoleDock->hide();
    addDockWidget(Qt::BottomDockWidgetArea, luaConsoleDock);

    auto *debugLogDock = new DebugLogDock(this);
    debugLogDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, debugLogDock);

    ui->menuHelp->insertActions(ui->menuHelp->actions().at(0),
                                {luaConsoleDock->toggleViewAction(), languageInspectorDock->toggleViewAction(),
                                 editorInspectorDock->toggleViewAction(), debugLogDock->toggleViewAction()});

    fileBrowserDock = new FileBrowserDock(this);
    fileBrowserDock->hide();
    addDockWidget(Qt::LeftDockWidgetArea, fileBrowserDock);
    auto *toggleFileBrowserAction = fileBrowserDock->toggleViewAction();
    toggleFileBrowserAction->setText(tr("File Browser"));
    toggleFileBrowserAction->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_O));
    connect(fileBrowserDock, &FileBrowserDock::fileOpenRequested, this, &MainWindow::openFile);

    auto *fawDock = new FolderAsWorkspaceDock(this);
    fawDock->hide();
    addDockWidget(Qt::LeftDockWidgetArea, fawDock);
    connect(fawDock, &FolderAsWorkspaceDock::fileDoubleClicked, this, &MainWindow::openFile);

    auto *fileListDock = new FileListDock(this);
    fileListDock->hide();
    addDockWidget(Qt::LeftDockWidgetArea, fileListDock);

    functionListDock = new FunctionListDock(this);
    functionListDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, functionListDock);
    auto *toggleFunctionListAction = functionListDock->toggleViewAction();
    toggleFunctionListAction->setText(tr("Function List"));
    toggleFunctionListAction->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_F));

    // Expose primary dock panels directly in View menu (matching standard Notepad layouts)
    ui->menuView->addSeparator();
    ui->menuView->addAction(toggleFileBrowserAction);
    ui->menuView->addAction(fawDock->toggleViewAction());
    ui->menuView->addAction(fileListDock->toggleViewAction());
    ui->menuView->addAction(toggleFunctionListAction);
    ui->menuView->addAction(clipboardHistoryDock->toggleViewAction());
    ui->menuView->addAction(characterInfoDock->toggleViewAction());
    ui->menuView->addAction(documentMinimapDock->toggleViewAction());

    connect(app->getSettings(), &ApplicationSettings::showMenuBarChanged, this, [this](bool showMenuBar) {
        // Don't 'hide' it, else the actions won't be enabled
        ui->menuBar->setMaximumHeight(showMenuBar ? QWIDGETSIZE_MAX : 0);
    });
    connect(app->getSettings(), &ApplicationSettings::showToolBarChanged, ui->mainToolBar, &QToolBar::setVisible);
    connect(app->getSettings(), &ApplicationSettings::showStatusBarChanged, ui->statusBar, &QStatusBar::setVisible);
    connect(ui->statusBar, &EditorInfoStatusBar::customContextMenuRequestedForEOLLabel, this,
            [this](const QPoint &pos) { ui->menuEOLConversion->popup(pos); });

    // It seems restoreState() does not affect the status bar so set it manually
    ui->statusBar->setVisible(app->getSettings()->showStatusBar());

    // Register active window with MacServicesHandler
    MacServicesHandler::instance()->setActiveWindow(this);

    setupLanguageMenu();
    setupRunMenu();
    setupWindowMenu();
    setupThemeMenu();
    ScreenDisplayManager::instance().registerMainWindow(this);
    AccessibilityManager::instance()->setupAccessibility(this);

    ThemeManager::instance()->applyTheme(this);
    connect(ThemeManager::instance(), &ThemeManager::themeChanged, this, [this](bool isDark) {
        if (ToolbarIconManager::instance()->isDarkMode() != isDark) {
            ToolbarIconManager::instance()->setDarkMode(isDark);
            ToolbarIconManager::instance()->applyToWindow(this, ui->mainToolBar);
        }
    });

    restoreSettings();

    initUpdateCheck();

    // Background Autosave & Crash Recovery (10s interval, 0600 permissions)
    connect(AutosaveRecoveryManager::instance(), &AutosaveRecoveryManager::triggerAutosave, this, [this] {
        for (auto *ed : editors()) {
            if (!ed) {
                continue;
            }
            if (ed->canSaveToDisk()) {
                const QString text = QString::fromUtf8(ed->getText());
                if (!text.isEmpty()) {
                    QString draftKey;
                    if (!ed->isFile()) {
                        draftKey = ed->qtProperty("recoveryId").toString();
                        if (draftKey.isEmpty()) {
                            draftKey = QUuid::createUuid().toString(QUuid::WithoutBraces);
                            ed->setQtProperty("recoveryId", draftKey);
                        }
                    }
                    AutosaveRecoveryManager::instance()->saveSnapshot(ed->isFile() ? ed->getFilePath() : QString(),
                                                                      ed->getName(), text,
                                                                      static_cast<qint64>(ed->currentPos()), draftKey);
                }
            } else if (ed->isFile()) {
                AutosaveRecoveryManager::instance()->removeSnapshot(ed->getFilePath());
            }
        }
    });
    AutosaveRecoveryManager::instance()->start();

    // Check for crash recovery snapshots on startup
    QTimer::singleShot(250, this, &MainWindow::checkCrashRecoverySnapshots);

    ensureMenuIconsVisible(this);
    connect(ToolbarIconManager::instance(), &ToolbarIconManager::packChanged, this,
            [this](const QString &) { ensureMenuIconsVisible(this); });

    // Local Read-Only MCP Server (opt-in OFF by default in Security settings)
    localMcpServer = new LocalMcpServer(this);
    localMcpServer->setTabProviders(
        [app]() {
            QList<McpTabSnapshot> snapshots;
            if (!app || !app->getEditorManager()) {
                return snapshots;
            }
            for (const auto &ed : app->getEditorManager()->getEditors()) {
                if (!ed) {
                    continue;
                }
                snapshots.append({ed->getName(), ed->isFile() ? ed->getFilePath() : QString(), ed->isSavedToDisk(),
                                  static_cast<qint64>(ed->lineCount()), static_cast<qint64>(ed->length())});
            }
            return snapshots;
        },
        [this]() {
            ScintillaNext *ed = currentEditor();
            return ed ? ed->getText() : QByteArray();
        });

    const auto syncMcpServerState = [this, app]() {
        if (!localMcpServer || !app || !app->getSettings()) {
            return;
        }
        if (!app->getSettings()->mcpServerEnabled()) {
            localMcpServer->stop();
            return;
        }
        const auto configuredPort = static_cast<quint16>(std::clamp(app->getSettings()->mcpServerPort(), 0, 65535));
        if (localMcpServer->isRunning() && configuredPort != 0 && localMcpServer->port() != configuredPort) {
            localMcpServer->stop();
        }
        if (!localMcpServer->isRunning()) {
            localMcpServer->start(configuredPort);
        }
    };

    connect(app->getSettings(), &ApplicationSettings::mcpServerEnabledChanged, this,
            [syncMcpServerState](bool) { syncMcpServerState(); });
    connect(app->getSettings(), &ApplicationSettings::mcpServerPortChanged, this,
            [syncMcpServerState](int) { syncMcpServerState(); });
    syncMcpServerState();
}

MainWindow::~MainWindow() {
    delete ui;  // NOSONAR(cpp:S5025)
}

void MainWindow::applyCustomShortcuts() const {
    ApplicationSettings *settings = app->getSettings();
    settings->beginGroup("Shortcuts");

    const QList<QAction *> allActions = findChildren<QAction *>();

    for (const QString &actionName : settings->childKeys()) {
        QAction *action = findActionByName(this, actionName, allActions);
        if (action) {
            const QList<QKeySequence> shortcuts = parseShortcutSequences(settings->value(actionName));
            if (!shortcuts.isEmpty()) {
                action->setShortcuts(shortcuts);
            }
        }
    }

    settings->endGroup();
}

void MainWindow::setupLanguageMenu() {
    qInfo(Q_FUNC_INFO);

    QStringList language_names = app->getLanguages();

    int i = 0;
    while (i < language_names.size()) {
        QList<QAction *> actions;
        int j = i;

        // Get all consecutive names that start with the same letter
        // NOTE: this loop always runs once since i == j the first time
        while (j < language_names.size() && language_names[i][0].toUpper() == language_names[j][0].toUpper()) {
            const QString &key = language_names[j];
            auto *action = new QAction(key);  // NOSONAR(cpp:S5025)
            action->setCheckable(true);
            action->setData(key);
            connect(action, &QAction::triggered, this, &MainWindow::languageMenuTriggered);
            languageActionGroup->addAction(action);
            actions.append(action);

            ++j;
        }

        if (actions.size() == 1) {
            ui->menuLanguage->addActions(actions);
        } else {
            // Create a sub menu with the actions
            auto *compactMenu = new QMenu(actions[0]->text().at(0).toUpper());  // NOSONAR(cpp:S5025)
            compactMenu->addActions(actions);
            ui->menuLanguage->addMenu(compactMenu);
        }
        i = j;
    }

    ui->menuLanguage->addSeparator();
    if (languageInspectorDock) {
        ui->menuLanguage->addAction(languageInspectorDock->toggleViewAction());
    }
}

ScintillaNext *MainWindow::currentEditor() const {
    if (!dockedEditor) {
        return nullptr;
    }
    return dockedEditor->getCurrentEditor();
}

int MainWindow::editorCount() const {
    if (!dockedEditor) {
        return 0;
    }
    return dockedEditor->count();
}

QVector<ScintillaNext *> MainWindow::editors() const {
    if (!dockedEditor) {
        return {};
    }
    return dockedEditor->editors();
}

void MainWindow::newFile() const {
    qInfo(Q_FUNC_INFO);

    // NOTE: in theory need to check all editors in the editorManager to future proof this.
    // If there is another window it would need to check those too to see if New X exists. The editor
    // manager would encompass all editors

    int count = 1;
    forever {
        QString newFileName = tr("New %1").arg(count);
        const auto eds = editors();
        if (const bool canUseName = !std::ranges::any_of(
                eds, [&](const ScintillaNext *ed) { return !ed->isFile() && ed->getName() == newFileName; });
            canUseName) {
            ScintillaNext *editor = app->getEditorManager()->createEditor(newFileName);
            editor->grabFocus();
            break;
        }

        count++;
    }
}

// One unedited, new blank document
ScintillaNext *MainWindow::getInitialEditor() const {
    if (editorCount() == 1) {
        ScintillaNext *editor = currentEditor();

        // If the editor:
        //   is a temporary file
        //   is a 'real' file (or a 'missing' file)
        //   can undo any actions
        //   can redo any actions
        // Then do not treat it as an 'initial editor' that can be transparently closed for the user
        if (editor->isTemporary() || editor->isFile() || editor->canUndo() || editor->canRedo()) {
            return Q_NULLPTR;
        }

        return editor;
    }

    return Q_NULLPTR;
}

ScintillaNext *MainWindow::openOrDecryptFile(const QString &filePath) {
    const QFileInfo fileInfo(filePath);
    if (!fileInfo.isFile()) {
        if (const QString prompt = tr("<b>%1</b> does not exist. Do you want to create it?").arg(filePath);
            ModernMessageBox::question(this, tr("Create File"), prompt)) {
            return app->getEditorManager()->createEditorFromFile(filePath, true);
        }
        app->getRecentFilesListManager()->removeFile(filePath);
        return nullptr;
    }

    if (!CryptoManager::isEncryptedFile(filePath)) {
        return app->getEditorManager()->createEditorFromFile(filePath);
    }

    DecryptDialog dlg(this, fileInfo.fileName());
    while (dlg.exec() == QDialog::Accepted) {
        const QString pass = dlg.passphrase();
        QFile encFile(filePath);
        if (!encFile.open(QIODevice::ReadOnly)) {
            dlg.setErrorMessage(tr("Cannot open file: %1").arg(encFile.errorString()));
            continue;
        }
        const QByteArray cipherData = encFile.readAll();
        encFile.close();

        const CryptoManager::CryptoResult decRes = CryptoManager::decrypt(cipherData, pass);
        if (!decRes.success) {
            dlg.setErrorMessage(decRes.errorMessage);
            continue;
        }

        if (ScintillaNext *editor = app->getEditorManager()->createEditorFromFile(filePath); editor != nullptr) {
            editor->clearAll();
            editor->setUndoCollection(false);
            editor->appendText(decRes.data.size(), decRes.data.constData());
            editor->setUndoCollection(true);
            editor->setSavePoint();
            editor->QObject::setProperty("IsEncrypted", true);
            editor->QObject::setProperty("EncryptionPassword", pass);
            ui->statusBar->showMessage(tr("Unlocked encrypted file \"%1\" (AES-256)").arg(fileInfo.fileName()), 4000);
            return editor;
        }
        break;
    }

    app->getRecentFilesListManager()->removeFile(filePath);
    return nullptr;
}

void MainWindow::openFileList(const QStringList &fileNames) {  // NOSONAR(cpp:S3776)
    qInfo(Q_FUNC_INFO);

    if (fileNames.isEmpty()) {
        return;
    }

    QList<ScintillaNext *> openedEditors;
    ScintillaNext *initialEditor = getInitialEditor();

    for (const QString &filePath : fileNames) {
        qInfo("%s", qUtf8Printable(filePath));

        // Search currently open editors to see if it is already open
        ScintillaNext *editor = app->getEditorManager()->getEditorByFilePath(filePath);

        if (!editor) {
            editor = openOrDecryptFile(filePath);
        }

        if (editor) {
            openedEditors.append(editor);
        }
    }

    // If any were successful
    if (!openedEditors.empty()) {
        dockedEditor->switchToEditor(openedEditors.last());

        if (initialEditor) {
            initialEditor->close();
        }
    }
}

bool MainWindow::checkEditorsBeforeClose(const QVector<ScintillaNext *> &editorList) {
    QVector<ScintillaNext *> unsaved;
    for (auto *e : editorList) {
        if (e && !e->isSavedToDisk()) {
            unsaved.append(e);
        }
    }

    if (unsaved.isEmpty()) {
        return true;
    }

    // Focus the user's attention on the first unsaved file
    dockedEditor->switchToEditor(unsaved.first());

    // Single point of interaction
    const UserSaveAction action = promptForSave(unsaved);
    using enum UserSaveAction;

    switch (action) {
        case DiscardAll:
            return true;
        case SaveAll:
            return saveAllEditors(unsaved);
        case Cancel:
        default:
            return false;
    }
}

void MainWindow::openFileDialog() {
    const QString filter = app->getFileDialogFilter();

    QStringList fileNames =
        FileDialogHelpers::getOpenFileNames(this, QString(), defaultDirectoryManager->getDefaultDirectory(), filter);

    if (!fileNames.empty()) {
        emit fileDialogAccepted(fileNames.last());
    }

    openFileList(fileNames);
}

void MainWindow::openFile(const QString &filePath) {
    openFileList(QStringList() << filePath);
}

void MainWindow::openFolderAsWorkspaceDialog() {
    const QString dir =
        QFileDialog::getExistingDirectory(this, tr("Open Folder as Workspace"),
                                          defaultDirectoryManager->getDefaultDirectory(), QFileDialog::ShowDirsOnly);

    setFolderAsWorkspacePath(dir);
}

void MainWindow::setFolderAsWorkspacePath(const QString &dir) const {
    if (!dir.isEmpty()) {
        FolderAsWorkspaceDock *fawDock = findChild<FolderAsWorkspaceDock *>();
        fawDock->setRootPath(dir);
        fawDock->setVisible(true);
    }
}

void MainWindow::reloadFile() {
    auto *editor = currentEditor();

    if (!editor->isFile() && !editor->isSavedToDisk()) {
        return;
    }

    const QString filePath = editor->getFilePath();
    if (ModernMessageBox::question(
            this, tr("Reload File"),
            tr("Are you sure you want to reload <b>%1</b>? Any unsaved changes will be lost.").arg(filePath))) {
        editor->QObject::setProperty("LogTimestampApplied", false);
        editor->reload();
        if (LogAutoTimestamp::isAutoLogEnabled() && LogAutoTimestamp::checkAndApplyLogTimestamp(editor)) {
            ui->statusBar->showMessage(tr(".LOG auto-timestamp appended to log file"), 3000);
        }
    }
}

void MainWindow::closeCurrentFile() {
    closeFile(currentEditor());
}

void MainWindow::reopenClosedTab() {
    const auto closed = ClosedTabsManager::instance()->popClosedTab();
    if (!closed.has_value()) {
        return;
    }

    if (closed->isUntitled) {
        newFile();
        ScintillaNext *ed = currentEditor();
        if (ed) {
            ed->setText(closed->untitledContent.toUtf8().constData());
            ed->gotoPos(closed->cursorPosition);
            ed->setFirstVisibleLine(closed->firstVisibleLine);
        }
    } else if (!closed->filePath.isEmpty()) {
        openFile(closed->filePath);
        ScintillaNext *ed = currentEditor();
        if (ed) {
            ed->gotoPos(closed->cursorPosition);
            ed->setFirstVisibleLine(closed->firstVisibleLine);
            if (closed->tabColor.isValid()) {
                ed->setQtProperty("tabColor", closed->tabColor);
                dockedEditor->setEditorTabColor(ed, closed->tabColor);
            }
        }
    }
}

void MainWindow::switchCorrespondingFile() {
    const ScintillaNext *const editor = currentEditor();
    if (!editor || editor->getFilePath().isEmpty()) {
        ui->statusBar->showMessage(tr("No saved file to switch"), 3000);
        return;
    }

    const QString currentPath = editor->getFilePath();
    const QString targetPath = CorrespondingFileSwitcher::findCorrespondingPath(currentPath);

    if (targetPath.isEmpty()) {
        ui->statusBar->showMessage(tr("No corresponding file found for: %1").arg(QFileInfo(currentPath).fileName()),
                                   3000);
        return;
    }

    const ScintillaNext *const existing = app->getEditorManager()->getEditorByFilePath(targetPath);
    if (existing) {
        dockedEditor->switchToEditor(existing);
        ui->statusBar->showMessage(tr("Switched to %1").arg(QFileInfo(targetPath).fileName()), 3000);
    } else {
        openFile(targetPath);
        ui->statusBar->showMessage(tr("Opened %1").arg(QFileInfo(targetPath).fileName()), 3000);
    }
}

void MainWindow::closeFile(ScintillaNext *editor) {
    if (!editor) {
        return;
    }

    const QPointer<ScintillaNext> pEditor(editor);

    // Early out. If we aren't exiting on last tab closed, and it exists, there's no point in continuing
    if (!app->getSettings()->exitOnLastTabClosed() && getInitialEditor() != Q_NULLPTR) {
        return;
    }

    if (!checkEditorsBeforeClose({editor})) {
        return;
    }

    if (pEditor.isNull()) {
        return;
    }

    // Record closed tab for Cmd+Shift+T reopening
    ClosedTabInfo closedInfo;
    closedInfo.filePath = pEditor->getFilePath();
    closedInfo.cursorPosition = static_cast<qint64>(pEditor->currentPos());
    closedInfo.firstVisibleLine = static_cast<qint64>(pEditor->firstVisibleLine());
    closedInfo.tabColor = pEditor->qtProperty("tabColor").value<QColor>();
    closedInfo.encoding = pEditor->qtProperty("encoding").toString();
    closedInfo.eolMode = static_cast<int>(pEditor->eOLMode());
    closedInfo.timestamp = QDateTime::currentSecsSinceEpoch();
    if (closedInfo.filePath.isEmpty()) {
        closedInfo.isUntitled = true;
        closedInfo.untitledName = pEditor->getName();
        closedInfo.untitledContent = QString::fromUtf8(pEditor->getText());
    } else {
        closedInfo.isUntitled = false;
    }
    ClosedTabsManager::instance()->pushClosedTab(closedInfo);
    const QString recoveryKey = pEditor->qtProperty("recoveryId").toString();
    if (!recoveryKey.isEmpty()) {
        AutosaveRecoveryManager::instance()->removeSnapshot(recoveryKey);
    }
    AutosaveRecoveryManager::instance()->removeSnapshot(closedInfo.filePath.isEmpty() ? closedInfo.untitledName
                                                                                      : closedInfo.filePath);

    pEditor->close();

    // If the last document was closed, figure out what to do next
    if (editorCount() == 0) {
        if (app->getSettings()->exitOnLastTabClosed()) {
            close();
        } else {
            newFile();
        }
    }
}

void MainWindow::closeAllFiles() {
    if (!checkEditorsBeforeClose(editors())) {
        return;
    }

    // Ask the manager to close the editors the dockedEditor knows about
    for (ScintillaNext *editor : editors()) {
        editor->close();
    }

    newFile();
}

void MainWindow::closeAllExceptActive() {
    auto *e = currentEditor();
    auto editor_list = editors();

    editor_list.removeOne(e);

    if (checkEditorsBeforeClose(editor_list)) {
        for (ScintillaNext *editor : editor_list) {
            editor->close();
        }
    }
}

void MainWindow::closeAllToLeft() {
    const ads::CDockAreaWidget *dockArea = dockedEditor->currentDockArea();
    if (!dockArea) {
        return;
    }
    const int index = dockArea->currentIndex();
    QVector<ScintillaNext *> targetEditors;

    for (int i = 0; i < index; ++i) {
        if (dockArea->dockWidget(i) && dockArea->dockWidget(i)->widget()) {
            auto *editor = qobject_cast<ScintillaNext *>(dockArea->dockWidget(i)->widget());
            if (editor) {
                targetEditors.append(editor);
            }
        }
    }

    if (checkEditorsBeforeClose(targetEditors)) {
        for (ScintillaNext *editor : targetEditors) {
            editor->close();
        }
    }
}

void MainWindow::closeAllToRight() {
    const ads::CDockAreaWidget *dockArea = dockedEditor->currentDockArea();
    if (!dockArea) {
        return;
    }
    const int index = dockArea->currentIndex();
    const int total = dockArea->dockWidgetsCount();
    QVector<ScintillaNext *> targetEditors;

    for (int i = index + 1; i < total; ++i) {
        if (dockArea->dockWidget(i) && dockArea->dockWidget(i)->widget()) {
            auto *editor = qobject_cast<ScintillaNext *>(dockArea->dockWidget(i)->widget());
            if (editor) {
                targetEditors.append(editor);
            }
        }
    }

    if (checkEditorsBeforeClose(targetEditors)) {
        for (ScintillaNext *editor : targetEditors) {
            editor->close();
        }
    }
}

bool MainWindow::saveCurrentFile() {
    return saveFile(currentEditor());
}

bool MainWindow::saveFile(ScintillaNext *editor) {
    if (editor->isSavedToDisk()) {
        return true;
    }

    if (!editor->isFile()) {
        // Switch to the editor and show the saveas dialog
        dockedEditor->switchToEditor(editor);
        return saveCurrentFileAsDialog();
    }

    if (editor->QObject::property("IsEncrypted").toBool()) {
        QString pass = editor->QObject::property("EncryptionPassword").toString();
        if (pass.isEmpty()) {
            EncryptDialog dlg(this);
            if (dlg.exec() != QDialog::Accepted) {
                return false;
            }
            pass = dlg.passphrase();
            editor->QObject::setProperty("EncryptionPassword", pass);
        }

        const QByteArray rawText = editor->getText();
        const CryptoManager::CryptoResult encRes = CryptoManager::encrypt(rawText, pass);
        if (!encRes.success) {
            ModernMessageBox::critical(this, tr("Encryption Failed"),
                                       tr("Could not encrypt document: %1").arg(encRes.errorMessage));
            return false;
        }

        const QString path = editor->getFilePath();
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly)) {
            showSaveErrorMessage(editor, file.error());
            return false;
        }
        if (file.write(encRes.data) == -1) {
            showSaveErrorMessage(editor, file.error());
            return false;
        }
        file.close();

        editor->setSavePoint();
        ui->statusBar->showMessage(tr("Saved \"%1\" encrypted (AES-256)").arg(editor->getName()), 4000);
        return true;
    }

    const bool preserve = app->getSettings()->preserveFileTime();
    QDateTime origTime;
    if (preserve) {
        origTime = FileTimeUtils::getFileModificationTime(editor->getFilePath());
    }

    const QFileDevice::FileError error = editor->save(preserve);
    if (error == QFileDevice::NoError) {
        if (const QString recId = editor->qtProperty("recoveryId").toString(); !recId.isEmpty()) {
            AutosaveRecoveryManager::instance()->removeSnapshot(recId);
        }
        AutosaveRecoveryManager::instance()->removeSnapshot(editor->getFilePath());
        if (preserve) {
            ui->statusBar->showMessage(
                tr("Saved \"%1\" with original modification time preserved (%2)")
                    .arg(editor->getName(), origTime.isValid() ? origTime.toString(Qt::ISODate) : tr("unchanged")),
                4000);
        }
        return true;
    }
    showSaveErrorMessage(editor, error);
    return false;
}

bool MainWindow::saveCurrentFileWithOriginalTime() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        return false;
    }

    if (!editor->isFile()) {
        dockedEditor->switchToEditor(editor);
        return saveCurrentFileAsDialog();
    }

    if (editor->isSavedToDisk()) {
        ui->statusBar->showMessage(tr("File \"%1\" has no unsaved changes").arg(editor->getName()), 3000);
        return true;
    }

    const QDateTime origTime = FileTimeUtils::getFileModificationTime(editor->getFilePath());
    const QFileDevice::FileError error = editor->save(/*preserveTimestamp=*/true);
    if (error == QFileDevice::NoError) {
        ui->statusBar->showMessage(
            tr("Saved \"%1\" with original modification time preserved (%2)")
                .arg(editor->getName(), origTime.isValid() ? origTime.toString(Qt::ISODate) : tr("unchanged")),
            4000);
        return true;
    }
    showSaveErrorMessage(editor, error);
    return false;
}

void MainWindow::updateCurrentFileTime() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }

    if (!editor->isFile()) {
        ui->statusBar->showMessage(tr("Cannot update file time: document has not been saved to disk yet"), 4000);
        return;
    }

    const FileTimeUtils::FileTimeResult res = FileTimeUtils::touchEditorFile(editor);
    if (res.success) {
        ui->statusBar->showMessage(
            tr("Updated file timestamp for \"%1\" to %2").arg(editor->getName(), res.newTime.toString(Qt::ISODate)),
            4000);
    } else {
        ui->statusBar->showMessage(tr("Failed to update file time: %1").arg(res.errorMessage), 5000);
    }
}

void MainWindow::togglePreserveFileTime(bool checked) {
    app->getSettings()->setPreserveFileTime(checked);
    ui->statusBar->showMessage(
        checked ? tr("Preserve File Time on Save: Enabled") : tr("Preserve File Time on Save: Disabled"), 3000);
}

void MainWindow::upperCaseSelection() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }
    const auto res = CaseConverter::upperCase(editor);
    if (res.success) {
        ui->statusBar->showMessage(res.message, 3000);
    } else {
        ui->statusBar->showMessage(res.errorMessage, 4000);
    }
}

void MainWindow::lowerCaseSelection() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }
    const auto res = CaseConverter::lowerCase(editor);
    if (res.success) {
        ui->statusBar->showMessage(res.message, 3000);
    } else {
        ui->statusBar->showMessage(res.errorMessage, 4000);
    }
}

void MainWindow::invertCaseSelection() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }
    const auto res = CaseConverter::invertCase(editor);
    if (res.success) {
        ui->statusBar->showMessage(res.message, 3000);
    } else {
        ui->statusBar->showMessage(res.errorMessage, 4000);
    }
}

void MainWindow::titleCaseSelection() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }
    const auto res = CaseConverter::titleCase(editor);
    if (res.success) {
        ui->statusBar->showMessage(res.message, 3000);
    } else {
        ui->statusBar->showMessage(res.errorMessage, 4000);
    }
}

void MainWindow::sentenceCaseSelection() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }
    const auto res = CaseConverter::sentenceCase(editor);
    if (res.success) {
        ui->statusBar->showMessage(res.message, 3000);
    } else {
        ui->statusBar->showMessage(res.errorMessage, 4000);
    }
}

bool MainWindow::saveCurrentFileAsDialog() {
    const QString filter = app->getFileDialogFilter();
    ScintillaNext *editor = currentEditor();

    QString selectedFilter = app->getFileDialogFilterForLanguage(editor->languageName);
    const QString fileName = FileDialogHelpers::getSaveFileName(
        this, QString(), defaultDirectoryManager->getDefaultDirectory(), filter, &selectedFilter);

    if (fileName.isEmpty()) {
        return false;
    }

    emit fileDialogAccepted(fileName);

    // Note: distinguish between the above case (i.e. the user cancels the dialog) and a failure
    // calling editor->saveAs() as it might fail.

    return saveFileAs(editor, fileName);
}

bool MainWindow::saveCurrentFileAs(const QString &fileName) {
    return saveFileAs(currentEditor(), fileName);
}

bool MainWindow::saveFileAs(ScintillaNext *editor, const QString &fileName) {
    qInfo("saveFileAs(%s)", qUtf8Printable(fileName));

    if (editor->QObject::property("IsEncrypted").toBool()) {
        QString pass = editor->QObject::property("EncryptionPassword").toString();
        if (pass.isEmpty()) {
            EncryptDialog dlg(this);
            if (dlg.exec() != QDialog::Accepted) {
                return false;
            }
            pass = dlg.passphrase();
            editor->QObject::setProperty("EncryptionPassword", pass);
        }

        const QByteArray rawText = editor->getText();
        const CryptoManager::CryptoResult encRes = CryptoManager::encrypt(rawText, pass);
        if (!encRes.success) {
            ModernMessageBox::critical(this, tr("Encryption Failed"),
                                       tr("Could not encrypt document: %1").arg(encRes.errorMessage));
            return false;
        }

        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly)) {
            showSaveErrorMessage(editor, file.error());
            return false;
        }
        if (file.write(encRes.data) == -1) {
            showSaveErrorMessage(editor, file.error());
            return false;
        }
        file.close();

        editor->setFileInfo(fileName);
        editor->setSavePoint();
        ui->statusBar->showMessage(tr("Saved \"%1\" encrypted (AES-256)").arg(editor->getName()), 4000);
        return true;
    }

    const QFileDevice::FileError error = editor->saveAs(fileName);

    if (error == QFileDevice::NoError) {
        return true;
    }
    showSaveErrorMessage(editor, error);
    return false;
}

bool MainWindow::saveCopyAsDialog() {
    const QString filter = app->getFileDialogFilter();
    const QString languageName = currentEditor()->languageName;

    QString selectedFilter = app->getFileDialogFilterForLanguage(languageName);
    const QString fileName = FileDialogHelpers::getSaveFileName(
        this, tr("Save a Copy As"), defaultDirectoryManager->getDefaultDirectory(), filter, &selectedFilter);

    if (fileName.isEmpty()) {
        return false;
    }

    emit fileDialogAccepted(fileName);

    return saveCopyAs(fileName);
}

bool MainWindow::saveCopyAs(const QString &fileName) {
    const auto *editor = currentEditor();
    if (!editor) {
        return false;
    }

    const QFileDevice::FileError error = editor->saveCopyAs(fileName);

    if (error == QFileDevice::NoError) {
        return true;
    }

    showSaveErrorMessage(editor, error);
    return false;
}

bool MainWindow::saveAll() {
    if (const ApplicationSettings settings; settings.confirmSaveAll()) {
        const auto unsavedCount = std::ranges::count_if(editors(), [](const auto *ed) { return ed && ed->modify(); });
        if (unsavedCount > 0) {
            const auto res = QMessageBox::question(
                this, tr("Save All Confirmation"),
                tr("Are you sure you want to save all %1 modified document(s)?").arg(unsavedCount),
                QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
            if (res != QMessageBox::Yes) {
                return false;
            }
        }
    }
    return saveAllEditors(editors());
}

bool MainWindow::saveAllEditors(const QVector<ScintillaNext *> &editorList) {
    return std::ranges::all_of(editorList, [this](ScintillaNext *editor) { return saveFile(editor); });
}

void MainWindow::exportAsFormat(Converter *converter, const QString &filter) {
    const QString fileName =
        FileDialogHelpers::getSaveFileName(this, tr("Export As"), QString(), filter + ";;All files (*)");

    if (fileName.isEmpty()) {
        return;
    }

    QFile f(fileName);

    if (f.open(QIODevice::WriteOnly)) {
        QTextStream s(&f);
        converter->convert(s);
        f.close();
    }
}

void MainWindow::exportHtmlDocument() {
    ScintillaNext *const editor = currentEditor();
    if (!editor) {
        return;
    }
    const QString filePath = editor->getFilePath();
    const bool isMd = filePath.endsWith(QStringLiteral(".md"), Qt::CaseInsensitive) ||
                      filePath.endsWith(QStringLiteral(".markdown"), Qt::CaseInsensitive);
    if (isMd) {
        QString defaultName = editor->getName();
        if (const auto dot = static_cast<int>(defaultName.lastIndexOf('.')); dot > 0) {
            defaultName = defaultName.left(dot);
        }
        defaultName += QStringLiteral(".html");

        ExportOptionsDialog dlg(ExportOptionsDialog::TargetFormat::Html, defaultName, this);
        if (dlg.exec() != QDialog::Accepted) {
            return;
        }

        const QString savePath = QFileDialog::getSaveFileName(this, tr("Export HTML Document"), defaultName,
                                                              tr("HTML files (*.html);;All Files (*)"));
        if (savePath.isEmpty()) {
            return;
        }

        const QString rawContent = QString::fromUtf8(editor->getText());
        if (DocumentExportManager::exportMarkdownToHtml(rawContent, savePath, dlg.options())) {
            ui->statusBar->showMessage(tr("Successfully exported HTML to %1").arg(savePath), 4000);
        } else {
            ui->statusBar->showMessage(tr("Failed to export HTML"), 4000);
        }
    } else {
        HtmlConverter html(editor);
        exportAsFormat(&html, QStringLiteral("HTML files (*.html)"));
    }
}

template <typename TransformFn>
void MainWindow::applyEditorTextTransform(TransformFn &&fn, const QString &label) const {
    ScintillaNext *const editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }
    const bool hasSelection = (editor->selectionStart() != editor->selectionEnd());
    const QString original = hasSelection
                                 ? QString::fromUtf8(editor->get_text_range(static_cast<int>(editor->selectionStart()),
                                                                            static_cast<int>(editor->selectionEnd())))
                                 : QString::fromUtf8(editor->getText());
    QString err;
    const QString transformed = fn(original, &err);
    if (!err.isEmpty()) {
        ui->statusBar->showMessage(err, 4000);
        return;
    }
    editor->beginUndoAction();
    if (hasSelection) {
        editor->replaceSel(transformed.toUtf8().constData());
    } else {
        editor->selectAll();
        editor->replaceSel(transformed.toUtf8().constData());
    }
    editor->endUndoAction();
    ui->statusBar->showMessage(tr("%1 applied").arg(label), 3000);
}

void MainWindow::checkCrashRecoverySnapshots() {
    const auto recoverable = AutosaveRecoveryManager::instance()->recoverableSnapshots();
    if (recoverable.isEmpty()) {
        return;
    }

    CrashRecoveryDialog dlg(recoverable, this);
    if (dlg.exec() != QDialog::Accepted) {
        return;
    }

    if (dlg.discardRequested()) {
        AutosaveRecoveryManager::instance()->clearSnapshots();
        return;
    }

    for (const auto &snap : dlg.selectedSnapshots()) {
        if (snap.isUntitled) {
            newFile();
        } else {
            openFile(snap.originalPath);
        }
        if (ScintillaNext *ed = currentEditor()) {
            ed->setText(snap.content.toUtf8().constData());
            ed->gotoPos(snap.cursorPosition);
        }
    }
    AutosaveRecoveryManager::instance()->clearSnapshots();
}

void MainWindow::copyAsFormat(Converter *converter, const QString &mimeType) {
    const ScintillaNext *editor = currentEditor();
    if (!editor) {
        return;
    }

    QByteArray buffer;
    QTextStream stream(&buffer);

    const int startPos = editor->selectionEmpty() ? 0 : static_cast<int>(editor->selectionStart());
    const int endPos =
        editor->selectionEmpty() ? static_cast<int>(editor->length()) : static_cast<int>(editor->selectionEnd());

    converter->convertRange(stream, startPos, endPos);
    stream.flush();

    auto *mimeData = new QMimeData();  // NOSONAR(cpp:S5025)
    mimeData->setData(mimeType, buffer);

    if (mimeType.contains(QLatin1String("rtf"), Qt::CaseInsensitive) || mimeType == QLatin1String("Rich Text Format")) {
        mimeData->setData(QStringLiteral("text/rtf"), buffer);
        mimeData->setData(QStringLiteral("application/rtf"), buffer);
        mimeData->setData(QStringLiteral("public.rtf"), buffer);
        mimeData->setData(QStringLiteral("Rich Text Format"), buffer);
    } else if (mimeType == QLatin1String("text/html")) {
        mimeData->setHtml(QString::fromUtf8(buffer));
    }

    // Always provide plain text fallback
    const QString plainText = QString::fromUtf8(editor->get_text_range(startPos, endPos));
    mimeData->setText(plainText);

    QApplication::clipboard()->setMimeData(mimeData);

    const QString formatName =
        (mimeType.contains(QLatin1String("rtf"), Qt::CaseInsensitive) || mimeType == QLatin1String("Rich Text Format"))
            ? tr("RTF")
            : tr("HTML");
    ui->statusBar->showMessage(tr("Copied syntax-colored %1 to clipboard (%2)")
                                   .arg(formatName)
                                   .arg(editor->selectionEmpty() ? tr("entire document") : tr("selection")),
                               3000);
}

void MainWindow::renameFile() {
    ScintillaNext *editor = currentEditor();

    if (editor->isFile()) {
        const QString filter = app->getFileDialogFilter();
        QString selectedFilter = app->getFileDialogFilterForLanguage(editor->languageName);
        const QString fileName =
            FileDialogHelpers::getSaveFileName(this, tr("Rename"), editor->getFilePath(), filter, &selectedFilter);

        if (fileName.isEmpty()) {
            return;
        }

        emit fileDialogAccepted(fileName);

        // Note: The new fileName might be to one of the existing editors.

        (void)editor->rename(fileName);
    } else {
        bool ok;
        const QString text =
            QInputDialog::getText(this, tr("Rename"), tr("Name:"), QLineEdit::Normal, editor->getName(), &ok);

        if (ok && !text.isEmpty()) {
            editor->setName(text);
        }
    }
}

void MainWindow::moveCurrentFileToTrash() {
    const ScintillaNext *editor = currentEditor();

    moveFileToTrash(editor);
}

void MainWindow::moveFileToTrash(const ScintillaNext *editor) {
    Q_ASSERT(editor->isFile());

    const QString filePath = editor->getFilePath();
    if (ModernMessageBox::question(this, tr("Delete File"),
                                   tr("Are you sure you want to move <b>%1</b> to the trash?").arg(filePath))) {
        if (editor->moveToTrash()) {
            closeCurrentFile();

            // Since the file no longer exists, specifically remove it from the recent files list
            app->getRecentFilesListManager()->removeFile(editor->getFilePath());
        } else {
            ModernMessageBox::warning(this, tr("Error Deleting File"),
                                      tr("Something went wrong deleting <b>%1</b>?").arg(filePath));
        }
    }
}

void MainWindow::print() {
    QPrintPreviewDialog printDialog(this, Qt::Window);
    const EditorPrintPreviewRenderer renderer(currentEditor());

    connect(&printDialog, &QPrintPreviewDialog::paintRequested, &renderer, &EditorPrintPreviewRenderer::render);

    // Note: load/save the page layout that was used and reload it next time

    printDialog.printer()->setPageMargins(QMarginsF(.5, .5, .5, .5), QPageLayout::Inch);

    connect(&printDialog, &QPrintPreviewDialog::accepted, this,
            [&printDialog] { qInfo() << printDialog.printer()->pageLayout(); });

    printDialog.exec();
}

void MainWindow::convertEOLs(int eolMode) {
    ScintillaNext *editor = currentEditor();

    // Note: does convertEOLs trigger SCN_MODIFIED notifications? If so can these be turned off to increase performance?
    editor->convertEOLs(eolMode);
    editor->setEOLMode(eolMode);

    updateEOLBasedUi(editor);

    // There's no simple Scintilla notification that the EOL mode has changed
    // So tell the status bar to refresh its info
    ui->statusBar->refresh(editor);
}

void MainWindow::showFindReplaceDialog(int index) {
    ScintillaNext *editor = currentEditor();
    FindReplaceDialog *frd = findChild<FindReplaceDialog *>(QString(), Qt::FindDirectChildrenOnly);

    if (frd == Q_NULLPTR) {
        frd = new FindReplaceDialog(determineSearchResultsHandler(), this);
    } else {
        frd->setSearchResultsHandler(determineSearchResultsHandler());
    }

    // Note: if dockedEditor::editorActivated() is fired, FindReplaceDialog editor pointer should be refreshed

    // Get any selected text
    if (const auto range = editor->getContextText(); range.cpMin != range.cpMax) {
        editor->goToRange(range);
        const auto text = editor->get_text_range(static_cast<int>(range.cpMin), static_cast<int>(range.cpMax));
        frd->setFindString(QString::fromUtf8(text));
    }

    frd->setTab(index);
    if (index == FindReplaceDialog::FIND_IN_FILES_TAB) {
        QString defaultDir;
        if (editor && editor->isFile()) {
            defaultDir = editor->getPath();
        } else if (defaultDirectoryManager != nullptr) {
            defaultDir = defaultDirectoryManager->getDefaultDirectory();
        }
        frd->setSearchDirectory(defaultDir);
    }
    frd->show();
    frd->raise();
    frd->activateWindow();
}

void MainWindow::updateFileStatusBasedUi(const ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    const bool isFile = editor->isFile();
    QString fileName;

    if (isFile) {
        fileName = editor->getFilePath();
    } else {
        fileName = editor->getName();
    }

    QString title = QStringLiteral("[*]%1 - SparkNotePad").arg(fileName);
    if (app->isRunningAsAdmin()) {
        title += QStringLiteral(" - [%1]").arg(tr("Administrator"));
    }
    setWindowTitle(title);
    setWindowFilePath(isFile ? editor->getFilePath() : QString());

    ui->actionReload->setEnabled(isFile);
    ui->actionMoveToTrash->setEnabled(isFile);
    ui->actionCopyFullPath->setEnabled(isFile);
    ui->actionCopyFileDirectory->setEnabled(isFile);
    ui->actionShowInExplorer->setEnabled(isFile);
    ui->actionOpenTerminalHere->setEnabled(isFile);
    ui->actionUpdateFileTime->setEnabled(isFile);
}

bool MainWindow::isAnyUnsaved() const {
    const auto eds = editors();
    return std::ranges::any_of(eds, [](const ScintillaNext *editor) { return editor && !editor->isSavedToDisk(); });
}

void MainWindow::updateEOLBasedUi(const ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    switch (editor->eOLMode()) {
        case SC_EOL_CR:
            ui->actionMacintosh->setChecked(true);
            break;
        case SC_EOL_CRLF:
            ui->actionWindows->setChecked(true);
            break;
        case SC_EOL_LF:
            ui->actionUnix->setChecked(true);
            break;
        default:
            break;
    }
}

void MainWindow::updateSaveStatusBasedUi(const ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    const bool isDirty = editor && !editor->isSavedToDisk();

    setWindowModified(isDirty);

    ui->actionSave->setEnabled(isDirty);
    ui->actionSaveWithOriginalTime->setEnabled(isDirty);
    ui->actionSaveAll->setEnabled(isDirty || isAnyUnsaved());
    ui->actionUpdateFileTime->setEnabled(editor && editor->isFile());

    if (editorCount() == 1) {
        const bool ableToClose = editor && (editor->isFile() || isDirty);
        ui->actionClose->setEnabled(ableToClose);
        ui->actionCloseAll->setEnabled(ableToClose);
    } else {
        ui->actionClose->setEnabled(true);
        ui->actionCloseAll->setEnabled(true);
    }
}

void MainWindow::updateEditorPositionBasedUi() {
    const auto *dockArea = dockedEditor->currentDockArea();
    if (!dockArea) {
        ui->actionCloseAllToLeft->setEnabled(false);
        ui->actionCloseAllToRight->setEnabled(false);
        ui->actionCloseAllExceptActive->setEnabled(false);
        return;
    }

    const int index = dockArea->currentIndex();
    const int total = dockArea->dockWidgetsCount();

    ui->actionCloseAllToLeft->setEnabled(index > 0);
    ui->actionCloseAllToRight->setEnabled(index < (total - 1));
    ui->actionCloseAllExceptActive->setEnabled(editorCount() > 1);
}

void MainWindow::updateLanguageBasedUi(const ScintillaNext *editor) const {
    qInfo(Q_FUNC_INFO);

    const QString language_name = editor->languageName;
    const auto actions = languageActionGroup->actions();

    if (const auto it = std::ranges::find_if(
            actions, [&](const QAction *action) { return action->data().toString() == language_name; });
        it != actions.end()) {
        (*it)->setChecked(true);
        return;
    }

    for (QAction *action : actions) {
        if (action->isChecked()) {
            action->setChecked(false);
        }
    }
}

void MainWindow::updateGui(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    if (!editor) {
        if (markdownSafePreviewDock && markdownSafePreviewDock->isVisible() &&
            markdownSafePreviewDock->isAutoShowEnabled()) {
            markdownSafePreviewDock->hide();
        }
        return;
    }

    updateFileStatusBasedUi(editor);
    updateSaveStatusBasedUi(editor);
    updateEOLBasedUi(editor);
    updateEditorPositionBasedUi();
    updateSelectionBasedUi(editor);
    updateContentBasedUi(editor);
    updateLanguageBasedUi(editor);

    if (!markdownSafePreviewDock) {
        return;
    }

    if (!markdownSafePreviewDock->isAutoShowEnabled()) {
        if (markdownSafePreviewDock->isVisible()) {
            markdownSafePreviewDock->setActiveEditor(editor);
        }
        return;
    }

    if (isMarkdown(editor)) {
        if (!markdownSafePreviewDock->isVisible()) {
            markdownSafePreviewDock->show();
        }
        markdownSafePreviewDock->setActiveEditor(editor);
    } else if (markdownSafePreviewDock->isVisible()) {
        markdownSafePreviewDock->hide();
    }
}

bool MainWindow::isMarkdown(const ScintillaNext *editor) {
    if (!editor) {
        return false;
    }
    if (const QString target = editor->isFile() ? editor->getFileInfo().filePath() : editor->getName();
        MarkdownPreviewEnhancer::isMarkdownPath(target)) {
        return true;
    }
    return editor->languageName.contains(QStringLiteral("markdown"), Qt::CaseInsensitive);
}

void MainWindow::updateDocumentBasedUi(Scintilla::Update updated) {
    using enum Scintilla::Update;
    ScintillaNext *editor = qobject_cast<ScintillaNext *>(sender());

    // Note: what if this is triggered by an editor that is not the active editor?

    if (Scintilla::FlagSet(updated, Text)) {
        updateSelectionBasedUi(editor);
    }

    if (Scintilla::FlagSet(updated, Text) || Scintilla::FlagSet(updated, Selection)) {
        updateContentBasedUi(editor);
    }
}

void MainWindow::updateSelectionBasedUi(ScintillaNext *editor) {
    ui->actionUndo->setEnabled(editor->canUndo());
    ui->actionRedo->setEnabled(editor->canRedo());
}

void MainWindow::updateContentBasedUi(ScintillaNext *editor) {
    const bool hasAnySelections = !editor->selectionEmpty();

    ui->actionPaste->setEnabled(editor->canPaste());
    ui->actionPasteAndMatchStyle->setEnabled(editor->canPaste());

    const bool canConvert = (editor != nullptr && !editor->readOnly() && editor->textLength() > 0);
    ui->actionLowerCase->setEnabled(canConvert);
    ui->actionUpperCase->setEnabled(canConvert);
    ui->actionInvertCase->setEnabled(canConvert);
    ui->actionTitleCase->setEnabled(canConvert);
    ui->actionSentenceCase->setEnabled(canConvert);

    ui->actionBase64Encode->setEnabled(editor != nullptr);
    ui->actionBase64Decode->setEnabled(editor != nullptr);
    ui->actionConvertToHex->setEnabled(editor != nullptr);
    ui->actionConvertToDec->setEnabled(editor != nullptr);
    ui->actionConvertToBin->setEnabled(editor != nullptr);
    ui->actionConvertToOct->setEnabled(editor != nullptr);

    const bool canInsert = (editor != nullptr && !editor->readOnly());
    ui->actionInsertDateTimeShort->setEnabled(canInsert);
    ui->actionInsertDateTimeLong->setEnabled(canInsert);
    ui->actionInsertTimestampIso->setEnabled(canInsert);
    ui->actionInsertTimestampUnix->setEnabled(canInsert);
    ui->actionInsertDateOnly->setEnabled(canInsert);
    ui->actionInsertTimeOnly->setEnabled(canInsert);
    ui->actionInsertGuidHyphens->setEnabled(canInsert);
    ui->actionInsertGuidBraces->setEnabled(canInsert);
    ui->actionInsertGuidCompact->setEnabled(canInsert);
    ui->actionColorPreview->setEnabled(canInsert);
    ui->actionFormatAuto->setEnabled(canInsert);
    ui->actionMinifyAuto->setEnabled(canInsert);
    ui->actionFormatJson->setEnabled(canInsert);
    ui->actionMinifyJson->setEnabled(canInsert);
    ui->actionFormatJson5->setEnabled(canInsert);
    ui->actionMinifyJson5->setEnabled(canInsert);
    ui->actionFormatCss->setEnabled(canInsert);
    ui->actionMinifyCss->setEnabled(canInsert);
    ui->actionFormatJs->setEnabled(canInsert);
    ui->actionMinifyJs->setEnabled(canInsert);
    ui->actionEvaluateMathAppend->setEnabled(canInsert);
    ui->actionEvaluateMathReplace->setEnabled(canInsert);
    ui->actionCopyAsRtf->setEnabled(editor != nullptr);
    ui->actionCopyAsHtml->setEnabled(editor != nullptr);
    ui->actionURLEncode->setEnabled(hasAnySelections);
    ui->actionURLDecode->setEnabled(hasAnySelections);

    const bool hasEditor = (editor != nullptr);
    const bool isFocused = hasEditor && focusedView && focusedView->isFocused(editor);
    ui->actionToggleFocusedView->setEnabled(hasEditor);
    ui->actionToggleFocusedView->setChecked(isFocused);
    ui->actionFocusedViewFilterDialog->setEnabled(hasEditor);
    ui->actionFocusedViewBookmarks->setEnabled(hasEditor);
    ui->actionFocusedViewClear->setEnabled(isFocused);
    ui->actionCustomizeStatusBarFields->setEnabled(true);
    ui->actionInsertLogHeader->setEnabled(canInsert);
    ui->actionAppendLogTimestamp->setEnabled(canInsert);
    ui->actionToggleAutoLogTimestamp->setEnabled(true);
}

void MainWindow::detectLanguage(ScintillaNext *editor) const {
    qInfo(Q_FUNC_INFO);

    if (!editor->isFile()) {
        // Default to the user's preferred language if it is not a file.
        QString language_name = app->getSettings()->defaultLanguage();

        if (!app->getLanguages().contains(language_name)) {
            qWarning("Unexpected DefaultLanguage: %s", qUtf8Printable(language_name));
            language_name = QStringLiteral("Text");
        }

        setLanguage(editor, language_name);
        return;
    }

    const QString language_name = app->detectLanguage(editor);
    setLanguage(editor, language_name);
}

void MainWindow::activateEditor(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    checkFileForModification(editor);
    if (editor) {
        const auto curIdx = static_cast<int>(editors().indexOf(editor));
        const int total = editorCount();
        AccessibilityManager::instance()->announceDocumentState(editor, curIdx, total);
    }

    updateGui(editor);
    updateTailMonitoringUi(editor);

    if (editor && ClipboardMonitor::instance()->isMonitoring()) {
        ClipboardMonitor::instance()->setTargetEditor(editor);
    }

    if (editor && LogAutoTimestamp::isAutoLogEnabled() && !editor->QObject::property("LogTimestampApplied").toBool() &&
        LogAutoTimestamp::checkAndApplyLogTimestamp(editor)) {
        ui->statusBar->showMessage(tr(".LOG auto-timestamp appended to log file"), 3000);
    }

    if (editor && characterInfoDock && characterInfoDock->isVisible()) {
        characterInfoDock->updateFromEditor(editor);
    }
    if (editor && documentMinimapDock && documentMinimapDock->isVisible()) {
        documentMinimapDock->syncWithEditor(editor);
    }
    if (editor) {
        connect(
            editor, &ScintillaNext::updateUi, this,
            [this, editor] {
                if (characterInfoDock && characterInfoDock->isVisible()) {
                    characterInfoDock->updateFromEditor(editor);
                }
            },
            Qt::UniqueConnection);
    }

    emit editorActivated(editor);
}

void MainWindow::applyStyleSheet() {
    qInfo(Q_FUNC_INFO);

    QString sheet = ThemeManager::instance()->getThemeStyleSheet();

    // If there is a "custom.css" file where the ini is located, load it as a style sheet addition
    const QString directoryPath = QFileInfo(app->getSettings()->fileName()).absolutePath();
    if (const QString fullPath = QDir(directoryPath).filePath("custom.css"); QFile::exists(fullPath)) {
        QFile custom(fullPath);
        qInfo() << "Loading stylesheet:" << custom.fileName();

        if (custom.open(QFile::ReadOnly)) {
            sheet += custom.readAll();
            custom.close();
        }
    }

    setStyleSheet(sheet);
    if (qApp) {
        qApp->setStyleSheet(sheet);
    }
    ensureMenuIconsVisible(this);
}

void MainWindow::setLanguage(ScintillaNext *editor, const QString &languageName) const {
    qInfo(Q_FUNC_INFO);
    qInfo("Language Name: %s", qUtf8Printable(languageName));

    app->setEditorLanguage(editor, languageName);
}

void MainWindow::bringWindowToForeground() {
    qInfo(Q_FUNC_INFO);

    // There doesn't seem to be a cross platform way to force the window to the foreground

#ifdef Q_OS_WIN
    HWND hWnd = reinterpret_cast<HWND>(effectiveWinId());

    if (hWnd) {
        // I have no idea what this does, but it seems to work on Windows
        // References:
        // https://stackoverflow.com/questions/916259/win32-bring-a-window-to-top
        // https://github.com/notepad-plus-plus/notepad-plus-plus/blob/ebe7648ee1a5a560d4fc65297cbdcf08055e56e3/PowerEditor/src/winmain.cpp#L596

        HWND hCurWnd = GetForegroundWindow();
        DWORD threadId = GetCurrentThreadId();
        DWORD procId = GetWindowThreadProcessId(hCurWnd, NULL);

        int sw = 0;
        if (IsZoomed(hWnd)) {
            sw = SW_MAXIMIZE;
        } else if (IsIconic(hWnd)) {
            sw = SW_RESTORE;
        }

        if (sw != 0) {
            ShowWindow(hWnd, sw);
        }

        AttachThreadInput(procId, threadId, TRUE);
        SetForegroundWindow(hWnd);
        SetFocus(hWnd);
        AttachThreadInput(procId, threadId, FALSE);
    }
#elif defined(Q_OS_MACOS)
    MacServicesHandler::activateApplication();
    setWindowState((windowState() & ~Qt::WindowMinimized) | Qt::WindowActive);
    raise();
    activateWindow();
#else
    setWindowState((windowState() & ~Qt::WindowMinimized) | Qt::WindowActive);
    raise();
    activateWindow();
#endif
}

bool MainWindow::checkFileForModification(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    if (!editor || TailMonitoringManager::instance()->isMonitoring(editor)) {
        return false;
    }

    const auto state = editor->checkFileForStateChange();
    if (state == ScintillaNext::FileStateChange::NoChange) {
        return false;
    }
    if (state == ScintillaNext::FileStateChange::Modified) {
        qInfo("ScintillaNext::Modified");
        const QString filePath = editor->getFilePath();
        if (ModernMessageBox::question(
                this, tr("Reload File"),
                tr("<b>%1</b> has been modified by another program. Do you want to reload it?").arg(filePath))) {
            editor->reload();
        } else {
            editor->omitModifications();
        }
    } else if (state == ScintillaNext::FileStateChange::Deleted) {
        qInfo("ScintillaNext::Deleted");
    } else if (state == ScintillaNext::FileStateChange::Restored) {
        qInfo("ScintillaNext::Restored");
    }

    return true;
}

void MainWindow::showSaveErrorMessage(const ScintillaNext *editor, QFileDevice::FileError error) {
    const QString name = editor->isFile() ? editor->getFilePath() : editor->getName();

    // Map error code to human-readable string
    QString errorString;
    switch (error) {
        case QFileDevice::ReadError:
            errorString = tr("Read error");
            break;
        case QFileDevice::WriteError:
            errorString = tr("Write error");
            break;
        case QFileDevice::FatalError:
            errorString = tr("Fatal error");
            break;
        case QFileDevice::ResourceError:
            errorString = tr("Resource error");
            break;
        case QFileDevice::OpenError:
            errorString = tr("Open error");
            break;
        case QFileDevice::AbortError:
            errorString = tr("Abort error");
            break;
        case QFileDevice::TimeOutError:
            errorString = tr("Timeout error");
            break;
        case QFileDevice::UnspecifiedError:
            errorString = tr("Unspecified error");
            break;
        case QFileDevice::RemoveError:
            errorString = tr("Remove error");
            break;
        case QFileDevice::RenameError:
            errorString = tr("Rename error");
            break;
        case QFileDevice::PositionError:
            errorString = tr("Position error");
            break;
        case QFileDevice::ResizeError:
            errorString = tr("Resize error");
            break;
        case QFileDevice::PermissionsError:
            errorString = tr("Permissions error");
            break;
        case QFileDevice::CopyError:
            errorString = tr("Copy error");
            break;
        default:
            errorString = tr("Unknown error (%1)").arg(static_cast<int>(error));
            break;
    }

    ModernMessageBox::warning(this, tr("Error Saving File"),
                              tr("An error occurred when saving <b>%1</b><br><br>Error: %2").arg(name, errorString));
}

void MainWindow::showEditorZoomLevelIndicator() const {
    const QString msg = tr("Zoom: %1%").arg((zoomLevel * 10) + 100);
    if (statusBar()) {
        statusBar()->showMessage(msg, 2000);
    }
}

MainWindow::UserSaveAction MainWindow::promptForSave(const QVector<ScintillaNext *> &editorList) {
    using enum UserSaveAction;
    const ModernMessageBox::ActionChoice choice = ModernMessageBox::promptForSave(this, editorList);
    if (choice == ModernMessageBox::ActionChoice::SaveOrAccept) {
        return SaveAll;
    }
    if (choice == ModernMessageBox::ActionChoice::Discard) {
        return DiscardAll;
    }
    return Cancel;
}

void MainWindow::newWindow() {
#ifdef Q_OS_MACOS
    if (QDir dir(QCoreApplication::applicationFilePath()); dir.cdUp() && dir.cdUp() && dir.cdUp()) {
        const QString bundlePath = dir.absolutePath();
        if (bundlePath.endsWith(QStringLiteral(".app"), Qt::CaseInsensitive)) {
            QProcess::startDetached(QStringLiteral("/usr/bin/open"),
                                    QStringList() << QStringLiteral("-n") << bundlePath << QStringLiteral("--args")
                                                  << QStringLiteral("--multi-instance"));
            return;
        }
    }
#endif
    QProcess::startDetached(QCoreApplication::applicationFilePath(), QStringList()
                                                                         << QStringLiteral("--multi-instance"));
}

void MainWindow::exportPdf() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        return;
    }

    QString defaultName = editor->getName();
    if (defaultName.isEmpty()) {
        defaultName = tr("Untitled");
    }
    if (!defaultName.endsWith(QStringLiteral(".pdf"), Qt::CaseInsensitive)) {
        if (const auto dot = static_cast<int>(defaultName.lastIndexOf('.')); dot > 0) {
            defaultName = defaultName.left(dot);
        }
        defaultName += QStringLiteral(".pdf");
    }

    ExportOptionsDialog dlg(ExportOptionsDialog::TargetFormat::Pdf, defaultName, this);
    if (dlg.exec() != QDialog::Accepted) {
        return;
    }

    const QString savePath = QFileDialog::getSaveFileName(this, tr("Export to PDF"), defaultName,
                                                          tr("PDF Documents (*.pdf);;All Files (*)"));

    if (savePath.isEmpty()) {
        return;
    }

    const auto opt = dlg.options();
    if (const QString filePath = editor->getFilePath();
        filePath.endsWith(QStringLiteral(".md"), Qt::CaseInsensitive) ||
        filePath.endsWith(QStringLiteral(".markdown"), Qt::CaseInsensitive)) {
        const QString rawContent = QString::fromUtf8(editor->getText());
        if (DocumentExportManager::exportToPdf(rawContent, true, savePath, opt)) {
            FadingIndicator::showText(editor, tr("Exported to PDF: %1").arg(QFileInfo(savePath).fileName()));
            ui->statusBar->showMessage(tr("Successfully exported Markdown PDF to %1").arg(savePath), 4000);
            return;
        }
    }

    QPdfWriter pdfWriter(savePath);
    pdfWriter.setPageSize(QPageSize(opt.pageSize));
    pdfWriter.setPageOrientation(opt.orientation);
    pdfWriter.setPageMargins(opt.margins, QPageLayout::Millimeter);
    pdfWriter.setTitle(editor->getName());
    pdfWriter.setCreator(QStringLiteral("SparkNotePad v%1").arg(APP_VERSION));

    QPainter painter(&pdfWriter);
    if (!painter.isActive()) {
        ModernMessageBox::warning(this, tr("Export Failed"),
                                  tr("Could not initialize PDF renderer for:\n%1").arg(savePath));
        return;
    }

    QFont docFont(QStringLiteral("JetBrains Mono"), 10);
#ifdef Q_OS_MACOS
    docFont.setFamilies({QStringLiteral("SF Mono"), QStringLiteral("Menlo"), QStringLiteral("JetBrains Mono"),
                         QStringLiteral("Courier New")});
#elif defined(Q_OS_LINUX) || defined(Q_OS_FREEBSD)
    docFont.setFamilies({QStringLiteral("Inter"), QStringLiteral("DejaVu Sans Mono"), QStringLiteral("Liberation Mono"),
                         QStringLiteral("JetBrains Mono"), QStringLiteral("Monospace")});
#endif
    painter.setFont(docFont);
    const QFontMetrics fm(docFont);

    const int lineHeight = fm.lineSpacing();
    const QRect pageRect = pdfWriter.pageLayout().paintRectPixels(pdfWriter.resolution());

    QFont headerFont = painter.font();
    headerFont.setBold(true);
    headerFont.setPointSize(11);
    painter.setFont(headerFont);
    painter.setPen(QColor(100, 100, 100));
    painter.drawText(pageRect.left(), pageRect.top() + 20, tr("%1 — SparkNotePad").arg(editor->getName()));
    painter.drawLine(pageRect.left(), pageRect.top() + 28, pageRect.right(), pageRect.top() + 28);

    painter.setFont(docFont);
    painter.setPen(Qt::black);

    const int startY = pageRect.top() + 45;
    int yPos = startY;
    int pageNum = 1;

    const auto totalLines = static_cast<int>(editor->linesOnScreen() > 0 ? editor->lineCount() : 1);
    for (int i = 0; i < totalLines; ++i) {
        if (yPos + lineHeight > pageRect.bottom() - 30) {
            painter.setPen(QColor(128, 128, 128));
            painter.drawText(pageRect.right() - 80, pageRect.bottom() - 10, tr("Page %1").arg(pageNum));

            pdfWriter.newPage();
            pageNum++;

            painter.setFont(headerFont);
            painter.setPen(QColor(100, 100, 100));
            painter.drawText(pageRect.left(), pageRect.top() + 20, tr("%1 — SparkNotePad").arg(editor->getName()));
            painter.drawLine(pageRect.left(), pageRect.top() + 28, pageRect.right(), pageRect.top() + 28);

            painter.setFont(docFont);
            painter.setPen(Qt::black);
            yPos = startY;
        }

        QString lineText = QString::fromUtf8(editor->getLine(i));
        lineText.remove('\r');
        lineText.remove('\n');

        const QString lineNumStr = QString::number(i + 1).rightJustified(4, ' ') + "  ";
        painter.setPen(QColor(160, 160, 160));
        painter.drawText(pageRect.left(), yPos, lineNumStr);

        const int lineNumWidth = fm.horizontalAdvance(lineNumStr);
        painter.setPen(Qt::black);
        painter.drawText(pageRect.left() + lineNumWidth, yPos, lineText);

        yPos += lineHeight;
    }

    painter.setPen(QColor(128, 128, 128));
    painter.drawText(pageRect.right() - 80, pageRect.bottom() - 10, tr("Page %1").arg(pageNum));
    painter.end();

    FadingIndicator::showText(editor, tr("Exported to PDF: %1").arg(QFileInfo(savePath).fileName()));
}

void MainWindow::saveSettings() const {
    qInfo(Q_FUNC_INFO);

    ApplicationSettings *settings = app->getSettings();

    settings->setValue("MainWindow/geometry", saveGeometry());
    settings->setValue("MainWindow/windowState", saveState());
    settings->setValue("MainWindow/isFullScreen", isFullScreen());

    settings->setValue("Editor/ZoomLevel", zoomLevel);
}

void MainWindow::restoreSettings() {
    qInfo(Q_FUNC_INFO);

    const ApplicationSettings *settings = app->getSettings();

    zoomLevel = settings->value("Editor/ZoomLevel", 0).toInt();

    if (settings->contains("Gui/ToolBar")) {
        QStringList actionNames;
        actionNames = settings->value("Gui/ToolBar").toStringList();

        ui->mainToolBar->clear();

        ActionUtils::populateActionContainer(ui->mainToolBar, this, actionNames);
    }

    ToolbarIconManager::instance()->initialize(app->getSettings());
    ToolbarIconManager::instance()->setDarkMode(ThemeManager::instance()->isDarkActive());
    ToolbarIconManager::instance()->applyToWindow(this, ui->mainToolBar);
}

ISearchResultsHandler *MainWindow::determineSearchResultsHandler() {
    // Determine what will get the search results
    if (app->getSettings()->combineSearchResults()) {
        searchResults.reset(new SearchResultsCollector(findChild<SearchResultsDock *>()));
        return searchResults.data();
    }
    return findChild<SearchResultsDock *>();
}

void MainWindow::restoreWindowState() {
    const ApplicationSettings *settings = app->getSettings();

    restoreGeometry(settings->value("MainWindow/geometry").toByteArray());
    restoreState(settings->value("MainWindow/windowState").toByteArray());
    ScreenDisplayManager::instance().ensureWindowOnScreen(this);

    if (settings->value("MainWindow/isFullScreen", false).toBool()) {
        ui->actionFullScreen->setChecked(true);
        ui->actionFullScreen->trigger();
    }

    // Always hide the dock no matter how the application was closed
    SearchResultsDock *srDock = findChild<SearchResultsDock *>();
    srDock->hide();
}

void MainWindow::switchToEditor(const ScintillaNext *editor) const {
    dockedEditor->switchToEditor(editor);
}

void MainWindow::focusIn() {
    qInfo(Q_FUNC_INFO);

    if (const ScintillaNext *editor = currentEditor(); editor && checkFileForModification(currentEditor())) {
        updateGui(currentEditor());
    }
}

void MainWindow::addEditor(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    detectLanguage(editor);

    // These should only ever occur for the focused editor??
    // Note: look at editor inspector as an example to ensure updates are only coming from one editor.
    // Can save the connection objects and disconnected from them and only connect to the editor as it is activated.
    connect(editor, &ScintillaNext::savePointChanged, this, [this, editor] { updateSaveStatusBasedUi(editor); });
    connect(editor, &ScintillaNext::renamed, this, [this, editor] { detectLanguage(editor); });
    connect(editor, &ScintillaNext::renamed, this, [this, editor] { updateFileStatusBasedUi(editor); });
    connect(editor, &ScintillaNext::updateUi, this, &MainWindow::updateDocumentBasedUi);

    // Scintilla pastes the primary selection on middle-click. Suppress an
    // accidental wheel-button press while Shift is held for horizontal scrolling.
    editor->viewport()->installEventFilter(shiftMiddleClickBlocker);

    // Translate shift+vertical wheel to vertical
    editor->viewport()->installEventFilter(shiftWheelToHorizontalScrollFilter);

    // Watch for any zoom events (Ctrl+Scroll or pinch-to-zoom (Qt translates it as Ctrl+Scroll)) so that the event
    // can be handled before the ScintillaEditBase widget, so that it can be applied to all editors to keep zoom level
    // equal. NOTE: Need to install this on the scroll area's viewport, not on the editor widget itself...that was
    // painful to learn
    editor->viewport()->installEventFilter(zoomEventWatcher);

    editor->setZoom(zoomLevel);

    editor->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(editor, &ScintillaNext::customContextMenuRequested, this,
            [this, editor](const QPoint &pos) { showEditorContextMenu(editor, pos); });

    // The editor has been entirely configured at this point, so add it to the docked editor
    dockedEditor->addEditor(editor);
}

void MainWindow::showEditorContextMenu(ScintillaNext *editor, const QPoint &pos) {
    contextMenuPos = static_cast<int>(editor->positionFromPoint(pos.x(), pos.y()));

    // If the click landed outside the current selection, move the caret there
    // and clear the selection so caret-based actions use the clicked location.
    if (editor->selectionFromPoint(pos.x(), pos.y()) == -1) {
        editor->setEmptySelection(contextMenuPos);
    }

    const QStringList defaultActionNames = {"Undo",
                                            "Redo",
                                            "",
                                            "Cut",
                                            "Copy",
                                            "Paste",
                                            "PasteAndMatchStyle",
                                            "Delete",
                                            "",
                                            "SelectAll",
                                            "",
                                            "UpperCase",
                                            "LowerCase",
                                            "",
                                            "Find",
                                            "SearchGoogle",
                                            "",
                                            "Open",
                                            "Save",
                                            "",
                                            "ShowCharacterInfo"};

    QStringList actionNames = defaultActionNames;

    // If the entry exists in the settings, use that
    if (const auto *settings = app->getSettings(); settings->contains("Gui/EditorContextMenu")) {
        actionNames = settings->value("Gui/EditorContextMenu").toStringList();
        // Upgrade legacy context menu settings so Undo, Redo, Open, Save, Find, PasteAndMatchStyle, SearchGoogle,
        // UpperCase, LowerCase are present
        if (!actionNames.contains("Undo") || !actionNames.contains("Redo") || !actionNames.contains("Open") ||
            !actionNames.contains("Save") || !actionNames.contains("Find") ||
            !actionNames.contains("PasteAndMatchStyle") || !actionNames.contains("SearchGoogle") ||
            !actionNames.contains("UpperCase") || !actionNames.contains("LowerCase") ||
            actionNames.contains("Base64Encode") || actionNames.contains("URLEncode")) {
            actionNames = defaultActionNames;
        }
    }

    // Ensure there is always a separator ("") between SelectAll and UpperCase in actionNames
    const qsizetype idxSelectAll = actionNames.indexOf(QStringLiteral("SelectAll"));
    if (idxSelectAll >= 0 && (idxSelectAll + 1 >= actionNames.size() || !actionNames.at(idxSelectAll + 1).isEmpty())) {
        actionNames.insert(idxSelectAll + 1, QString());
    }

    // If the cursor is at a URL, prepend the actions
    if (const auto *urlFinder = editor->findChild<URLFinder *>(QString(), Qt::FindDirectChildrenOnly);
        urlFinder && urlFinder->isEnabled() && urlFinder->isURL(contextMenuPos)) {
        actionNames.prepend("");
        actionNames.prepend("CopyURL");
        actionNames.prepend("OpenURL");
    }

    auto *menu = buildMenu(actionNames);

    // Prepend native spell-check suggestions when right-clicking a flagged word
    if (auto *spellDec = editor->findChild<SpellCheckDecorator *>(QString(), Qt::FindDirectChildrenOnly); spellDec) {
        QString misspelledWord;
        sptr_t wordStart = -1;
        sptr_t wordEnd = -1;
        if (spellDec->misspelledWordAt(contextMenuPos, &misspelledWord, &wordStart, &wordEnd)) {
            QAction *const insertBefore = menu->actions().isEmpty() ? nullptr : menu->actions().first();
            const QStringList candidates = spellDec->suggestionsForWord(misspelledWord, 6);
            if (candidates.isEmpty()) {
                auto *noSug = new QAction(tr("(No spelling suggestions)"), menu);
                noSug->setEnabled(false);
                menu->insertAction(insertBefore, noSug);
            } else {
                for (const QString &cand : candidates) {
                    auto *sugAction = new QAction(cand, menu);
                    QFont boldFont = sugAction->font();
                    boldFont.setBold(true);
                    sugAction->setFont(boldFont);
                    connect(sugAction, &QAction::triggered, this, [spellDec, wordStart, wordEnd, cand] {
                        spellDec->replaceWordRange(wordStart, wordEnd, cand);
                    });
                    menu->insertAction(insertBefore, sugAction);
                }
            }

            menu->insertSeparator(insertBefore);
            auto *actAddDict = new QAction(tr("Add \"%1\" to Dictionary").arg(misspelledWord), menu);
            connect(actAddDict, &QAction::triggered, this,
                    [spellDec, misspelledWord] { spellDec->addWordToDictionary(misspelledWord); });
            menu->insertAction(insertBefore, actAddDict);

            auto *actIgnore = new QAction(tr("Ignore \"%1\"").arg(misspelledWord), menu);
            connect(actIgnore, &QAction::triggered, this,
                    [spellDec, misspelledWord] { spellDec->ignoreWord(misspelledWord); });
            menu->insertAction(insertBefore, actIgnore);
            menu->insertSeparator(insertBefore);
        }
    }

    // Ensure UPPERCASE and lowercase are always distinctly separated from Select All
    const auto actions = menu->actions();
    const auto selectAllIt = std::ranges::find(actions, ui->actionSelectAll);
    const auto upperCaseIt = std::ranges::find(actions, ui->actionUpperCase);
    if (selectAllIt != actions.end() && upperCaseIt != actions.end()) {
        bool hasSep = false;
        for (auto it = std::next(selectAllIt); it != upperCaseIt && it != actions.end(); ++it) {
            if ((*it)->isSeparator()) {
                hasSep = true;
                break;
            }
        }
        if (!hasSep) {
            menu->insertSeparator(*upperCaseIt);
        }
        const auto lowerCaseIt = std::ranges::find(actions, ui->actionLowerCase);
        if (lowerCaseIt != actions.end()) {
            const auto nextAfterLower = std::next(lowerCaseIt);
            if (nextAfterLower != actions.end() && !(*nextAfterLower)->isSeparator()) {
                menu->insertSeparator(*nextAfterLower);
            }
        }
    } else if (selectAllIt != actions.end() && upperCaseIt == actions.end()) {
        // UpperCase not in custom menu - insert separator then UpperCase and LowerCase
        const auto nextIt = std::next(selectAllIt);
        if (nextIt != actions.end()) {
            menu->insertSeparator(*nextIt);
            menu->insertAction(*nextIt, ui->actionUpperCase);
            menu->insertAction(*nextIt, ui->actionLowerCase);
            menu->insertSeparator(*nextIt);
        } else {
            menu->addSeparator();
            menu->addAction(ui->actionUpperCase);
            menu->addAction(ui->actionLowerCase);
        }
    } else if (upperCaseIt == actions.end()) {
        menu->addSeparator();
        menu->addAction(ui->actionUpperCase);
        menu->addAction(ui->actionLowerCase);
    }

    menu->addSeparator();
    menu->addMenu(ui->menuMarkAllOccurrences);
    menu->addMenu(ui->menuClearMarks);

    // Contextual keyword adaptation for Google Search
    if (const QString searchQuery = ExternalToolManager::getSelectedOrCurrentWord(editor);
        !searchQuery.trimmed().isEmpty()) {
        QString preview = searchQuery.trimmed();
        if (preview.length() > 25) {
            preview = preview.left(25) + QStringLiteral("...");
        }
        ui->actionSearchGoogle->setText(tr("Search on &Google for \"%1\"").arg(preview));
        ui->actionSearchGoogle->setEnabled(true);
    } else {
        ui->actionSearchGoogle->setText(tr("Search on &Google"));
        ui->actionSearchGoogle->setEnabled(false);
    }

    // Ensure all context menu actions and submenus display their icons matching the active icon pack
    for (QAction *action : menu->findChildren<QAction *>()) {
        action->setIconVisibleInMenu(true);
        const QIcon icon = ToolbarIconManager::instance()->getActionIcon(action->objectName());
        if (!icon.isNull()) {
            action->setIcon(icon);
        }
    }
    for (QAction *action : menu->actions()) {
        action->setIconVisibleInMenu(true);
        const QIcon icon = ToolbarIconManager::instance()->getActionIcon(action->objectName());
        if (!icon.isNull()) {
            action->setIcon(icon);
        }
    }

    // Refined compact typography, separator styling, and icon pack scaling for right-click context menu (1-2px smaller)
    const bool isDark = ThemeManager::instance()->isDarkActive();
    const QString sepColor =
        isDark ? QStringLiteral("rgba(255, 255, 255, 0.16)") : QStringLiteral("rgba(0, 0, 0, 0.16)");
    const auto contextMenuStyle = QStringLiteral(
                                      "QMenu { font-size: 11px; }"
                                      "QMenu::item { padding: 3px 18px 3px 20px; font-size: 11px; }"
                                      "QMenu::icon { width: 14px; height: 14px; }"
                                      "QMenu::separator { height: 1px; background-color: %1; margin: 4px 6px; }")
                                      .arg(sepColor);

    QFont contextFont = menu->font();
    if (contextFont.pointSize() > 10) {
        contextFont.setPointSize(contextFont.pointSize() - 1);
    } else if (contextFont.pixelSize() > 11) {
        contextFont.setPixelSize(contextFont.pixelSize() - 2);
    } else {
        contextFont.setPointSize(10);
    }

    menu->setFont(contextFont);
    menu->setStyleSheet(contextMenuStyle);

    ui->menuMarkAllOccurrences->setFont(contextFont);
    ui->menuMarkAllOccurrences->setStyleSheet(contextMenuStyle);
    ui->menuClearMarks->setFont(contextFont);
    ui->menuClearMarks->setStyleSheet(contextMenuStyle);

    connect(menu, &QMenu::aboutToHide, this, [this] {
        ui->actionSearchGoogle->setText(tr("Search on &Google"));
        ui->menuMarkAllOccurrences->setStyleSheet(QString());
        ui->menuMarkAllOccurrences->setFont(QFont());
        ui->menuClearMarks->setStyleSheet(QString());
        ui->menuClearMarks->setFont(QFont());
    });

    menu->popup(QCursor::pos());
}

void MainWindow::checkForUpdates(bool silent) {
    ReleaseManager::instance().checkForUpdates(this, silent);
    if (app && app->getSettings()) {
        app->getSettings()->setValue("App/LastUpdateCheck", QDateTime::currentDateTime());
    }
}

void MainWindow::initUpdateCheck() {
    ui->actionCheckForUpdates->setEnabled(true);
    ui->actionCheckForUpdates->setVisible(true);
    ui->actionCheckForUpdates->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_U));
    connect(ui->actionCheckForUpdates, &QAction::triggered, this, [this] { checkForUpdates(false); });

    // Check periodically in background
    QTimer::singleShot(15000, this, [this] {
        const ApplicationSettings settings;
        const QDateTime dt = settings.value("App/LastUpdateCheck", QDateTime::currentDateTime()).toDateTime();

        if (dt.isValid()) {
            qInfo("Last checked for updates at: %s", qUtf8Printable(dt.toString()));

            if (dt.addDays(7) < QDateTime::currentDateTime()) {
                checkForUpdates(true);
            }
        }
    });
}

void MainWindow::ensureMenuIconsVisible(QWidget *root) {
    QWidget *target = root ? root : this;
    for (auto *action : target->findChildren<QAction *>()) {
        action->setIconVisibleInMenu(true);
    }

    const auto hookAndAlignMenu = [this](QMenu *menu) {
        if (!menu) {
            return;
        }
        ToolbarIconManager::instance()->applyToMenu(menu);
        QList<QMenu *> queue;
        QSet<QMenu *> visited;
        queue.append(menu);
        visited.insert(menu);
        while (!queue.isEmpty()) {
            QMenu *cur = queue.takeFirst();
            if (!cur->property("sparkAlignHooked").toBool()) {
                cur->setProperty("sparkAlignHooked", true);
                connect(cur, &QMenu::aboutToShow, this, [this, cur] { ensureMenuIconsVisible(cur); });
            }
            for (const QAction *act : cur->actions()) {
                if (act && act->menu() && !visited.contains(act->menu())) {
                    visited.insert(act->menu());
                    queue.append(act->menu());
                }
            }
        }
    };

    if (auto *menu = qobject_cast<QMenu *>(target)) {
        hookAndAlignMenu(menu);
        return;
    }

    for (auto *menu : target->findChildren<QMenu *>()) {
        hookAndAlignMenu(menu);
    }
    if (target == this && ui->menuBar) {
        for (const QAction *topAct : ui->menuBar->actions()) {
            if (topAct && topAct->menu()) {
                hookAndAlignMenu(topAct->menu());
            }
        }
    }
}

void MainWindow::showEvent(QShowEvent *event) {
    QMainWindow::showEvent(event);
    ensureMenuIconsVisible(this);
}

void MainWindow::closeEvent(QCloseEvent *event) {
    bringWindowToForeground();

    // Prompt user for unsaved changes or new documents across all open tabs
    if (!checkEditorsBeforeClose(editors())) {
        event->ignore();
        return;
    }

    emit aboutToClose();

    AutosaveRecoveryManager::instance()->clearSnapshots();

    event->accept();

    QMainWindow::closeEvent(event);
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event) {
    qInfo(Q_FUNC_INFO);

    // NOTE: for urls these can be dragged anywhere in the application, editor, tabs, menu
    // because the ScintillaNext editor ignores urls so they can be handled by the main
    // application
    // Text dragging within the editor object itself is handled by Scintilla, but if the text
    // is dragged to other parts (tabs, menu, etc) it will be handled by the application to
    // create a new editor from the text.

    // Accept urls and text
    if (event->mimeData()->hasUrls() || event->mimeData()->hasText()) {
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void MainWindow::dropEvent(QDropEvent *event) {
    qInfo(Q_FUNC_INFO);

    if (event->mimeData()->hasUrls()) {
        // Get the urls into a stringlist
        QStringList fileNames;
        for (const QUrl &url : event->mimeData()->urls()) {
            if (!url.isLocalFile()) {
                continue;
            }
            const QFileInfo info(url.toLocalFile());
            if (!info.exists()) {
                continue;
            }
            if (!info.isDir()) {
                fileNames.append(url.toLocalFile());
                continue;
            }
            QDirIterator it(url.toLocalFile(), QDir::Files,
                            QDirIterator::FollowSymlinks | QDirIterator::Subdirectories);
            while (it.hasNext()) {
                fileNames << it.next();
            }
        }

        openFileList(fileNames);
        bringWindowToForeground();
        event->acceptProposedAction();
    } else if (event->mimeData()->hasText()) {
        if (event->source()) {
            // if it is from an editor, remove the text
            if (auto *const sn = qobject_cast<ScintillaNext *>(event->source()); sn) {
                sn->replaceSel("");
            }
        }

        newFile();
        currentEditor()->setText(event->mimeData()->text().toLocal8Bit().constData());
        bringWindowToForeground();
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void MainWindow::changeEvent(QEvent *event) {
    if (event->type() == QEvent::WindowStateChange) {
        const bool fs = isFullScreen();
        if (ui->actionFullScreen->isChecked() != fs) {
            ui->actionFullScreen->setChecked(fs);
        }
        if (!fs) {
            ui->menuBar->setMaximumHeight(QWIDGETSIZE_MAX);
            ui->mainToolBar->setMaximumHeight(QWIDGETSIZE_MAX);
            ui->pushExitFullScreen->hide();
        } else {
            ui->pushExitFullScreen->setGeometry(width() - 20, 0, 20, 20);
            ui->pushExitFullScreen->show();
            ui->pushExitFullScreen->raise();
        }
    }
    QMainWindow::changeEvent(event);
}

QMenu *MainWindow::buildMenu(const QStringList &actionNames) {
    auto *menu = new QMenu(this);  // NOSONAR(cpp:S5025)
    menu->setAttribute(Qt::WA_DeleteOnClose);

    ActionUtils::populateActionContainer(menu, this, actionNames);
    ToolbarIconManager::instance()->applyToMenu(menu);
    ensureMenuIconsVisible(menu);

    if (ClosedTabsManager::instance()->canReopen()) {
        menu->addSeparator();
        auto *actReopen = menu->addAction(tr("Reopen Closed Tab"));
        actReopen->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_T));
        connect(actReopen, &QAction::triggered, this, &MainWindow::reopenClosedTab);
    }

    return menu;
}

void MainWindow::populateTabBarPreviewActions(QMenu *menu, ScintillaNext *editor) {
    if (!editor) {
        return;
    }
    if (!isMarkdown(editor)) {
        return;
    }

    menu->addSeparator();
    auto *actPreviewMd = menu->addAction(QIcon(QStringLiteral(":/icons/find.svg")), tr("Preview Markdown in New Tab"));
    actPreviewMd->setObjectName(QStringLiteral("previewMarkdown"));
    connect(actPreviewMd, &QAction::triggered, this, [this, editor] { openPreviewInNewTab(editor); });

    ToolbarIconManager::instance()->applyToMenu(menu);
    ensureMenuIconsVisible(menu);
}

void MainWindow::populateTabBarColorActions(QMenu *menu, ScintillaNext *editor) {
    if (!editor) {
        return;
    }
    menu->addSeparator();
    auto *tabColorMenu = menu->addMenu(tr("Set Tab Color"));
    const auto presets = TabColorManager::presets();
    const QString pathKey = editor->isFile() ? editor->getFilePath() : editor->getName();
    for (const auto &preset : presets) {
        QPixmap px(14, 14);
        px.fill(Qt::transparent);
        {
            QPainter p(&px);
            p.setRenderHint(QPainter::Antialiasing);
            p.setBrush(preset.color);
            p.setPen(Qt::NoPen);
            p.drawEllipse(1, 1, 12, 12);
        }
        const auto *const colorAct = tabColorMenu->addAction(QIcon(px), preset.name);
        connect(colorAct, &QAction::triggered, this, [this, editor, pathKey, c = preset.color] {
            if (editor) {
                TabColorManager::instance()->setTabColor(pathKey, c);
                dockedEditor->setEditorTabColor(editor, c);
            }
        });
    }
    tabColorMenu->addSeparator();

    // Custom Color picker
    QPixmap customPx(14, 14);
    customPx.fill(Qt::transparent);
    {
        QPainter p(&customPx);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(1, 1, 6, 6, QColor(QStringLiteral("#cf222e")));
        p.fillRect(7, 1, 6, 6, QColor(QStringLiteral("#0969da")));
        p.fillRect(1, 7, 6, 6, QColor(QStringLiteral("#bf8700")));
        p.fillRect(7, 7, 6, 6, QColor(QStringLiteral("#1a7f37")));
    }
    const auto *const customColorAct = tabColorMenu->addAction(QIcon(customPx), tr("Custom Color..."));
    connect(customColorAct, &QAction::triggered, this, [this, editor, pathKey] {
        if (editor) {
            const QColor currentColor = dockedEditor->editorTabColor(editor);
            const QColor chosen =
                QColorDialog::getColor(currentColor.isValid() ? currentColor : QColor(QStringLiteral("#0969da")), this,
                                       tr("Select Tab Color"));
            if (chosen.isValid()) {
                TabColorManager::instance()->setTabColor(pathKey, chosen);
                dockedEditor->setEditorTabColor(editor, chosen);
            }
        }
    });

    // Clear Tab Color with indicator icon
    QPixmap clearPx(14, 14);
    clearPx.fill(Qt::transparent);
    {
        QPainter p(&clearPx);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor(QStringLiteral("#cf222e")), 1.5));
        p.drawEllipse(1, 1, 11, 11);
        p.drawLine(3, 3, 10, 10);
    }
    const auto *const clearColorAct = tabColorMenu->addAction(QIcon(clearPx), tr("Clear Tab Color"));
    connect(clearColorAct, &QAction::triggered, this, [this, editor, pathKey] {
        if (editor) {
            TabColorManager::instance()->clearTabColor(pathKey);
            dockedEditor->setEditorTabColor(editor, QColor());
        }
    });
}

void MainWindow::tabBarRightClicked(ScintillaNext *editor) {
    qInfo(Q_FUNC_INFO);

    // Focus on the correct tab
    dockedEditor->switchToEditor(editor);

    // Default actions
    QStringList actionNames{"Close",
                            "CloseAllExceptActive",
                            "CloseAllToLeft",
                            "CloseAllToRight",
                            "",
                            "Save",
                            "SaveAs",
                            "Rename",
                            "",
                            "Reload",
                            "",
                            "ShowInExplorer",
                            "OpenTerminalHere",
                            "",
                            "CopyFullPath",
                            "CopyFileName",
                            "CopyFileDirectory"};

    // If the entry exists in the settings, use that
    if (const auto *settings = app->getSettings(); settings->contains("Gui/TabBarContextMenu")) {
        actionNames = settings->value("Gui/TabBarContextMenu").toStringList();
    }

    auto *menu = buildMenu(actionNames);

    populateTabBarPreviewActions(menu, editor);
    populateTabBarColorActions(menu, editor);

    const auto contextMenuStyle = QStringLiteral(
        "QMenu { font-size: 11px; }"
        "QMenu::item { padding: 3px 18px 3px 20px; font-size: 11px; }"
        "QMenu::icon { width: 14px; height: 14px; }");

    QFont contextFont = menu->font();
    if (contextFont.pointSize() > 10) {
        contextFont.setPointSize(contextFont.pointSize() - 1);
    } else if (contextFont.pixelSize() > 11) {
        contextFont.setPixelSize(contextFont.pixelSize() - 2);
    } else {
        contextFont.setPointSize(10);
    }

    menu->setFont(contextFont);
    menu->setStyleSheet(contextMenuStyle);
    menu->popup(QCursor::pos());
}

void MainWindow::languageMenuTriggered() const {
    const QAction *act = qobject_cast<QAction *>(sender());
    auto *editor = currentEditor();
    const QVariant v = act->data();

    setLanguage(editor, v.toString());
}

void MainWindow::setupRunMenu() {
    if (menuRun) {
        return;
    }

    menuRun = new QMenu(tr("&Run & External Execution"), this);
    menuRun->setIcon(QIcon(QStringLiteral(":/icons/playRecord.svg")));
    if (menuTools) {
        menuTools->addSeparator();
        menuTools->addMenu(menuRun);
    } else {
        ui->menuBar->insertMenu(ui->menuHelp->menuAction(), menuRun);
    }

    // 1. Run... (Ctrl+Alt+R, F6)
    auto *actionRun = new QAction(tr("&Run..."), this);
    actionRun->setIcon(QIcon(QStringLiteral(":/icons/playRecord.svg")));
    actionRun->setShortcuts({QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_R), QKeySequence(Qt::Key_F6)});
    connect(actionRun, &QAction::triggered, this, &MainWindow::onRunTriggered);
    menuRun->addAction(actionRun);

    menuRun->addSeparator();

    // 2. Run Current File in Terminal (Ctrl+Alt+Return)
    auto *actionRunCurrentFile = new QAction(tr("Run Current &File in Terminal"), this);
    actionRunCurrentFile->setIcon(QIcon(QStringLiteral(":/icons/terminal.svg")));
    actionRunCurrentFile->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Return));
    connect(actionRunCurrentFile, &QAction::triggered, this, &MainWindow::onRunCurrentFileTriggered);
    menuRun->addAction(actionRunCurrentFile);

    // 3. Open Terminal Here (Ctrl+Alt+P)
    auto *actionTerminalHere = new QAction(tr("Open &Terminal Here"), this);
    actionTerminalHere->setIcon(QIcon(QStringLiteral(":/icons/terminal.svg")));
    actionTerminalHere->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_P));
    connect(actionTerminalHere, &QAction::triggered, this, &MainWindow::onOpenTerminalHereTriggered);
    menuRun->addAction(actionTerminalHere);

    // 4. Reveal in File Manager
    auto *actionReveal = new QAction(tr("Reveal in &File Manager"), this);
    actionReveal->setIcon(QIcon(QStringLiteral(":/icons/folder.svg")));
    connect(actionReveal, &QAction::triggered, this, &MainWindow::onRevealInFileManagerTriggered);
    menuRun->addAction(actionReveal);

    // 5. Generate Development SSL Certificate (mkcert / OpenSSL)
    auto *actionGenerateCert = new QAction(tr("Generate Development SSL &Certificate (mkcert/OpenSSL)..."), this);
    actionGenerateCert->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_C));
    connect(actionGenerateCert, &QAction::triggered, this, &MainWindow::onGenerateCertTriggered);
    menuRun->addAction(actionGenerateCert);

    menuRun->addSeparator();

    // 6. Web Searches & Developer Help References
    menuRun->addAction(ui->actionSearchGoogle);

    auto *actionWiki = new QAction(tr("Search on &Wikipedia"), this);
    actionWiki->setShortcuts(
        {QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_W), QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_F1)});
    connect(actionWiki, &QAction::triggered, this, &MainWindow::onSearchWikipediaTriggered);
    menuRun->addAction(actionWiki);

    auto *actionPhpHelp = new QAction(tr("Get &PHP Help"), this);
    actionPhpHelp->setShortcut(QKeySequence(Qt::ALT | Qt::Key_F1));
    connect(actionPhpHelp, &QAction::triggered, this, &MainWindow::onSearchPhpTriggered);
    menuRun->addAction(actionPhpHelp);

    auto *actionRustHelp = new QAction(tr("&Rust Documentation"), this);
    actionRustHelp->setShortcut(QKeySequence(Qt::ALT | Qt::Key_F2));
    connect(actionRustHelp, &QAction::triggered, this, &MainWindow::onSearchRustTriggered);
    menuRun->addAction(actionRustHelp);

    auto *actionPythonHelp = new QAction(tr("P&ython Documentation"), this);
    actionPythonHelp->setShortcut(QKeySequence(Qt::ALT | Qt::Key_F3));
    connect(actionPythonHelp, &QAction::triggered, this, &MainWindow::onSearchPythonTriggered);
    menuRun->addAction(actionPythonHelp);

    auto *actionGitHub = new QAction(tr("Search on &GitHub"), this);
    connect(actionGitHub, &QAction::triggered, this, &MainWindow::onSearchGitHubTriggered);
    menuRun->addAction(actionGitHub);

    auto *actionSO = new QAction(tr("Search on &Stack Overflow"), this);
    connect(actionSO, &QAction::triggered, this, &MainWindow::onSearchStackOverflowTriggered);
    menuRun->addAction(actionSO);

    menuRun->addSeparator();

    // 7. Manage Tools
    auto *actionManage = new QAction(tr("&Manage External Tools..."), this);
    connect(actionManage, &QAction::triggered, this, &MainWindow::onManageToolsTriggered);
    menuRun->addAction(actionManage);

    // 8. Saved Tools Submenu
    menuSavedTools = menuRun->addMenu(tr("Saved &Tools"));
    updateCustomToolsMenu();
    ensureMenuIconsVisible(menuRun);
}

void MainWindow::updateCustomToolsMenu() {
    if (!menuSavedTools) {
        return;
    }

    menuSavedTools->clear();
    const auto tools = ExternalToolManager::loadCustomTools();
    if (tools.isEmpty()) {
        QAction *emptyAct = menuSavedTools->addAction(tr("(No saved tools)"));
        emptyAct->setEnabled(false);
        return;
    }

    for (const auto &tool : tools) {
        QAction *act = menuSavedTools->addAction(tool.name);
        if (!tool.shortcut.isEmpty()) {
            act->setShortcut(QKeySequence(tool.shortcut));
        }
        connect(act, &QAction::triggered, this, [this, tool] {
            QString err;
            if (!ExternalToolManager::executeTool(tool, currentEditor(), &err) && !err.isEmpty()) {
                ModernMessageBox::warning(this, tr("Tool Execution Error"), err);
            }
        });
    }
}

void MainWindow::onRunTriggered() {
    RunDialog dlg(this, currentEditor());
    if (dlg.exec() == QDialog::Accepted) {
        updateCustomToolsMenu();
    }
}

void MainWindow::onRunCurrentFileTriggered() {
    QString err;
    if (!ExternalToolManager::runCurrentFileWithInterpreter(currentEditor(), &err) && !err.isEmpty()) {
        ModernMessageBox::warning(this, tr("Run Current File"), err);
    }
}

void MainWindow::onOpenTerminalHereTriggered() const {
    QString dir;
    if (currentEditor() && currentEditor()->isFile()) {
        dir = currentEditor()->getFileInfo().dir().absolutePath();
    }
    ExternalToolManager::openTerminal(dir);
}

void MainWindow::onRevealInFileManagerTriggered() const {
    if (currentEditor() && currentEditor()->isFile()) {
        ExternalToolManager::revealInFileManager(currentEditor()->getFileInfo().absoluteFilePath());
    }
}

void MainWindow::onDeveloperToolsTriggered(int initialTab) {
    auto *dlg = new DeveloperToolsDialog(this, initialTab, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

void MainWindow::onPasteAndMatchStyleTriggered() const {
    auto *editor = currentEditor();
    if (!editor) {
        return;
    }
    const QClipboard *clipboard = QGuiApplication::clipboard();
    if (!clipboard) {
        return;
    }
    const QString text = clipboard->text(QClipboard::Clipboard);
    if (text.isEmpty()) {
        return;
    }

    const QByteArray utf8 = text.toUtf8();
    editor->replaceSel(utf8.constData());
}

void MainWindow::onSearchGoogleTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("google"));
}

void MainWindow::onSearchWikipediaTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("wikipedia"));
}

void MainWindow::onSearchPhpTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("php"));
}

void MainWindow::onSearchRustTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("rust"));
}

void MainWindow::onSearchPythonTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("python"));
}

void MainWindow::onSearchGitHubTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("github"));
}

void MainWindow::onSearchStackOverflowTriggered() const {
    ExternalToolManager::webSearch(ExternalToolManager::getSelectedOrCurrentWord(currentEditor()),
                                   QStringLiteral("stackoverflow"));
}

void MainWindow::onManageToolsTriggered() {
    ManageToolsDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        updateCustomToolsMenu();
    }
}

void MainWindow::onCustomizeShortcutsTriggered() {
    PreferencesDialog *pd = findChild<PreferencesDialog *>(QString(), Qt::FindDirectChildrenOnly);

    if (pd == Q_NULLPTR) {
        pd = new PreferencesDialog(app->getSettings(), this);
        connect(pd, &PreferencesDialog::shortcutsChanged, this, &MainWindow::applyCustomShortcuts);
    }

    pd->openShortcutsTab();
    pd->show();
    pd->raise();
    pd->activateWindow();
}

void MainWindow::onGenerateCertTriggered() {
    MkcertDialog dlg(this);
    dlg.exec();
}

void MainWindow::onRegexHelperTriggered() {
    QString pattern;
    if (auto *ed = currentEditor()) {
        pattern = ExternalToolManager::getSelectedOrCurrentWord(ed);
    }
    RegexHelperDialog dlg(this, pattern);
    dlg.exec();
}

void MainWindow::onEncryptDocumentTriggered() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }

    EncryptDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        editor->QObject::setProperty("IsEncrypted", true);
        editor->QObject::setProperty("EncryptionPassword", dlg.passphrase());
        editor->insertText(editor->currentPos(), "");
        ui->statusBar->showMessage(tr("🔒 Document configured for AES-256 encryption. Save to write to disk."), 5000);
        ModernMessageBox::information(this, tr("Encryption Configured"),
                                      tr("This document is now set to be encrypted with AES-256 upon saving.\n\n"
                                         "Warning: Lost passphrases cannot be recovered by SparkNotePad. Ensure you "
                                         "keep your passphrase secure."));
    }
}

void MainWindow::onDecryptDocumentTriggered() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        return;
    }

    if (!editor->QObject::property("IsEncrypted").toBool()) {
        ui->statusBar->showMessage(tr("Document is not encrypted"), 3000);
        return;
    }

    if (ModernMessageBox::question(this, tr("Remove Encryption"),
                                   tr("Are you sure you want to remove encryption from <b>%1</b>?<br>The next save "
                                      "will store it as plain unencrypted text.")
                                       .arg(editor->getName()))) {
        editor->QObject::setProperty("IsEncrypted", false);
        editor->QObject::setProperty("EncryptionPassword", QString());
        editor->insertText(editor->currentPos(), "");
        ui->statusBar->showMessage(tr("🔓 Encryption removed. Save to write as plain text."), 4000);
    }
}

void MainWindow::onHashValidatorTriggered() {
    HashIntegrityDialog dlg(this, currentEditor());
    dlg.exec();
}

void MainWindow::onToggleClipboardMonitoringTriggered() const {
    ClipboardMonitor *mon = ClipboardMonitor::instance();
    mon->toggleMonitoring(currentEditor());
}

void MainWindow::onClipboardHistoryTriggered() {
    ClipboardHistoryDialog dlg(this, currentEditor());
    dlg.exec();
}

void MainWindow::onClipboardMonitoringStateChanged(bool active) {
    if (actionToggleClipboardMonitoring) {
        actionToggleClipboardMonitoring->setChecked(active);
    }
    if (active) {
        ui->statusBar->showMessage(tr("📋 Clipboard Monitoring: ACTIVE (capturing copied text to document)"), 5000);
    } else {
        ui->statusBar->showMessage(tr("📋 Clipboard Monitoring: STOPPED (Total captured: %1)")
                                       .arg(ClipboardMonitor::instance()->capturedCount()),
                                   4000);
    }
}

void MainWindow::onClipboardClipCaptured(const ClipboardMonitor::CapturedClip &clip, int totalCount) {
    ui->statusBar->showMessage(tr("📋 Captured clipboard item #%1 (%2 chars)").arg(totalCount).arg(clip.charCount),
                               3000);
}

void MainWindow::onToggleTransparencyTriggered() {
    if (transparentWindowManager) {
        transparentWindowManager->toggle();
    }
}

void MainWindow::onIncreaseOpacityTriggered() {
    if (transparentWindowManager) {
        transparentWindowManager->increaseOpacity(10);
    }
}

void MainWindow::onDecreaseOpacityTriggered() {
    if (transparentWindowManager) {
        transparentWindowManager->decreaseOpacity(10);
    }
}

void MainWindow::onTransparencyOptionsTriggered() {
    if (transparentWindowManager) {
        TransparencyDialog dlg(transparentWindowManager, this);
        dlg.exec();
    }
}

void MainWindow::onTransparencyChanged(bool enabled, int opacity, TransparentWindowManager::TransparencyMode /*mode*/) {
    if (actionToggleTransparency) {
        actionToggleTransparency->setChecked(enabled);
    }
    if (enabled) {
        ui->statusBar->showMessage(tr("Window Transparency: ON (Opacity: %1%)").arg(opacity), 3000);
    } else {
        ui->statusBar->showMessage(tr("Window Transparency: OFF (100% Opaque)"), 3000);
    }
}

void MainWindow::onToggleTailMonitoringTriggered() {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active editor"), 3000);
        if (actionToggleTailMonitoring) {
            actionToggleTailMonitoring->setChecked(false);
        }
        return;
    }

    if (const QString filePath = editor->getFilePath(); filePath.isEmpty() || !QFile::exists(filePath)) {
        ui->statusBar->showMessage(tr("Cannot monitor: File is not saved to disk."), 4000);
        if (actionToggleTailMonitoring) {
            actionToggleTailMonitoring->setChecked(false);
        }
        return;
    }

    TailMonitoringManager::instance()->toggleMonitoring(editor);
}

void MainWindow::onTailMonitoringStateChanged(const ScintillaNext *editor, bool isMonitoring) {
    if (editor == currentEditor() && actionToggleTailMonitoring) {
        actionToggleTailMonitoring->setChecked(isMonitoring);
        if (actionTailAutoScroll) {
            actionTailAutoScroll->setChecked(TailMonitoringManager::instance()->autoScrollToEnd(editor));
        }
    }
}

void MainWindow::updateTailMonitoringUi(const ScintillaNext *editor) {
    if (!actionToggleTailMonitoring) {
        return;
    }
    const bool isMon = TailMonitoringManager::instance()->isMonitoring(editor);
    actionToggleTailMonitoring->setChecked(isMon);
    if (actionTailAutoScroll) {
        actionTailAutoScroll->setChecked(TailMonitoringManager::instance()->autoScrollToEnd(editor));
    }
}

void MainWindow::setupWindowMenu() {
    if (menuWindow) {
        return;
    }

    menuWindow = new QMenu(tr("&Window"), this);
    ui->menuBar->insertMenu(ui->menuHelp->menuAction(), menuWindow);

    // 1. Minimize
    auto *actionMinimize = new QAction(tr("&Minimize"), this);
#ifdef Q_OS_MACOS
    actionMinimize->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_M));
#else
    actionMinimize->setShortcut(QKeySequence(Qt::ALT | Qt::Key_F9));
#endif
    connect(actionMinimize, &QAction::triggered, this, &QWidget::showMinimized);
    menuWindow->addAction(actionMinimize);

    // 2. Zoom
    auto *actionZoom = new QAction(tr("&Zoom"), this);
    connect(actionZoom, &QAction::triggered, this, [this] {
        if (isMaximized()) {
            showNormal();
        } else {
            showMaximized();
        }
    });
    menuWindow->addAction(actionZoom);

    // 3. Toggle Full Screen
    menuWindow->addAction(ui->actionFullScreen);

    menuWindow->addSeparator();

    // 4. Next / Previous Document
    menuWindow->addAction(ui->actionNextTab);
    menuWindow->addAction(ui->actionPreviousTab);
    // 5. Focus Editor
    actionFocusEditor = new QAction(tr("Focus &Editor"), this);
    actionFocusEditor->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_F));
    connect(actionFocusEditor, &QAction::triggered, this, [this] {
        ScintillaNext *ed = currentEditor();
        if (ed) {
            ed->grabFocus();
            AccessibilityManager::instance()->announce(ed, tr("Editor focused"));
        }
    });
    menuWindow->addAction(actionFocusEditor);

    menuWindow->addSeparator();

    // 5. Bring All to Front
    auto *actionBringToFront = new QAction(tr("&Bring All to Front"), this);
    connect(actionBringToFront, &QAction::triggered, this, [this] {
        raise();
        activateWindow();
    });
    menuWindow->addAction(actionBringToFront);

    menuWindow->addSeparator();

    // Multi-Monitor and Retina screen management
    auto *actionMoveToNextScreen = new QAction(tr("Move to &Next Screen"), this);
    actionMoveToNextScreen->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Right));
    connect(actionMoveToNextScreen, &QAction::triggered, this, &MainWindow::onMoveToNextScreenTriggered);
    menuWindow->addAction(actionMoveToNextScreen);

    auto *actionMoveToPrevScreen = new QAction(tr("Move to &Previous Screen"), this);
    actionMoveToPrevScreen->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_Left));
    connect(actionMoveToPrevScreen, &QAction::triggered, this, &MainWindow::onMoveToPreviousScreenTriggered);
    menuWindow->addAction(actionMoveToPrevScreen);

    auto *actionCenterScreen = new QAction(tr("&Center Window on Screen"), this);
    actionCenterScreen->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_C));
    connect(actionCenterScreen, &QAction::triggered, this, &MainWindow::onCenterOnScreenTriggered);
    menuWindow->addAction(actionCenterScreen);

    auto *actionDisplayDiagnostics = new QAction(tr("&Display & Retina Diagnostics..."), this);
    actionDisplayDiagnostics->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_D));
    connect(actionDisplayDiagnostics, &QAction::triggered, this, &MainWindow::onDisplayDiagnosticsTriggered);
    menuWindow->addAction(actionDisplayDiagnostics);

    menuWindow->addSeparator();

    connect(menuWindow, &QMenu::aboutToShow, this, &MainWindow::populateWindowMenuDocuments);
    ensureMenuIconsVisible(menuWindow);
}

void MainWindow::onNextDocumentTriggered() const {
    const QVector<ScintillaNext *> allEditors = editors();
    if (allEditors.size() <= 1) {
        return;
    }

    const auto curIdx = static_cast<int>(allEditors.indexOf(currentEditor()));
    const auto nextIdx = static_cast<int>((curIdx + 1) % allEditors.size());
    dockedEditor->switchToEditor(allEditors[nextIdx]);
    allEditors[nextIdx]->grabFocus();
}

void MainWindow::onPreviousDocumentTriggered() const {
    const QVector<ScintillaNext *> allEditors = editors();
    if (allEditors.size() <= 1) {
        return;
    }

    const auto curIdx = static_cast<int>(allEditors.indexOf(currentEditor()));
    const auto prevIdx = static_cast<int>((curIdx - 1 + allEditors.size()) % allEditors.size());
    dockedEditor->switchToEditor(allEditors[prevIdx]);
    allEditors[prevIdx]->grabFocus();
}

void MainWindow::populateWindowMenuDocuments() {
    for (QAction *act : m_windowDocActions) {
        menuWindow->removeAction(act);
        delete act;  // NOSONAR(cpp:S5025)
    }
    m_windowDocActions.clear();

    const QVector<ScintillaNext *> allEditors = editors();
    if (allEditors.isEmpty()) {
        return;
    }

    auto *docGroup = new QActionGroup(this);
    docGroup->setExclusive(true);

    const ScintillaNext *current = currentEditor();
    int idx = 1;
    for (ScintillaNext *ed : allEditors) {
        QString name = ed->getName();
        if (!ed->isSavedToDisk()) {
            name.prepend(QStringLiteral("● "));
        }
        const QString label = (idx <= 9) ? QString("&%1  %2").arg(idx).arg(name) : name;
        auto *act = new QAction(label, menuWindow);
        act->setCheckable(true);
        act->setChecked(ed == current);
        if (ed->isFile()) {
            act->setToolTip(ed->getFilePath());
            act->setStatusTip(ed->getFilePath());
        }
        connect(act, &QAction::triggered, this, [this, ed] {
            dockedEditor->switchToEditor(ed);
            ed->grabFocus();
        });
        docGroup->addAction(act);
        menuWindow->addAction(act);
        m_windowDocActions.append(act);
        idx++;
    }
    ensureMenuIconsVisible(menuWindow);
}

void MainWindow::setupThemeMenu() {
    if (menuTheme) {
        return;
    }

    // Create dedicated top-level Themes menu in menuBar between View and Document/Language
    menuTheme = new QMenu(tr("&Themes"), this);
    if (ui->menuLanguage) {
        ui->menuBar->insertMenu(ui->menuLanguage->menuAction(), menuTheme);
    } else {
        ui->menuBar->addMenu(menuTheme);
    }

    // 1. Toolbar Icon Size (Submenu placed above Toolbar Icon Packs)
    menuToolbarIconSizes = menuTheme->addMenu(tr("Toolbar Icon Size"));
    toolbarSizesGroup = new QActionGroup(this);
    toolbarSizesGroup->setExclusive(true);

    struct IconSizeEntry {
        QString label;
        QSize size;
    };
    const std::array<IconSizeEntry, 6> sizes = {{
        {tr("16 x 16 (Compact)"), QSize(16, 16)},
        {tr("20 x 20 (Medium)"), QSize(20, 20)},
        {tr("24 x 24 (Default / Recommended)"), QSize(24, 24)},
        {tr("32 x 32 (Large / High-DPI)"), QSize(32, 32)},
        {tr("48 x 48 (Extra Large)"), QSize(48, 48)},
        {tr("64 x 64 (Ultra High-DPI)"), QSize(64, 64)},
    }};

    const QSize currentSize = ToolbarIconManager::instance()->iconSize();
    for (const auto &s : sizes) {
        auto *act = menuToolbarIconSizes->addAction(s.label);
        act->setCheckable(true);
        act->setChecked(s.size == currentSize);
        toolbarSizesGroup->addAction(act);

        connect(act, &QAction::triggered, this, [this, s] {
            ToolbarIconManager::instance()->setIconSize(s.size, ui->mainToolBar);
            ui->statusBar->showMessage(tr("Toolbar icon size changed to: %1").arg(s.label), 3000);
        });
    }

    // 2. Toolbar Icon Packs (Submenu placed below Toolbar Icon Size)
    menuToolbarIconPacks = menuTheme->addMenu(tr("&Toolbar Icon Packs"));
    toolbarPacksGroup = new QActionGroup(this);
    toolbarPacksGroup->setExclusive(true);

    const auto &packs = ToolbarIconManager::instance()->availablePacks();
    const QString currentPack = ToolbarIconManager::instance()->currentPackId();

    for (const auto &pack : packs) {
        auto *act = menuToolbarIconPacks->addAction(pack.displayName);
        act->setCheckable(true);
        act->setChecked(pack.id == currentPack);
        act->setData(pack.id);
        toolbarPacksGroup->addAction(act);

        connect(act, &QAction::triggered, this, [this, pack] {
            ToolbarIconManager::instance()->setPack(pack.id, ui->mainToolBar);
            ui->statusBar->showMessage(tr("Toolbar icon pack changed to: %1").arg(pack.displayName), 3000);
        });
    }

    menuTheme->addSeparator();

    // 3. Open Theme Switcher... (Ctrl+Shift+T)
    actionThemeSwitcher = new QAction(tr("Open Theme Switcher..."), this);
    actionThemeSwitcher->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_T));
    connect(actionThemeSwitcher, &QAction::triggered, this, [this] {
        ThemeSwitcherDialog dlg(this);
        dlg.exec();
    });
    menuTheme->addAction(actionThemeSwitcher);

    menuTheme->addSeparator();

    // 3. Light Themes Only (Submenu)
    QMenu *menuLightOnly = menuTheme->addMenu(tr("Light Themes Only"));
    const QList<const ThemePalette *> lightPalettes = getThemesByDarkMode(false);
    for (const ThemePalette *pal : lightPalettes) {
        const auto *act = menuLightOnly->addAction(QString::fromUtf8(pal->displayName));
        connect(act, &QAction::triggered, this, [this, pal] {
            ThemeManager::instance()->setPalette(QString::fromLatin1(pal->id), this);
            ui->statusBar->showMessage(tr("Theme applied: %1").arg(QString::fromUtf8(pal->displayName)), 3000);
        });
    }

    // 4. Dark Themes Only (Submenu)
    QMenu *menuDarkOnly = menuTheme->addMenu(tr("Dark Themes Only"));
    const QList<const ThemePalette *> darkPalettes = getThemesByDarkMode(true);
    for (const ThemePalette *pal : darkPalettes) {
        const auto *act = menuDarkOnly->addAction(QString::fromUtf8(pal->displayName));
        connect(act, &QAction::triggered, this, [this, pal] {
            ThemeManager::instance()->setPalette(QString::fromLatin1(pal->id), this);
            ui->statusBar->showMessage(tr("Theme applied: %1").arg(QString::fromUtf8(pal->displayName)), 3000);
        });
    }

    menuTheme->addSeparator();

    // 5. All 25 Families grouped neatly in a dedicated Submenu
    QMenu *menuFamilies = menuTheme->addMenu(tr("Themes by Family"));
    const QStringList families = getThemeFamiliesList();
    for (const QString &family : families) {
        QMenu *famMenu = menuFamilies->addMenu(family);
        const QList<const ThemePalette *> palettes = getThemePalettesByFamily(family);
        for (const ThemePalette *pal : palettes) {
            QString itemLabel = QString::fromUtf8(pal->displayName);
            if (pal->isDark) {
                itemLabel += QStringLiteral(" (Dark)");
            } else {
                itemLabel += QStringLiteral(" (Light)");
            }
            const auto *act = famMenu->addAction(itemLabel);
            connect(act, &QAction::triggered, this, [this, pal] {
                ThemeManager::instance()->setPalette(QString::fromLatin1(pal->id), this);
                ui->statusBar->showMessage(tr("Theme applied: %1").arg(QString::fromUtf8(pal->displayName)), 3000);
            });
        }
    }

    menuTheme->addSeparator();

    // 6. Reset and Mode Toggles
    actionThemeLight = new QAction(tr("Reset to Default (Light Mode - SparkNotepad)"), this);
    connect(actionThemeLight, &QAction::triggered, this, [this] {
        ThemeManager::instance()->setPalette(QStringLiteral("sparkNotepad"), this);
        ui->statusBar->showMessage(tr("Theme reset to default Light Mode (SparkNotepad)"), 3000);
    });
    menuTheme->addAction(actionThemeLight);

    actionThemeDark = new QAction(tr("Default Dark Mode"), this);
    connect(actionThemeDark, &QAction::triggered, this, [this] {
        ThemeManager::instance()->setPalette(QStringLiteral("dracula"), this);
        ui->statusBar->showMessage(tr("Theme set to Dark Mode (Dracula)"), 3000);
    });
    menuTheme->addAction(actionThemeDark);

    actionToggleTheme = new QAction(tr("Toggle Dark / Light Mode"), this);
    actionToggleTheme->setShortcut(QKeySequence(Qt::CTRL | Qt::ALT | Qt::Key_T));
    connect(actionToggleTheme, &QAction::triggered, this, [this] {
        ThemeManager::instance()->toggleTheme(this);
        const bool dark = ThemeManager::instance()->isDarkActive();
        ui->statusBar->showMessage(dark ? tr("Switched to Dark Mode") : tr("Switched to Light Mode"), 3000);
    });
    menuTheme->addAction(actionToggleTheme);

    ensureMenuIconsVisible(menuTheme);
    ensureMenuIconsVisible(menuToolbarIconSizes);
    ensureMenuIconsVisible(menuToolbarIconPacks);
}

void MainWindow::onMoveToNextScreenTriggered() {
    ScreenDisplayManager::instance().moveToNextScreen(this);
}

void MainWindow::onMoveToPreviousScreenTriggered() {
    ScreenDisplayManager::instance().moveToPreviousScreen(this);
}

void MainWindow::onCenterOnScreenTriggered() {
    ScreenDisplayManager::instance().centerOnCurrentScreen(this);
}

void MainWindow::onDisplayDiagnosticsTriggered() {
    ScreenDisplayManager::showDisplayInfoDialog(this);
}

void MainWindow::onUserGuideTriggered() {
    DocumentationManager::instance().openUserGuide(this);
}

void MainWindow::onDeveloperGuideTriggered() {
    DocumentationManager::instance().openDeveloperGuide(this);
}

void MainWindow::onDocnoteTriggered() {
    const QString path = DocumentationManager::instance().docnotePlaintextPath();
    if (!path.isEmpty() && QFile::exists(path)) {
        openFile(path);
    } else {
        ModernMessageBox::warning(this, tr("Documentation Error"),
                                  tr("Unable to locate DOCNOTE.txt on disk or in application resources."));
    }
}

void MainWindow::onChangelogTriggered() {
    const QString path = DocumentationManager::instance().changelogPlaintextPath();
    if (!path.isEmpty() && QFile::exists(path)) {
        openFile(path);
    } else {
        ModernMessageBox::warning(this, tr("Documentation Error"),
                                  tr("Unable to locate CHANGELOG.txt on disk or in application resources."));
    }
}

void MainWindow::openPreviewInNewTab(ScintillaNext *editor) {
    if (!editor) {
        return;
    }

    auto *previewWidget = new PreviewTabWidget(editor, this);
    const QString title = previewWidget->documentTitle();
    const auto icon = QIcon(QStringLiteral(":/icons/find.svg"));
    const QString toolTip = editor->isFile() ? editor->getFilePath() : editor->getName();

    ads::CDockWidget *dockWidget = dockedEditor->addTabWidget(previewWidget, title, icon, toolTip);
    if (dockWidget) {
        connect(previewWidget, &PreviewTabWidget::titleChanged, dockWidget,
                [dockWidget](const QString &newTitle) { dockWidget->setWindowTitle(newTitle); });
        connect(previewWidget, &PreviewTabWidget::closeRequested, dockWidget, &ads::CDockWidget::closeDockWidget);
    }
}

namespace {
QString formatHexDump(const QByteArray &originalBytes) {
    QString hexDump;
    const auto totalBytes = originalBytes.size();
    hexDump.reserve(totalBytes * 5);

    for (qsizetype i = 0; i < totalBytes; i += 16) {
        hexDump.append(QString("%1  ").arg(i, 8, 16, QLatin1Char('0')).toUpper());

        for (qsizetype j = 0; j < 16; ++j) {
            if (i + j < totalBytes) {
                const auto byteVal = static_cast<unsigned char>(originalBytes.at(i + j));
                hexDump.append(QString("%1 ").arg(byteVal, 2, 16, QLatin1Char('0')).toUpper());
            } else {
                hexDump.append(QLatin1String("   "));
            }
            if (j == 7) {
                hexDump.append(QLatin1Char(' '));
            }
        }

        hexDump.append(QLatin1String(" |"));

        for (qsizetype j = 0; j < 16 && (i + j) < totalBytes; ++j) {
            const auto ch = static_cast<unsigned char>(originalBytes.at(i + j));
            hexDump.append((ch >= 32 && ch <= 126) ? QChar(ch) : QLatin1Char('.'));
        }
        hexDump.append(QLatin1String("|\n"));
    }
    return hexDump;
}
}  // namespace

void MainWindow::onToggleHexBinaryView(bool checked) {
    ScintillaNext *editor = currentEditor();
    if (!editor) {
        return;
    }

    if (checked) {
        const QByteArray originalBytes = editor->getText();
        const QString originalLang = editor->languageName;
        const bool originalReadOnly = editor->readOnly();

        editor->QObject::setProperty("sparkOriginalBytes", originalBytes);
        editor->QObject::setProperty("sparkOriginalLanguage", originalLang);
        editor->QObject::setProperty("sparkOriginalReadOnly", originalReadOnly);

        const QString hexDump = formatHexDump(originalBytes);
        const auto totalBytes = static_cast<int>(originalBytes.size());

        editor->setReadOnly(false);
        editor->setText(hexDump.toUtf8().constData());
        editor->setReadOnly(true);
        setLanguage(editor, QStringLiteral("Text"));
        ui->statusBar->showMessage(tr("Hex / Binary View: Enabled (%1 bytes)").arg(totalBytes), 3000);
    } else {
        if (editor->QObject::property("sparkOriginalBytes").isValid()) {
            const QByteArray originalBytes = editor->QObject::property("sparkOriginalBytes").toByteArray();
            const QString originalLang = editor->QObject::property("sparkOriginalLanguage").toString();
            const bool originalReadOnly = editor->QObject::property("sparkOriginalReadOnly").toBool();

            editor->setReadOnly(false);
            editor->setText(originalBytes.constData());
            editor->setReadOnly(originalReadOnly);

            if (!originalLang.isEmpty()) {
                setLanguage(editor, originalLang);
            }

            editor->QObject::setProperty("sparkOriginalBytes", QVariant());
            editor->QObject::setProperty("sparkOriginalLanguage", QVariant());
            editor->QObject::setProperty("sparkOriginalReadOnly", QVariant());

            ui->statusBar->showMessage(tr("Hex / Binary View: Disabled (Restored original document)"), 3000);
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Application Lifecycle: Restart & Exit  (SparkNotePad v1.3.5)
// Security: CVE-2026-25926 (CWE-426 Untrusted Search Path) mitigation applied:
//   • Always resolve executable path via QCoreApplication::applicationFilePath()
//   • Never pass bare binary names or relative paths to QProcess::startDetached()
//   • macOS: use /usr/bin/open with -n -a <BundlePath> for .app bundle relaunch
// ─────────────────────────────────────────────────────────────────────────────

void MainWindow::restartApplication(bool safeMode) {
    ui->statusBar->showMessage(tr("Preparing to restart SparkNotePad..."), 3000);

    // 1. Verify and prompt for unsaved changes; abort if user clicks Cancel
    if (!checkEditorsBeforeClose(editors())) {
        ui->statusBar->showMessage(tr("Restart canceled."), 3000);
        return;
    }

    // 2. Save session and flush settings to disk
    saveSettings();

    // 3. Construct canonical executable path — CVE-2026-25926 mitigation (CWE-426)
    //    QCoreApplication::applicationFilePath() returns the absolute path of the
    //    running binary, preventing any working-directory binary hijacking.
    const QString appFilePath = QCoreApplication::applicationFilePath();
    QStringList args = QCoreApplication::arguments().mid(1);
    if (safeMode && !args.contains(QLatin1String("--safe-mode"))) {
        args.append(QLatin1String("--safe-mode"));
    }

    // 4. Release SingleApplication instance lock so the new process can acquire it
    //    Without this, the relaunched instance detects an existing primary and exits.
    //    SparkNotePadApplication exposes releaseSingleInstanceLock() for this purpose.
    if (auto *sparkApp = qobject_cast<SparkNotePadApplication *>(QCoreApplication::instance())) {
        sparkApp->releaseSingleInstanceLock();
    }

#ifdef Q_OS_MACOS
    const QDir appDir(QCoreApplication::applicationDirPath());
    bool isBundle = false;
    QString bundlePath;
    if (QDir bundleDir = appDir; bundleDir.dirName() == QLatin1String("MacOS") && bundleDir.cdUp() &&
                                 bundleDir.cdUp() && bundleDir.dirName().endsWith(QLatin1String(".app"))) {
        isBundle = true;
        bundlePath = bundleDir.absolutePath();
    }

    const qint64 currentPid = QCoreApplication::applicationPid();
    QString relaunchCmd;
    if (isBundle) {
        if (args.isEmpty()) {
            relaunchCmd = QStringLiteral("while kill -0 %1 2>/dev/null; do sleep 0.05; done; exec /usr/bin/open \"%2\"")
                              .arg(currentPid)
                              .arg(bundlePath);
        } else {
            relaunchCmd =
                QStringLiteral("while kill -0 %1 2>/dev/null; do sleep 0.05; done; exec /usr/bin/open \"%2\" --args %3")
                    .arg(currentPid)
                    .arg(bundlePath)
                    .arg(args.join(QLatin1Char(' ')));
        }
    } else {
        relaunchCmd = QStringLiteral("while kill -0 %1 2>/dev/null; do sleep 0.05; done; exec \"%2\" %3")
                          .arg(currentPid)
                          .arg(appFilePath)
                          .arg(args.join(QLatin1Char(' ')));
    }

    if (const bool launched =
            QProcess::startDetached(QStringLiteral("/bin/sh"), QStringList{QStringLiteral("-c"), relaunchCmd});
        !launched) {
        QMessageBox::warning(this, tr("Restart Failed"),
                             tr("Unable to relaunch SparkNotePad automatically from:\n%1").arg(appFilePath));
        return;
    }
#else
    if (const bool launched = QProcess::startDetached(appFilePath, args, QCoreApplication::applicationDirPath());
        !launched) {
        QMessageBox::warning(this, tr("Restart Failed"),
                             tr("Unable to relaunch SparkNotePad automatically from:\n%1").arg(appFilePath));
        return;
    }
#endif

    QCoreApplication::quit();
}

void MainWindow::exitApplication() {
    ui->statusBar->showMessage(tr("Closing SparkNotePad..."), 2000);

    // Prompt for unsaved changes across all open tabs; allow cancellation.
    if (!checkEditorsBeforeClose(editors())) {
        ui->statusBar->showMessage(tr("Exit canceled."), 2000);
        return;
    }

    saveSettings();
    QCoreApplication::quit();
}

void MainWindow::showCommandPalette(bool commandMode) {
    auto *palette = new CommandPaletteDialog(this, commandMode ? CommandPaletteDialog::InitialMode::Commands
                                                               : CommandPaletteDialog::InitialMode::FilesAndTabs);
    palette->show();
}

void MainWindow::openQuickSwitcher() {
    QVector<QuickSwitcherDialog::Item> items;
    QSet<QString> seenPaths;

    // 1. All currently open editors/tabs
    for (ScintillaNext *ed : editors()) {
        if (!ed) {
            continue;
        }
        QuickSwitcherDialog::Item item;
        item.title = ed->getName();
        item.detailPath = ed->getFilePath();
        item.editor = ed;
        items.append(item);
        if (!item.detailPath.isEmpty()) {
            seenPaths.insert(item.detailPath);
        }
    }

    // 2. Recent files list
    if (app && app->getRecentFilesListManager()) {
        const QStringList recents = app->getRecentFilesListManager()->fileList();
        MacServicesHandler::updateDockRecentMenu(recents);
        for (const QString &path : recents) {
            if (path.isEmpty() || seenPaths.contains(path)) {
                continue;
            }
            QuickSwitcherDialog::Item item;
            item.title = QFileInfo(path).fileName();
            item.detailPath = path;
            item.editor = nullptr;
            items.append(item);
            seenPaths.insert(path);
        }
    }

    auto *dialog = new QuickSwitcherDialog(this);
    connect(dialog, &QuickSwitcherDialog::itemSelected, this, [this](const QuickSwitcherDialog::Item &selected) {
        if (selected.editor) {
            dockedEditor->switchToEditor(selected.editor);
        } else if (!selected.detailPath.isEmpty()) {
            openFile(selected.detailPath);
        }
    });

    dialog->populateItems(items);
    dialog->exec();
    dialog->deleteLater();
}

void MainWindow::showDocumentStatistics() {
    auto *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active document"), 2000);
        return;
    }

    const QString text = QString::fromUtf8(editor->getText(editor->length() + 1));
    const auto stats = TokenForensicUtils::analyzeText(text);

    auto *dialog = new DocumentStatisticsDialog(editor->getName(), stats, this);
    dialog->exec();
}

void MainWindow::decodeJwtToken() {
    auto *editor = currentEditor();
    if (!editor) {
        ui->statusBar->showMessage(tr("No active document"), 2000);
        return;
    }

    QString targetText;
    if (!editor->selectionEmpty()) {
        targetText = QString::fromUtf8(editor->get_text_range(static_cast<int>(editor->selectionStart()),
                                                              static_cast<int>(editor->selectionEnd())));
    } else {
        targetText = QString::fromUtf8(editor->getText(editor->length() + 1));
    }

    const auto info = TokenForensicUtils::decodeJwt(targetText);
    if (!info.valid) {
        QMessageBox::warning(this, tr("JWT Decode Error"), info.errorMessage);
        return;
    }

    newFile();
    auto *newEd = currentEditor();
    newEd->setName(tr("JWT-Decoded.json"));
    const QByteArray utf8 = info.formattedOutput.toUtf8();
    newEd->setText(utf8.constData());
    newEd->setFocus();
}

void MainWindow::showFileDiffDialog(const QString &filePathA, const QString &filePathB) {
    auto *dialog = new FileDiffDialog(this);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    if (!filePathA.isEmpty()) {
        dialog->setInitialFiles(filePathA, filePathB);
    } else if (const auto *ed = currentEditor()) {
        dialog->setInitialFiles(ed->getFilePath());
    }
    dialog->show();
}

QStringList MainWindow::currentToolbarActionNames() const {
    if (const ApplicationSettings *settings = app->getSettings(); settings->contains("Gui/ToolBar")) {
        return settings->value("Gui/ToolBar").toStringList();
    }
    QStringList result;
    const auto acts = ui->mainToolBar->actions();
    for (const QAction *act : acts) {
        if (!act) {
            continue;
        }
        if (act->isSeparator()) {
            result.append(QString());
        } else {
            QString name = act->objectName();
            if (name.startsWith(QLatin1String("action"))) {
                name = name.mid(6);
            }
            result.append(name);
        }
    }
    return result;
}

void MainWindow::updateToolbarActions(const QStringList &actionNames) {
    app->getSettings()->setValue("Gui/ToolBar", actionNames);
    ui->mainToolBar->clear();
    ActionUtils::populateActionContainer(ui->mainToolBar, this, actionNames);
    ToolbarIconManager::instance()->applyToToolbar(ui->mainToolBar);
    for (QAction *act : ui->mainToolBar->actions()) {
        if (!act->isSeparator()) {
            if (QWidget *w = ui->mainToolBar->widgetForAction(act)) {
                w->setAttribute(Qt::WA_AlwaysShowToolTips, true);
                w->setToolTip(act->toolTip());
            }
        }
    }
}

void MainWindow::resetToolbarToDefaults() {
    app->getSettings()->remove("Gui/ToolBar");
    ui->mainToolBar->clear();
    ActionUtils::populateActionContainer(ui->mainToolBar, this, CustomizeToolbarDialog::defaultToolbarActions());
    ToolbarIconManager::instance()->applyToToolbar(ui->mainToolBar);
    for (QAction *act : ui->mainToolBar->actions()) {
        if (!act->isSeparator()) {
            if (QWidget *w = ui->mainToolBar->widgetForAction(act)) {
                w->setAttribute(Qt::WA_AlwaysShowToolTips, true);
                w->setToolTip(act->toolTip());
            }
        }
    }
}

void MainWindow::onToolbarContextMenu(const QPoint &pos) {
    QMenu menu(this);

    auto *actCustomize = menu.addAction(tr("Customize Toolbar Buttons..."));
    actCustomize->setIcon(QIcon(QStringLiteral(":/icons/settings.svg")));
    connect(actCustomize, &QAction::triggered, this, [this] {
        CustomizeToolbarDialog dlg(this, this);
        dlg.exec();
    });

    menu.addSeparator();

    // Toolbar Icon Packs submenu
    QMenu *menuPacks = menu.addMenu(tr("Toolbar Icon Packs"));
    auto *packsGroup = new QActionGroup(&menu);  // NOSONAR(cpp:S5025)
    packsGroup->setExclusive(true);
    const auto &packs = ToolbarIconManager::instance()->availablePacks();
    const QString currentPack = ToolbarIconManager::instance()->currentPackId();
    for (const auto &pack : packs) {
        auto *act = menuPacks->addAction(pack.displayName);
        act->setCheckable(true);
        act->setChecked(pack.id == currentPack);
        packsGroup->addAction(act);
        connect(act, &QAction::triggered, this, [this, pack] {
            ToolbarIconManager::instance()->setPack(pack.id, ui->mainToolBar);
            ui->statusBar->showMessage(tr("Toolbar icon pack changed to: %1").arg(pack.displayName), 3000);
        });
    }

    // Toolbar Icon Size submenu
    QMenu *menuSizes = menu.addMenu(tr("Toolbar Icon Size"));
    auto *sizesGroup = new QActionGroup(&menu);  // NOSONAR(cpp:S5025)
    sizesGroup->setExclusive(true);
    struct ToolbarScaleEntry {
        QString label;
        QSize size;
    };
    const std::array<ToolbarScaleEntry, 6> sizes = {{
        {tr("16 x 16 (Compact)"), QSize(16, 16)},
        {tr("20 x 20 (Medium)"), QSize(20, 20)},
        {tr("24 x 24 (Default / Recommended)"), QSize(24, 24)},
        {tr("32 x 32 (Large / High-DPI)"), QSize(32, 32)},
        {tr("48 x 48 (Extra Large)"), QSize(48, 48)},
        {tr("64 x 64 (Ultra High-DPI)"), QSize(64, 64)},
    }};
    const QSize currentSize = ToolbarIconManager::instance()->iconSize();
    for (const auto &s : sizes) {
        auto *act = menuSizes->addAction(s.label);
        act->setCheckable(true);
        act->setChecked(s.size == currentSize);
        sizesGroup->addAction(act);
        connect(act, &QAction::triggered, this, [this, s] {
            ToolbarIconManager::instance()->setIconSize(s.size, ui->mainToolBar);
            ui->statusBar->showMessage(tr("Toolbar icon size changed to: %1").arg(s.label), 3000);
        });
    }

    menu.addSeparator();

    const auto *actReset = menu.addAction(tr("Reset Toolbar to Defaults"));
    connect(actReset, &QAction::triggered, this, &MainWindow::resetToolbarToDefaults);

    ensureMenuIconsVisible(&menu);
    menu.exec(ui->mainToolBar->mapToGlobal(pos));
}
