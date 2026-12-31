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

#include "LocalMcpServer.h"
#include "sparknotepad/version.h"

#include <QHostAddress>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>
#include <QUuid>
#include <algorithm>

namespace {
bool constantTimeEqual(const QByteArray &a, const QByteArray &b) {
    const qsizetype maxLen = std::max(a.size(), b.size());
    unsigned int diff = static_cast<unsigned int>(a.size() ^ b.size());
    for (qsizetype i = 0; i < maxLen; ++i) {
        const unsigned char ca = (i < a.size()) ? static_cast<unsigned char>(a.at(i)) : 0U;
        const unsigned char cb = (i < b.size()) ? static_cast<unsigned char>(b.at(i)) : 0U;
        diff |= static_cast<unsigned int>(ca ^ cb);
    }
    return diff == 0U;
}

bool isLoopbackHostHeader(const QByteArray &rawHost) {
    const QByteArray lower = rawHost.trimmed().toLower();
    if (lower.isEmpty()) {
        return true;
    }
    if (lower == "localhost" || lower.startsWith("localhost:")) {
        return true;
    }
    if (lower == "127.0.0.1" || lower.startsWith("127.0.0.1:")) {
        return true;
    }
    return lower == "[::1]" || lower.startsWith("[::1]:") || lower == "::1";
}

QByteArray wrapHttpResponse(int statusCode, const char *statusText, const QByteArray &jsonBody) {
    return QByteArrayLiteral("HTTP/1.1 ") + QByteArray::number(statusCode) + " " + statusText +
           "\r\nContent-Type: application/json\r\nContent-Length: " + QByteArray::number(jsonBody.size()) +
           "\r\nConnection: close\r\n\r\n" + jsonBody;
}
}  // namespace

LocalMcpServer::LocalMcpServer(QObject *parent)
    : QObject(parent), tcpServer(new QTcpServer(this)), token(QUuid::createUuid().toString(QUuid::WithoutBraces)) {
    connect(tcpServer, &QTcpServer::newConnection, this, &LocalMcpServer::onNewConnection);
}

LocalMcpServer::~LocalMcpServer() {
    stop();
}

void LocalMcpServer::setTabProviders(ListTabsCallback listTabs, ReadActiveTabCallback readActiveTab) {
    listTabsProvider = std::move(listTabs);
    readActiveTabProvider = std::move(readActiveTab);
}

bool LocalMcpServer::start(quint16 targetPort) {
    if (tcpServer->isListening()) {
        return true;
    }
    // Strictly loopback only (127.0.0.1)
    const bool ok = tcpServer->listen(QHostAddress::LocalHost, targetPort);
    if (ok) {
        emit stateChanged();
    }
    return ok;
}

void LocalMcpServer::stop() {
    clientBuffers.clear();
    if (tcpServer->isListening()) {
        tcpServer->close();
        emit stateChanged();
    }
}

bool LocalMcpServer::isRunning() const {
    return tcpServer && tcpServer->isListening();
}

quint16 LocalMcpServer::port() const {
    return tcpServer ? tcpServer->serverPort() : 0;
}

const QString &LocalMcpServer::authToken() const {
    return token;
}

void LocalMcpServer::regenerateToken() {
    token = QUuid::createUuid().toString(QUuid::WithoutBraces);
    emit stateChanged();
}

bool LocalMcpServer::isTokenValid(const QString &presentedToken) const {
    if (token.isEmpty() || presentedToken.isEmpty()) {
        return false;
    }
    return constantTimeEqual(presentedToken.toUtf8(), token.toUtf8());
}

int LocalMcpServer::clampReadMaxBytes(int requestedBytes) {
    if (requestedBytes <= 0) {
        return kDefaultReadMaxBytes;
    }
    return std::clamp(requestedBytes, 1, kAllowedMaxReadBytes);
}

QByteArray LocalMcpServer::buildErrorResponse(const QJsonValue &id, int code, const QString &message) {
    QJsonObject errObj;
    errObj[QStringLiteral("jsonrpc")] = QStringLiteral("2.0");
    errObj[QStringLiteral("id")] = id;
    QJsonObject errDetails;
    errDetails[QStringLiteral("code")] = code;
    errDetails[QStringLiteral("message")] = message;
    errObj[QStringLiteral("error")] = errDetails;
    return QJsonDocument(errObj).toJson(QJsonDocument::Compact) + "\n";
}

