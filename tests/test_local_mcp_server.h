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

#include "ApplicationSettings.h"
#include "features/LocalMcpServer.h"
#include "sparknotepad/version.h"

class TestLocalMcpServer : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testDefaultSettingsDisabledAndSafe() {
        const ApplicationSettings settings;
        QCOMPARE(settings.mcpServerEnabled(), false);
        QCOMPARE(settings.mcpServerPort(), 0);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testLoopbackSocketAuthFramingAndOversizeCap() {
        LocalMcpServer server;
        server.setTabProviders(
            []() {
                QList<McpTabSnapshot> tabs;
                tabs.append({QStringLiteral("main.cpp"), QStringLiteral("/tmp/main.cpp"), true, 12, 256});
                return tabs;
            },
            []() { return QByteArrayLiteral("hello_world_mcp_active_content"); });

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

        // 4b. Verify decoupled tab providers: list_open_tabs & read_active_tab max_bytes clamp
        const QByteArray tabsReq =
            QStringLiteral(
                R"({"jsonrpc":"2.0","id":41,"method":"tools/call","params":{"name":"list_open_tabs"},"auth_token":"%1"})")
                .arg(server.authToken())
                .toUtf8() +
            "\n";
        const QByteArray tabsReply = sendAndReceive(tabsReq);
        QVERIFY(tabsReply.contains("main.cpp"));

        const QByteArray readReq =
            QStringLiteral(
                R"({"jsonrpc":"2.0","id":42,"method":"tools/call","params":{"name":"read_active_tab","arguments":{"max_bytes":5}},"auth_token":"%1"})")
                .arg(server.authToken())
                .toUtf8() +
            "\n";
        const QByteArray readReply = sendAndReceive(readReq);
        QVERIFY(readReply.contains(R"("text":"hello")"));
        QVERIFY(!readReply.contains("mcp_active_content"));

        // 4c. Verify Bearer token rotation invalidates prior token immediately
        const QString oldToken = server.authToken();
        server.regenerateToken();
        QVERIFY(server.authToken() != oldToken);
        const QByteArray staleReq =
            QStringLiteral(R"({"jsonrpc":"2.0","id":43,"method":"tools/list","auth_token":"%1"})")
                .arg(oldToken)
                .toUtf8() +
            "\n";
        const QByteArray staleReply = sendAndReceive(staleReq);
        QVERIFY(staleReply.contains("-32001"));

        // 4d. Verify DNS rebinding defense rejects non-loopback HTTP Host header
        const QByteArray evilHostBody = R"({"jsonrpc":"2.0","id":44,"method":"initialize"})";
        const QByteArray evilHostHttp = QStringLiteral(
                                            "POST / HTTP/1.1\r\nHost: evil.example.com:%1\r\nAuthorization: Bearer "
                                            "%2\r\nContent-Length: %3\r\n\r\n")
                                            .arg(port)
                                            .arg(server.authToken())
                                            .arg(evilHostBody.size())
                                            .toUtf8() +
                                        evilHostBody;
        const QByteArray evilHostReply = sendAndReceive(evilHostHttp);
        QVERIFY(evilHostReply.contains("403 Forbidden"));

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

        // 7. Regression: Document content containing "-32001" must still return HTTP 200 OK (not 401)
        LocalMcpServer contentServer;
        contentServer.setTabProviders(
            []() {
                QList<McpTabSnapshot> tabs;
                tabs.append({QStringLiteral("notes.txt"), QStringLiteral("/tmp/notes.txt"), true, 1, 24});
                return tabs;
            },
            []() { return QByteArrayLiteral("Sample error code -32001 in file"); });
        QVERIFY(contentServer.start(0));
        const quint16 cPort = contentServer.port();
        const QByteArray readHttpBody =
            R"({"jsonrpc":"2.0","id":45,"method":"tools/call","params":{"name":"read_active_tab","arguments":{"max_bytes":128}}})";
        const QByteArray readHttpReq =
            QStringLiteral(
                "POST / HTTP/1.1\r\nHost: 127.0.0.1:%1\r\nAuthorization: Bearer %2\r\nContent-Length: %3\r\n\r\n")
                .arg(cPort)
                .arg(contentServer.authToken())
                .arg(readHttpBody.size())
                .toUtf8() +
            readHttpBody;
        QTcpSocket cClient;
        cClient.connectToHost(QHostAddress::LocalHost, cPort);
        QVERIFY(QTest::qWaitFor([&cClient] { return cClient.state() == QAbstractSocket::ConnectedState; }, 1000));
        cClient.write(readHttpReq);
        cClient.flush();
        QVERIFY(QTest::qWaitFor([&cClient] { return cClient.bytesAvailable() > 0; }, 1000));
        const QByteArray readHttpReply = cClient.readAll();
        cClient.disconnectFromHost();
        QVERIFY(readHttpReply.contains("200 OK"));
        QVERIFY(!readHttpReply.contains("401 Unauthorized"));
        QVERIFY(readHttpReply.contains("Sample error code -32001 in file"));

        // 8. Regression (v1.6.5): HTTP PUT/OPTIONS must return 405 Method Not Allowed,
        //    and notifications/initialized with valid Bearer token must return 202 Accepted.
        const QByteArray putHttpReq =
            QStringLiteral("PUT / HTTP/1.1\r\nHost: 127.0.0.1:%1\r\nContent-Length: 0\r\n\r\n").arg(cPort).toUtf8();
        QTcpSocket putClient;
        putClient.connectToHost(QHostAddress::LocalHost, cPort);
        QVERIFY(QTest::qWaitFor([&putClient] { return putClient.state() == QAbstractSocket::ConnectedState; }, 1000));
        putClient.write(putHttpReq);
        putClient.flush();
        QVERIFY(QTest::qWaitFor([&putClient] { return putClient.bytesAvailable() > 0; }, 1000));
        const QByteArray putReply = putClient.readAll();
        putClient.disconnectFromHost();
        QVERIFY(putReply.contains("405 Method Not Allowed"));

        const QByteArray notifBody = R"({"jsonrpc":"2.0","method":"notifications/initialized"})";
        const QByteArray notifHttpReq =
            QStringLiteral(
                "POST / HTTP/1.1\r\nHost: 127.0.0.1:%1\r\nAuthorization: Bearer %2\r\nContent-Length: %3\r\n\r\n")
                .arg(cPort)
                .arg(contentServer.authToken())
                .arg(notifBody.size())
                .toUtf8() +
            notifBody;
        QTcpSocket notifClient;
        notifClient.connectToHost(QHostAddress::LocalHost, cPort);
        QVERIFY(
            QTest::qWaitFor([&notifClient] { return notifClient.state() == QAbstractSocket::ConnectedState; }, 1000));
        notifClient.write(notifHttpReq);
        notifClient.flush();
        QVERIFY(QTest::qWaitFor([&notifClient] { return notifClient.bytesAvailable() > 0; }, 1000));
        const QByteArray notifReply = notifClient.readAll();
        notifClient.disconnectFromHost();
        QVERIFY(notifReply.contains("202 Accepted"));

        const QByteArray initCheckBody = R"({"jsonrpc":"2.0","id":46,"method":"initialize"})";
        const QByteArray initCheckReq =
            QStringLiteral(
                "POST / HTTP/1.1\r\nHost: 127.0.0.1:%1\r\nAuthorization: Bearer %2\r\nContent-Length: %3\r\n\r\n")
                .arg(cPort)
                .arg(contentServer.authToken())
                .arg(initCheckBody.size())
                .toUtf8() +
            initCheckBody;
        QTcpSocket initClient;
        initClient.connectToHost(QHostAddress::LocalHost, cPort);
        QVERIFY(QTest::qWaitFor([&initClient] { return initClient.state() == QAbstractSocket::ConnectedState; }, 1000));
        initClient.write(initCheckReq);
        initClient.flush();
        QVERIFY(QTest::qWaitFor([&initClient] { return initClient.bytesAvailable() > 0; }, 1000));
        const QByteArray initReply = initClient.readAll();
        initClient.disconnectFromHost();
        QVERIFY(initReply.contains(QByteArrayLiteral(APP_VERSION)));
        contentServer.stop();
    }
};
