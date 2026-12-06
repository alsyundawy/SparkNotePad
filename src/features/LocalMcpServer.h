#pragma once
/*
 * This file is part of SparkNotePad.
 *
 * Local Read-Only Model Context Protocol (MCP) Server Interface.
 * Allows local AI assistants (Claude, Cursor, Ollama) to inspect open editor tabs.
 * Strictly loopback-only (127.0.0.1), token-authenticated, and read-only.
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef LOCALMCPSERVER_H
#define LOCALMCPSERVER_H

#include <QByteArray>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>

class EditorManager;

class LocalMcpServer : public QObject {
    Q_OBJECT

public:
    static constexpr qsizetype kMaxRequestBytes = 1024LL * 1024LL;
    static constexpr int kDefaultReadMaxBytes = 65536;
    static constexpr int kAllowedMaxReadBytes = 262144;

    explicit LocalMcpServer(EditorManager *editorManager, QObject *parent = nullptr);
    ~LocalMcpServer() override;

    bool start(quint16 targetPort = 0);
    void stop();
    bool isRunning() const;
    quint16 port() const;
    const QString &authToken() const;

    [[nodiscard]] bool isTokenValid(const QString &presentedToken) const;
    static int clampReadMaxBytes(int requestedBytes);

private slots:
    void onNewConnection();
    void onClientReadyRead();
    void onClientDisconnected();

private:
    QByteArray processJsonRpcRequest(const QByteArray &requestData, const QString &headerToken = QString());
    QJsonObject handleRpcMethod(const QString &method, const QJsonObject &params, const QJsonValue &id);
    static QJsonObject handleInitialize();
    static QJsonObject handleToolsList();
    QJsonObject handleToolCall(const QString &toolName, const QJsonObject &arguments);
    QJsonObject callListOpenTabs();
    QJsonObject callReadActiveTab(const QJsonObject &arguments);
    static QByteArray buildErrorResponse(const QJsonValue &id, int code, const QString &message);

    EditorManager *editorManager;
    QTcpServer *tcpServer;
    QString token;
    QHash<QTcpSocket *, QByteArray> clientBuffers;
};

#endif  // LOCALMCPSERVER_H