void LocalMcpServer::onNewConnection() {
    while (tcpServer->hasPendingConnections()) {
        QTcpSocket *socket = tcpServer->nextPendingConnection();
        if (!socket) {
            continue;
        }

        if (clientBuffers.size() >= kMaxConcurrentClients) {
            socket->abort();
            socket->deleteLater();
            continue;
        }

        // Enforce strict loopback validation
        if (const QHostAddress peer = socket->peerAddress(); peer != QHostAddress::LocalHost &&
                                                             peer != QHostAddress(QStringLiteral("127.0.0.1")) &&
                                                             peer != QHostAddress(QStringLiteral("::1"))) {
            socket->abort();
            socket->deleteLater();
            continue;
        }

        clientBuffers.insert(socket, QByteArray());
        // Disconnect idle/stalled clients so slowloris connections cannot exhaust kMaxConcurrentClients
        constexpr int kClientIdleTimeoutMs = 10000;
        auto *idleTimer = new QTimer(socket);
        idleTimer->setSingleShot(true);
        idleTimer->setInterval(kClientIdleTimeoutMs);
        connect(idleTimer, &QTimer::timeout, this, [this, socket] {
            clientBuffers.remove(socket);
            socket->abort();
        });
        connect(socket, &QTcpSocket::readyRead, idleTimer, [idleTimer] { idleTimer->start(); });
        connect(socket, &QTcpSocket::disconnected, idleTimer, &QTimer::stop);
        idleTimer->start();

        connect(socket, &QTcpSocket::readyRead, this, &LocalMcpServer::onClientReadyRead);
        connect(socket, &QTcpSocket::disconnected, this, &LocalMcpServer::onClientDisconnected);
    }
}

void LocalMcpServer::onClientReadyRead() {
    auto *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket) {
        return;
    }

    QByteArray &buffer = clientBuffers[socket];
    buffer.append(socket->read(kMaxRequestBytes - buffer.size() + 1));

    if (buffer.size() > kMaxRequestBytes) {
        const QByteArray err = buildErrorResponse(QJsonValue::Null, -32600, QStringLiteral("Request too large"));
        socket->write(err);
        socket->flush();
        clientBuffers.remove(socket);
        socket->disconnectFromHost();
        return;
    }

    // Reject unsupported HTTP methods explicitly rather than falling through to NDJSON parsing
    if (buffer.startsWith("OPTIONS ") || buffer.startsWith("PUT ") || buffer.startsWith("DELETE ") ||
        buffer.startsWith("PATCH ") || buffer.startsWith("HEAD ")) {
        const QByteArray err = buildErrorResponse(QJsonValue::Null, -32600, QStringLiteral("Method not allowed"));
        socket->write(wrapHttpResponse(405, "Method Not Allowed", err));
        socket->flush();
        clientBuffers.remove(socket);
        socket->disconnectFromHost();
        return;
    }

    // Handle HTTP POST framing (with Authorization: Bearer <token> and loopback Host verification)
    if (buffer.startsWith("POST ") || buffer.startsWith("GET ")) {
        const qsizetype headerEnd = buffer.indexOf("\r\n\r\n");
        if (headerEnd < 0) {
            return;
        }

        const QByteArray headerBlock = buffer.left(headerEnd);
        const qsizetype bodyOffset = headerEnd + 4;
        QString bearerToken;
        QByteArray hostHeader;
        qsizetype contentLength = 0;

        for (const QByteArray &line : headerBlock.split('\n')) {
            const QByteArray trimmedLine = line.trimmed();
            const qsizetype colon = trimmedLine.indexOf(':');
            if (colon <= 0) {
                continue;
            }
            const QByteArray key = trimmedLine.left(colon).trimmed().toLower();
            const QByteArray val = trimmedLine.mid(colon + 1).trimmed();
            if (key == "host") {
                hostHeader = val;
            } else if (key == "authorization" && val.toLower().startsWith("bearer ")) {
                bearerToken = QString::fromUtf8(val.mid(7).trimmed());
            } else if (key == "transfer-encoding" && val.toLower().contains("chunked")) {
                const QByteArray err =
                    buildErrorResponse(QJsonValue::Null, -32600, QStringLiteral("Chunked encoding unsupported"));
                socket->write(wrapHttpResponse(501, "Not Implemented", err));
                socket->flush();
                clientBuffers.remove(socket);
                socket->disconnectFromHost();
                return;
            } else if (key == "content-length") {
                bool ok = false;
                const qsizetype parsed = val.toLongLong(&ok);
                if (!ok || parsed < 0 || bodyOffset > kMaxRequestBytes || parsed > kMaxRequestBytes - bodyOffset) {
                    const QByteArray err =
                        buildErrorResponse(QJsonValue::Null, -32600, QStringLiteral("Invalid Content-Length"));
                    socket->write(wrapHttpResponse(400, "Bad Request", err));
                    socket->flush();
                    clientBuffers.remove(socket);
                    socket->disconnectFromHost();
                    return;
                }
                contentLength = parsed;
            }
        }

        if (!isLoopbackHostHeader(hostHeader)) {
            const QByteArray err =
                buildErrorResponse(QJsonValue::Null, -32001, QStringLiteral("Forbidden non-loopback Host header"));
            socket->write(wrapHttpResponse(403, "Forbidden", err));
            socket->flush();
            clientBuffers.remove(socket);
            socket->disconnectFromHost();
            return;
        }

        if (buffer.size() < bodyOffset + contentLength) {
            return;
        }

        const QByteArray body = buffer.mid(bodyOffset, contentLength);
        buffer.remove(0, bodyOffset + contentLength);

        bool isUnauth = false;
        const QByteArray jsonResp = processJsonRpcRequest(body, bearerToken, &isUnauth);
        if (jsonResp.isEmpty() && !isUnauth) {
            socket->write(wrapHttpResponse(202, "Accepted", QByteArray()));
        } else {
            socket->write(wrapHttpResponse(isUnauth ? 401 : 200, isUnauth ? "Unauthorized" : "OK", jsonResp));
        }
        socket->flush();
        clientBuffers.remove(socket);
        socket->disconnectFromHost();
        return;
    }

    // Otherwise consume complete newline-delimited JSON-RPC frames (NDJSON)
    while (true) {
        const qsizetype nlPos = buffer.indexOf('\n');
        if (nlPos < 0) {
            break;
        }
        const QByteArray frame = buffer.left(nlPos).trimmed();
        buffer.remove(0, nlPos + 1);
        if (frame.isEmpty()) {
            continue;
        }
        const QByteArray responseData = processJsonRpcRequest(frame);
        if (!responseData.isEmpty()) {
            socket->write(responseData);
            socket->flush();
        }
    }
}

