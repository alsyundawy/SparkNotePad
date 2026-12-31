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
#include <QList>
#include <QObject>
#include <QString>
#include <QTcpServer>
#include <QTcpSocket>

#include <functional>

struct McpTabSnapshot {
    QString name;
    QString path;
    bool isSaved = false;
    qint64 lines = 0;
    qint64 length = 0;
};

class LocalMcpServer : public QObject {
    Q_OBJECT

public:
    static constexpr qsizetype kMaxRequestBytes = 1024LL * 1024LL;
    static constexpr int kDefaultReadMaxBytes = 65536;
    static constexpr int kAllowedMaxReadBytes = 262144;
    static constexpr int kMaxConcurrentClients = 16;

    using ListTabsCallback = std::function<QList<McpTabSnapshot>()>;
    using ReadActiveTabCallback = std::function<QByteArray()>;

    explicit LocalMcpServer(QObject *parent = nullptr);
    ~LocalMcpServer() override;

    void setTabProviders(ListTabsCallback listTabs, ReadActiveTabCallback readActiveTab);

    bool start(quint16 targetPort = 0);
    void stop();
    [[nodiscard]] bool isRunning() const;
    [[nodiscard]] quint16 port() const;
    [[nodiscard]] const QString &authToken() const;
    void regenerateToken();

    [[nodiscard]] bool isTokenValid(const QString &presentedToken) const;
    static int clampReadMaxBytes(int requestedBytes);

signals:
    void stateChanged();

private slots:
    void onNewConnection();
    void onClientReadyRead();
    void onClientDisconnected();

private:
    QByteArray processJsonRpcRequest(const QByteArray &requestData, const QString &headerToken = QString(),
                                     bool *outUnauthorized = nullptr);
    QJsonObject handleRpcMethod(const QString &method, const QJsonObject &params, const QJsonValue &id);
    static QJsonObject handleInitialize();
    static QJsonObject handleToolsList();
    QJsonObject handleToolCall(const QString &toolName, const QJsonObject &arguments);
    QJsonObject callListOpenTabs();
    QJsonObject callReadActiveTab(const QJsonObject &arguments);
    static QByteArray buildErrorResponse(const QJsonValue &id, int code, const QString &message);

    ListTabsCallback listTabsProvider;
    ReadActiveTabCallback readActiveTabProvider;
    QTcpServer *tcpServer;
    QString token;
    QHash<QTcpSocket *, QByteArray> clientBuffers;
};

#endif  // LOCALMCPSERVER_H
