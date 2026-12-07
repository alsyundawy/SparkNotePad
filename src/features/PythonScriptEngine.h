#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry DS Alsyundawy (SparkNotePad Maintainer)
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef PYTHONSCRIPTENGINE_H
#define PYTHONSCRIPTENGINE_H

#include <QMetaType>
#include <QObject>
#include <QString>
#include <QStringList>
#include <functional>

class QProcess;
class QTimer;
class ScintillaNext;

struct PythonExecutionResult {
    bool success = false;
    int exitCode = -1;
    QString standardOutput;
    QString standardError;
    QString combinedOutput;
    QString errorMessage;
};
Q_DECLARE_METATYPE(PythonExecutionResult)

class PythonScriptTask : public QObject {
    Q_OBJECT

public:
    ~PythonScriptTask() override;

    bool isRunning() const;

public slots:
    void cancel();

signals:
    void finished(const PythonExecutionResult &result);

private:
    friend class PythonScriptEngine;
    PythonScriptTask(const QString &interpreter, const QStringList &args, const QByteArray &stdinPayload, int timeoutMs,
                     QObject *parent = nullptr);
    void start();
    void completeWithResult(const PythonExecutionResult &result);

    QString m_interpreter;
    QStringList m_args;
    QByteArray m_stdinPayload;
    int m_timeoutMs = 10000;
    QProcess *m_process = nullptr;
    QTimer *m_timeoutTimer = nullptr;
    bool m_finished = false;
    bool m_canceled = false;
};

class PythonScriptEngine {
public:
    static QString getPythonInterpreterPath();
    static QString getPythonVersion();
    static bool isPython313OrNewer();

    static PythonExecutionResult executeCode(const QString &pythonCode, const QStringList &arguments = QStringList());
    static PythonExecutionResult executeFile(const QString &scriptFilePath,
                                             const QStringList &arguments = QStringList());
    static bool executeInEditor(ScintillaNext *editor, bool replaceSelection, QString *outMessage = nullptr);

    static PythonScriptTask *startExecuteCodeAsync(const QString &pythonCode,
                                                   const QStringList &arguments = QStringList(),
                                                   QObject *parent = nullptr, int timeoutMs = 10000);
    static PythonScriptTask *startExecuteFileAsync(const QString &scriptFilePath,
                                                   const QStringList &arguments = QStringList(),
                                                   QObject *parent = nullptr, int timeoutMs = 15000);
    static PythonScriptTask *startExecuteInEditorAsync(
        ScintillaNext *editor, bool replaceSelection,
        std::function<void(bool ok, const QString &message)> onComplete = {}, int timeoutMs = 10000,
        QObject *parent = nullptr);
};

#endif  // PYTHONSCRIPTENGINE_H