void LocalMcpServer::onClientDisconnected() {
    if (auto *socket = qobject_cast<QTcpSocket *>(sender())) {
        clientBuffers.remove(socket);
        socket->deleteLater();
    }
}

QByteArray LocalMcpServer::processJsonRpcRequest(const QByteArray &requestData, const QString &headerToken,
                                                 bool *outUnauthorized) {
    if (outUnauthorized != nullptr) {
        *outUnauthorized = false;
    }
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(requestData, &parseError);

    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        return buildErrorResponse(QJsonValue::Null, -32700, QStringLiteral("Parse error"));
    }

    const QJsonObject req = doc.object();
    const QJsonValue id = req.value(QStringLiteral("id"));
    const QJsonObject params = req.value(QStringLiteral("params")).toObject();

    QString presentedToken = headerToken;
    if (presentedToken.isEmpty()) {
        presentedToken = req.value(QStringLiteral("auth_token")).toString();
    }
    if (presentedToken.isEmpty()) {
        presentedToken = params.value(QStringLiteral("_auth_token")).toString();
    }

    if (!isTokenValid(presentedToken)) {
        if (outUnauthorized != nullptr) {
            *outUnauthorized = true;
        }
        return buildErrorResponse(id, -32001, QStringLiteral("Unauthorized: valid Bearer token required"));
    }

    const QString method = req.value(QStringLiteral("method")).toString();
    // MCP 2024-11-05 JSON-RPC notifications (no response expected)
    if (method.startsWith(QLatin1String("notifications/")) && (id.isUndefined() || id.isNull())) {
        return {};
    }
    const QJsonObject resp = handleRpcMethod(method, params, id);
    return QJsonDocument(resp).toJson(QJsonDocument::Compact) + "\n";
}

QJsonObject LocalMcpServer::handleInitialize() {
    QJsonObject result;
    result[QStringLiteral("protocolVersion")] = QStringLiteral("2024-11-05");
    QJsonObject serverInfo;
    serverInfo[QStringLiteral("name")] = QStringLiteral("SparkNotePad-MCP");
    serverInfo[QStringLiteral("version")] = QStringLiteral(APP_VERSION);
    result[QStringLiteral("serverInfo")] = serverInfo;

    QJsonObject capabilities;
    QJsonObject toolsCap;
    toolsCap[QStringLiteral("listChanged")] = false;
    capabilities[QStringLiteral("tools")] = toolsCap;
    result[QStringLiteral("capabilities")] = capabilities;
    return result;
}

