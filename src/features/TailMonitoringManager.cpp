/*
 * This file is part of SparkNotePad.
 *
 * Implements Monitoring / Tail Mode (tail -f).
 * Adapted from Notepad++ and Notepad4 monitoring architectures.
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "TailMonitoringManager.h"
#include "ScintillaNext.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>

TailMonitoringManager *TailMonitoringManager::s_instance = nullptr;

TailMonitoringManager *TailMonitoringManager::instance() {
    if (!s_instance) {
        s_instance = new TailMonitoringManager();
    }
    return s_instance;
}

TailMonitoringManager::TailMonitoringManager(QObject *parent)
    : QObject(parent),
      m_fileWatcher(new QFileSystemWatcher(this)),
      m_timer(new QTimer(this)),
      m_rearmTimer(new QTimer(this)) {
    connect(m_fileWatcher, &QFileSystemWatcher::fileChanged, this, &TailMonitoringManager::onFileSystemChanged);
    connect(m_fileWatcher, &QFileSystemWatcher::directoryChanged, this, &TailMonitoringManager::onDirectoryChanged);

    connect(m_timer, &QTimer::timeout, this, &TailMonitoringManager::onHeartbeatTimer);
    m_timer->setInterval(m_pollIntervalMs);

    m_rearmTimer->setSingleShot(true);
    m_rearmTimer->setInterval(kRearmDelayMs);
    connect(m_rearmTimer, &QTimer::timeout, this, &TailMonitoringManager::onRearmWatchesTimeout);
}

int TailMonitoringManager::monitoredFileWatchCount() const {
    return static_cast<int>(m_watchedFileRefs.size());
}

int TailMonitoringManager::monitoredDirectoryWatchCount() const {
    return static_cast<int>(m_watchedDirRefs.size());
}

void TailMonitoringManager::acquireWatch(const QString &filePath, const QString &dirPath) {
    const auto activeWatchTotal = [this] {
        return static_cast<int>(m_watchedFileRefs.size() + m_watchedDirRefs.size());
    };

    const int nextFileRef = m_watchedFileRefs.value(filePath, 0) + 1;
    m_watchedFileRefs.insert(filePath, nextFileRef);
    if (nextFileRef == 1 && activeWatchTotal() <= kMaxWatchedPaths && QFile::exists(filePath)) {
        (void)m_fileWatcher->addPath(filePath);
    }

    if (!dirPath.isEmpty()) {
        const int nextDirRef = m_watchedDirRefs.value(dirPath, 0) + 1;
        m_watchedDirRefs.insert(dirPath, nextDirRef);
        if (nextDirRef == 1 && activeWatchTotal() <= kMaxWatchedPaths && QDir(dirPath).exists()) {
            (void)m_fileWatcher->addPath(dirPath);
        }
    }
}

void TailMonitoringManager::releaseWatch(const QString &filePath, const QString &dirPath) {
    if (const int fileRef = m_watchedFileRefs.value(filePath, 0); fileRef <= 1) {
        m_watchedFileRefs.remove(filePath);
        (void)m_fileWatcher->removePath(filePath);
    } else {
        m_watchedFileRefs.insert(filePath, fileRef - 1);
    }

    if (!dirPath.isEmpty()) {
        if (const int dirRef = m_watchedDirRefs.value(dirPath, 0); dirRef <= 1) {
            m_watchedDirRefs.remove(dirPath);
            (void)m_fileWatcher->removePath(dirPath);
        } else {
            m_watchedDirRefs.insert(dirPath, dirRef - 1);
        }
    }
}

void TailMonitoringManager::detachMonitoredEditor(const QObject *editorKey, bool restoreReadOnly) {
    if (!editorKey || !m_monitored.contains(editorKey)) {
        return;
    }

    const MonitoredDocState state = m_monitored.take(editorKey);
    releaseWatch(state.filePath, state.parentDir);

    if (restoreReadOnly && state.editor && m_readOnlyLock) {
        state.editor->setReadOnly(state.wasReadOnly);
    }

    if (m_monitored.isEmpty()) {
        m_timer->stop();
        m_rearmTimer->stop();
        m_pendingRearmDirs.clear();
    }

    if (restoreReadOnly && state.editor) {
        emit monitoringStateChanged(state.editor, false);
        emit statusMessage(tr("Monitoring (tail -f) stopped for %1").arg(QFileInfo(state.filePath).fileName()));
    }
}

bool TailMonitoringManager::isMonitoring(const ScintillaNext *editor) const {
    return editor && m_monitored.contains(static_cast<const QObject *>(editor));
}

bool TailMonitoringManager::toggleMonitoring(ScintillaNext *editor) {
    if (isMonitoring(editor)) {
        stopMonitoring(editor);
        return false;
    }
    return startMonitoring(editor);
}

bool TailMonitoringManager::startMonitoring(ScintillaNext *editor) {
    if (!editor) {
        return false;
    }

    if (m_monitored.contains(editor)) {
        return true;
    }

    const QString filePath = editor->getFilePath();
    if (filePath.isEmpty() || !QFile::exists(filePath)) {
        emit statusMessage(tr("Cannot monitor: File is not saved to disk."));
        return false;
    }

    const QFileInfo info(filePath);
    MonitoredDocState state;
    state.editor = editor;
    state.filePath = filePath;
    state.parentDir = info.dir().absolutePath();
    state.lastSize = info.size();
    state.lastModified = info.lastModified();
    state.wasReadOnly = editor->readOnly();
    state.autoScrollToEnd = true;

    if (m_readOnlyLock) {
        editor->setReadOnly(true);
    }

    editor->gotoLine(editor->lineCount());
    editor->scrollCaret();

    m_monitored.insert(editor, state);
    acquireWatch(state.filePath, state.parentDir);

    connect(editor, &QObject::destroyed, this, &TailMonitoringManager::onEditorDestroyed, Qt::UniqueConnection);

    if (!m_timer->isActive()) {
        m_timer->start();
    }

    emit monitoringStateChanged(editor, true);
    emit statusMessage(tr("Monitoring (tail -f) started on %1").arg(info.fileName()));
    return true;
}

void TailMonitoringManager::stopMonitoring(const ScintillaNext *editor) {
    detachMonitoredEditor(editor, true);
}

void TailMonitoringManager::stopAll() {
    const auto keys = m_monitored.keys();
    for (const QObject *key : keys) {
        detachMonitoredEditor(key, true);
    }
}

bool TailMonitoringManager::autoScrollToEnd(const ScintillaNext *editor) const {
    if (!editor || !m_monitored.contains(static_cast<const QObject *>(editor))) {
        return true;
    }
    return m_monitored.value(static_cast<const QObject *>(editor)).autoScrollToEnd;
}

void TailMonitoringManager::setAutoScrollToEnd(ScintillaNext *editor, bool enable) {
    if (editor && m_monitored.contains(editor)) {
        m_monitored[editor].autoScrollToEnd = enable;
        if (enable) {
            editor->gotoLine(editor->lineCount());
            editor->scrollCaret();
        }
    }
}

void TailMonitoringManager::setPollIntervalMs(int ms) {
    m_pollIntervalMs = qMax(100, ms);
    m_timer->setInterval(m_pollIntervalMs);
}

void TailMonitoringManager::forceCheck(const ScintillaNext *editor) {
    if (editor && m_monitored.contains(editor)) {
        checkEditorFile(editor);
    }
}

void TailMonitoringManager::onHeartbeatTimer() {
    const auto keys = m_monitored.keys();
    for (const QObject *key : keys) {
        checkEditorFile(key);
    }
}

void TailMonitoringManager::onFileSystemChanged(const QString &path) {
    if (QFile::exists(path)) {
        (void)m_fileWatcher->addPath(path);
    } else if (const QString parentDir = QFileInfo(path).dir().absolutePath(); m_watchedDirRefs.contains(parentDir)) {
        m_pendingRearmDirs.insert(parentDir);
        m_rearmTimer->start(kRearmDelayMs);
    }

    const auto keys = m_monitored.keys();
    for (const QObject *key : keys) {
        if (m_monitored.value(key).filePath == path) {
            checkEditorFile(key);
        }
    }
}

void TailMonitoringManager::onDirectoryChanged(const QString &dirPath) {
    if (!m_watchedDirRefs.contains(dirPath)) {
        return;
    }
    m_pendingRearmDirs.insert(dirPath);
    m_rearmTimer->start(kRearmDelayMs);
}

void TailMonitoringManager::onRearmWatchesTimeout() {
    const QSet<QString> dirs = m_pendingRearmDirs;
    m_pendingRearmDirs.clear();

    const QStringList watchedFiles = m_fileWatcher->files();
    const auto keys = m_monitored.keys();
    for (const QObject *key : keys) {
        const auto state = m_monitored.value(key);
        if (!dirs.isEmpty() && !dirs.contains(state.parentDir)) {
            continue;
        }
        if (QFile::exists(state.filePath) && !watchedFiles.contains(state.filePath) &&
            static_cast<int>(m_watchedFileRefs.size() + m_watchedDirRefs.size()) <= kMaxWatchedPaths) {
            (void)m_fileWatcher->addPath(state.filePath);
        }
        checkEditorFile(key);
    }
}

void TailMonitoringManager::onEditorDestroyed(const QObject *obj) {
    detachMonitoredEditor(obj, false);
}

void TailMonitoringManager::checkEditorFile(const QObject *editorKey) {
    if (!editorKey || !m_monitored.contains(editorKey)) {
        return;
    }

    auto &state = m_monitored[editorKey];
    ScintillaNext *const editor = state.editor.data();
    if (!editor) {
        detachMonitoredEditor(editorKey, false);
        return;
    }
    QFileInfo const info(state.filePath);
    if (!info.exists()) {
        return;
    }

    const qint64 currentSize = info.size();
    const QDateTime currentMtime = info.lastModified();

    if (currentSize == state.lastSize && currentMtime == state.lastModified) {
        return;
    }

    if (currentSize < state.lastSize || (currentSize - state.lastSize > m_maxChunkBytes)) {
        state.lastSize = 0;
        state.lastModified = currentMtime;
        editor->setReadOnly(false);
        editor->reload();
        if (m_readOnlyLock) {
            editor->setReadOnly(true);
        }
        state.lastSize = info.size();
        if (state.autoScrollToEnd) {
            editor->gotoLine(editor->lineCount());
            editor->scrollCaret();
        }
        emit fileRotatedOrTruncated(editor);
        emit statusMessage(tr("Tail: File rotated or truncated, reloaded (%1)").arg(info.fileName()));
        return;
    }

    QFile file(state.filePath);
    if (file.open(QIODevice::ReadOnly) && file.seek(state.lastSize)) {
        const QByteArray newBytes = file.readAll();
        file.close();

        if (!newBytes.isEmpty()) {
            const sptr_t beforeLines = editor->lineCount();
            editor->setReadOnly(false);
            editor->appendText(newBytes.length(), newBytes.constData());
            if (m_readOnlyLock) {
                editor->setReadOnly(true);
            }

            state.lastSize = currentSize;
            state.lastModified = currentMtime;

            const int addedLines = static_cast<int>(editor->lineCount() - beforeLines);

            if (state.autoScrollToEnd) {
                editor->gotoLine(editor->lineCount());
                editor->scrollCaret();
            }

            emit fileTailed(editor, newBytes.length(), addedLines);
            emit statusMessage(tr("Tail: +%1 lines streamed (%2 bytes)").arg(addedLines).arg(newBytes.length()));
        }
    }
}
