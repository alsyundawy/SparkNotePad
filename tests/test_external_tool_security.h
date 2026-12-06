#pragma once
/*
 * SparkNotePad External Tool & Command Security Tests (ADD-155-03)
 * Verifies FreeBSD/Linux/macOS shell resolution (/bin/sh fallback),
 * ConfigIntegrityGuard shell bypass blocking, and POSIX quoting of $(...) variables.
 */

#include <QFile>
#include <QObject>
#include <QTemporaryDir>
#include <QTest>
#include <memory>

#include "ScintillaNext.h"
#include "utils/ConfigIntegrityGuard.h"
#include "utils/ExternalToolManager.h"

class TestExternalToolSecurity : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testConfigIntegrityGuardBlocksShellWrappersAndSubshells() {
        QString reason;
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("sudo ls"), &reason));
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("/usr/bin/sudo id"), &reason));
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("bash -c 'id'"), &reason));
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("/bin/sh -c 'whoami'"), &reason));
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("env sh -c 'ls'"), &reason));
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("echo $(id)"), &reason));
        QVERIFY(!ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("echo `id`"), &reason));

        // Safe tool invocations MUST remain allowed
        QVERIFY(ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("python3 \"/tmp/hello.py\""), &reason));
        QVERIFY(ConfigIntegrityGuard::isExternalCommandSafe(QStringLiteral("bash \"/tmp/build.sh\""), &reason));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testExpandVariablesEscapesMetacharactersInFilePath() {
        const QTemporaryDir tempDir;
        QVERIFY(tempDir.isValid());
        const QString craftedPath = tempDir.filePath(QStringLiteral("evil$(id)`uname`.py"));
        {
            QFile f(craftedPath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("print('ok')\n");
        }

        std::unique_ptr<ScintillaNext> editor(ScintillaNext::fromFile(craftedPath));
        QVERIFY(editor != nullptr);
        QVERIFY(editor->isFile());

        // Double-quoted template: $, `, \, " must be escaped so ConfigIntegrityGuard & shell see literal bytes
        const QString quotedExpanded =
            ExternalToolManager::expandVariables(QStringLiteral("python3 \"$(FULL_CURRENT_PATH)\""), editor.get());
        QVERIFY2(quotedExpanded.contains(QStringLiteral("\\$(id)")), qUtf8Printable(quotedExpanded));
        QVERIFY2(quotedExpanded.contains(QStringLiteral("\\`uname\\`")), qUtf8Printable(quotedExpanded));
        QString guardReason;
        QVERIFY2(ConfigIntegrityGuard::isExternalCommandSafe(quotedExpanded, &guardReason),
                 qUtf8Printable(guardReason));

        // Unquoted template: must wrap safely in single quotes
        const QString unquotedExpanded =
            ExternalToolManager::expandVariables(QStringLiteral("python3 $(FILE_NAME)"), editor.get());
        QVERIFY2(unquotedExpanded.startsWith(QStringLiteral("python3 '")), qUtf8Printable(unquotedExpanded));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testExecuteCommandRunsWithPosixShellFallback() {
#ifndef Q_OS_WIN
        QString errorOut;
        const bool ok =
            ExternalToolManager::executeCommand(QStringLiteral("true"), QStringLiteral("/tmp"), false, &errorOut);
        QVERIFY2(ok, qUtf8Printable(errorOut));
#else
        QVERIFY(true);
#endif
    }
};