QJsonObject LocalMcpServer::handleToolsList() {
    QJsonArray tools;

    // Tool 1: list_open_tabs
    QJsonObject t1;
    t1[QStringLiteral("name")] = QStringLiteral("list_open_tabs");
    t1[QStringLiteral("description")] = QStringLiteral("List all open document tabs in SparkNotePad");
    t1[QStringLiteral("inputSchema")] =
        QJsonObject{{QStringLiteral("type"), QStringLiteral("object")}, {QStringLiteral("properties"), QJsonObject{}}};
    tools.append(t1);

    // Tool 2: read_active_tab
    QJsonObject t2;
    t2[QStringLiteral("name")] = QStringLiteral("read_active_tab");
    t2[QStringLiteral("description")] = QStringLiteral("Read text content of the currently active editor tab");
    t2[QStringLiteral("inputSchema")] = QJsonObject{
        {QStringLiteral("type"), QStringLiteral("object")},
        {QStringLiteral("properties"),
         QJsonObject{{QStringLiteral("max_bytes"),
                      QJsonObject{{QStringLiteral("type"), QStringLiteral("integer")},
                                  {QStringLiteral("description"),
                                   QStringLiteral("Maximum bytes to read (1..262144, default: 65536)")}}}}}};
    tools.append(t2);

    QJsonObject result;
    result[QStringLiteral("tools")] = tools;
    return result;
}

QJsonObject LocalMcpServer::callListOpenTabs() {
    QJsonArray tabsArr;
    if (listTabsProvider) {
        for (const McpTabSnapshot &tab : listTabsProvider()) {
            QJsonObject tabObj;
            tabObj[QStringLiteral("name")] = tab.name;
            tabObj[QStringLiteral("path")] = tab.path;
            tabObj[QStringLiteral("is_saved")] = tab.isSaved;
            tabObj[QStringLiteral("lines")] = tab.lines;
            tabObj[QStringLiteral("length")] = tab.length;
            tabsArr.append(tabObj);
        }
    }
    QJsonObject result;
    QJsonArray contentArr;
    QJsonObject contentObj;
    contentObj[QStringLiteral("type")] = QStringLiteral("text");
    contentObj[QStringLiteral("text")] = QString::fromUtf8(QJsonDocument(tabsArr).toJson(QJsonDocument::Indented));
    contentArr.append(contentObj);
    result[QStringLiteral("content")] = contentArr;
    return result;
}

QJsonObject LocalMcpServer::callReadActiveTab(const QJsonObject &arguments) {
    QString textContent;
    if (readActiveTabProvider) {
        const int maxBytes =
            clampReadMaxBytes(arguments.value(QStringLiteral("max_bytes")).toInt(kDefaultReadMaxBytes));
        QByteArray raw = readActiveTabProvider();
        if (raw.size() > maxBytes) {
            raw.truncate(maxBytes);
        }
        textContent = QString::fromUtf8(raw);
    }

    QJsonObject result;
    QJsonArray contentArr;
    QJsonObject contentObj;
    contentObj[QStringLiteral("type")] = QStringLiteral("text");
    contentObj[QStringLiteral("text")] = textContent;
    contentArr.append(contentObj);
    result[QStringLiteral("content")] = contentArr;
    return result;
}

QJsonObject LocalMcpServer::handleToolCall(const QString &toolName, const QJsonObject &arguments) {
    if (toolName == QLatin1String("list_open_tabs")) {
        return callListOpenTabs();
    }
    if (toolName == QLatin1String("read_active_tab")) {
        return callReadActiveTab(arguments);
    }
    return {};
}

QJsonObject LocalMcpServer::handleRpcMethod(const QString &method, const QJsonObject &params, const QJsonValue &id) {
    QJsonObject resp;
    resp[QStringLiteral("jsonrpc")] = QStringLiteral("2.0");
    resp[QStringLiteral("id")] = id;

    if (method == QLatin1String("initialize")) {
        resp[QStringLiteral("result")] = handleInitialize();
        return resp;
    }

    if (method == QLatin1String("tools/list")) {
        resp[QStringLiteral("result")] = handleToolsList();
        return resp;
    }

    if (method == QLatin1String("tools/call")) {
        const QString toolName = params.value(QStringLiteral("name")).toString();
        const QJsonObject arguments = params.value(QStringLiteral("arguments")).toObject();
        const QJsonObject result = handleToolCall(toolName, arguments);
        if (!result.isEmpty()) {
            resp[QStringLiteral("result")] = result;
            return resp;
        }

        QJsonObject errDetails;
        errDetails[QStringLiteral("code")] = -32601;
        errDetails[QStringLiteral("message")] = QStringLiteral("Unknown tool: %1").arg(toolName);
        resp[QStringLiteral("error")] = errDetails;
        return resp;
    }

    QJsonObject errDetails;
    errDetails[QStringLiteral("code")] = -32601;
    errDetails[QStringLiteral("message")] = QStringLiteral("Method not found: %1").arg(method);
    resp[QStringLiteral("error")] = errDetails;
    return resp;
}
