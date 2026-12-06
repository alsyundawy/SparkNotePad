#pragma once
/*
 * SparkNotePad Local MCP Server Security Tests (ADD-155-04)
 * Verifies token authentication, framing/size bounds, and max_bytes clamping.
 */

#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QTcpSocket>
#include <QTest>

#include "features/LocalMcpServer.h"

class TestLocalMcpServer : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testLoopbackSocketAuthFramingAndOversizeCap() {
        LocalMcpServer server(nullptr);
        QVERIFY(!server.authToken().isEmpty());
        QVERIFY(server.start(0));
        const quint16 port = server.port();
        QVERIFY(port > 0);

        const auto sendAndReceive = [port](const QByteArray &payload) -> QByteArray {
            QTcpSocket client;
            client.connectToHost(QHostAddress::LocalHost, port);
            if (!QTest::qWaitFor([&client] { return client.state() == QAbstractSocket::ConnectedState; }, 1000)) {
                return {};
            }
            client.write(payload);
            client.flush();
            if (!QTest::qWaitFor([&client] { return client.bytesAvailable() > 0; }, 1000)) {
                return {};
            }
            const QByteArray resp = client.readAll();
            client.disconnectFromHost();
            return resp;
        };

        // 1. Missing token via raw NDJSON frame -> must reject (-32001)
        const QByteArray unauthReply = sendAndReceive("{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"tools/list\"}\n");
        QVERIFY(!unauthReply.isEmpty());
        const QJsonObject unauthObj = QJsonDocument::fromJson(unauthReply.trimmed()).object();
        QCOMPARE(unauthObj.value(QStringLiteral("error")).toObject().value(QStringLiteral("code")).toInt(), -32001);

        // 2. Wrong Bearer token -> must reject (-32001)
        const QByteArray badBody = R"({"jsonrpc":"2.0","id":2,"method":"initialize"})";
        const QByteArray badHttp =
            QStringLiteral(
                "POST / HTTP/1.1\r\nHost: 127.0.0.1:%1\r\nAuthorization: Bearer wrong-token\r\nContent-Length: "
                "%2\r\n\r\n")
                .arg(port)
                .arg(badBody.size())
                .toUtf8() +
            badBody;
        const QByteArray badReply = sendAndReceive(badHttp);
        QVERIFY(badReply.contains("401 Unauthorized"));
        const qsizetype badSep = badReply.indexOf("\r\n\r\n");
        const QJsonObject badObj = QJsonDocument::fromJson(badReply.mid(badSep + 4).trimmed()).object();
        QCOMPARE(badObj.value(QStringLiteral("error")).toObject().value(QStringLiteral("code")).toInt(), -32001);

        // 3. Valid HTTP Bearer token -> must return tools/initialize result cleanly
        const QByteArray okBody = R"({"jsonrpc":"2.0","id":3,"method":"initialize"})";
        const QByteArray okHttp =
            QStringLiteral(
                "POST / HTTP/1.1\r\nHost: 127.0.0.1:%1\r\nAuthorization: Bearer %2\r\nContent-Length: %3\r\n\r\n")
                .arg(port)
                .arg(server.authToken())
                .arg(okBody.size())
                .toUtf8() +
            okBody;
        const QByteArray okReply = sendAndReceive(okHttp);
        QVERIFY(okReply.contains("200 OK"));
        QVERIFY(okReply.contains("SparkNotePad-MCP"));

        // 4. Valid auth_token in NDJSON payload
        const QByteArray okJson = QStringLiteral(R"({"jsonrpc":"2.0","id":4,"method":"tools/list","auth_token":"%1"})")
                                      .arg(server.authToken())
                                      .toUtf8() +
                                  "\n";
        const QByteArray okJsonReply = sendAndReceive(okJson);
        const QJsonObject listObj = QJsonDocument::fromJson(okJsonReply.trimmed()).object();
        QVERIFY(listObj.contains(QStringLiteral("result")));

        // 5. Verify max_bytes clamping bounds (0/negative -> default, >262144 -> 262144)
        QCOMPARE(LocalMcpServer::clampReadMaxBytes(-5), LocalMcpServer::kDefaultReadMaxBytes);
        QCOMPARE(LocalMcpServer::clampReadMaxBytes(0), LocalMcpServer::kDefaultReadMaxBytes);
        QCOMPARE(LocalMcpServer::clampReadMaxBytes(128), 128);
        QCOMPARE(LocalMcpServer::clampReadMaxBytes(99999999), LocalMcpServer::kAllowedMaxReadBytes);

        // 6. Oversized payload past 1 MiB cap must reject with -32600
        const QByteArray huge(LocalMcpServer::kMaxRequestBytes + 32, 'x');
        const QByteArray hugeReply = sendAndReceive(huge);
        QVERIFY(hugeReply.contains("-32600"));

        server.stop();
    }
};
