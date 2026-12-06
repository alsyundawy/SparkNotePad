/*
 * This file is part of SparkNotePad.
 *
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 * ALSYUNDAWY IT SOLUTION <https://alsyundawy.com>
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "ConfigIntegrityGuard.h"
#include <QRegularExpression>
#include <QCoreApplication>
#include <QXmlStreamReader>
#include <algorithm>

namespace {
bool containsUnescapedCommandSubstitution(const QString &cmd) {
    bool inSingleQuote = false;
    bool inDoubleQuote = false;
    for (qsizetype i = 0; i < cmd.size(); ++i) {
        const QChar ch = cmd.at(i);
        if (ch == QLatin1Char('\\') && !inSingleQuote) {
            ++i;  // Skip escaped character (e.g. \$ or \` from quoted expansion)
            continue;
        }
        if (ch == QLatin1Char('\'') && !inDoubleQuote) {
            inSingleQuote = !inSingleQuote;
            continue;
        }
        if (ch == QLatin1Char('"') && !inSingleQuote) {
            inDoubleQuote = !inDoubleQuote;
            continue;
        }
        if (inSingleQuote) {
            continue;
        }
        if (ch == QLatin1Char('`')) {
            return true;
        }
        if (ch == QLatin1Char('$') && i + 1 < cmd.size() && cmd.at(i + 1) == QLatin1Char('(')) {
            return true;
        }
        if ((ch == QLatin1Char('<') || ch == QLatin1Char('>')) && i + 1 < cmd.size() &&
            cmd.at(i + 1) == QLatin1Char('(')) {
            return true;
        }
    }
    return false;
}

bool isXmlDepthSafe(const QByteArray &data, int maxDepth, QString *errorMsg) {
    QXmlStreamReader reader(data);
    int currentDepth = 0;
    while (!reader.atEnd()) {
        const QXmlStreamReader::TokenType token = reader.readNext();
        if (token == QXmlStreamReader::StartElement) {
            currentDepth++;
            if (currentDepth > maxDepth) {
                if (errorMsg) {
                    *errorMsg = QCoreApplication::translate(
                                    "ConfigIntegrityGuard",
                                    "XML nesting depth exceeded safe threshold of %1 levels (CVE-2026-16762).")
                                    .arg(maxDepth);
                }
                return false;
            }
        } else if (token == QXmlStreamReader::EndElement) {
            currentDepth--;
        }
    }
    if (reader.hasError()) {
        if (errorMsg) {
            *errorMsg = reader.errorString();
        }
        return false;
    }
    return true;
}
}  // namespace

bool ConfigIntegrityGuard::isExternalCommandSafe(const QString &commandLine, QString *rejectedReason) {
    const QString trimmed = commandLine.trimmed();
    if (trimmed.isEmpty()) {
        if (rejectedReason) {
            *rejectedReason = QCoreApplication::translate("ConfigIntegrityGuard", "Empty command string.");
        }
        return false;
    }

    if (trimmed.contains(QLatin1Char('\0')) || trimmed.contains(QLatin1Char('\n')) ||
        trimmed.contains(QLatin1Char('\r'))) {
        if (rejectedReason) {
            *rejectedReason = QCoreApplication::translate("ConfigIntegrityGuard",
                                                          "Multiline or NUL-byte control characters are blocked.");
        }
        return false;
    }

    // Reject path-prefixed or wrapped privilege escalation / Windows interpreter invocation (CVE-2026-48778 / 48800)
    static const QRegularExpression kBannedLeadingCommand(
        QStringLiteral("^(?:[\"']?(?:/[\\w./+-]+/)?(?:env(?:\\s+-[^\\s]+)*\\s+)?)?(?:[\"']?(?:/[\\w./+-]+/)?(?:sudo|"
                       "doas|su|pkexec|cmd\\.exe|powershell(?:\\.exe)?|pwsh(?:\\.exe)?))(?:\\s|$)"),
        QRegularExpression::CaseInsensitiveOption);
    if (const auto bannedMatch = kBannedLeadingCommand.match(trimmed); bannedMatch.hasMatch()) {
        if (rejectedReason) {
            *rejectedReason = QCoreApplication::translate(
                                  "ConfigIntegrityGuard",
                                  "Execution of interpreter/privilege escalation '%1' is blocked for security.")
                                  .arg(bannedMatch.captured(0).trimmed());
        }
        return false;
    }

    // Reject shell inline-script wrappers (bash -c, /bin/sh -c, env sh -c, zsh -lc)
    static const QRegularExpression kInlineShellWrapper(
        QStringLiteral(
            "(?:^|[;&|]\\s*)(?:(?:env\\s+)?(?:/[\\w./+-]+/)?(?:bash|zsh|dash|ksh|ash|sh))\\s+-[a-zA-Z]*c\\b"),
        QRegularExpression::CaseInsensitiveOption);
    if (kInlineShellWrapper.match(trimmed).hasMatch()) {
        if (rejectedReason) {
            *rejectedReason = QCoreApplication::translate(
                "ConfigIntegrityGuard", "Inline shell sub-interpreter execution (-c) is blocked for security.");
        }
        return false;
    }

    if (containsUnescapedCommandSubstitution(trimmed)) {
        if (rejectedReason) {
            *rejectedReason = QCoreApplication::translate(
                "ConfigIntegrityGuard", "Unescaped subshell or command substitution is blocked for security.");
        }
        return false;
    }

    // Check for suspicious direct shell chaining attempting pipe injection or destructive root erase
    if (static const QRegularExpression kDangerousChaining(
            QStringLiteral("(^|[;&|])\\s*(?:/[\\w./+-]+/)?(sudo|doas|pkexec|su|rm\\s+-rf\\s+/)\\b"),
            QRegularExpression::CaseInsensitiveOption);
        kDangerousChaining.match(trimmed).hasMatch()) {
        if (rejectedReason) {
            *rejectedReason =
                QCoreApplication::translate("ConfigIntegrityGuard", "Disallowed dangerous command sequence detected.");
        }
        return false;
    }

    return true;
}

bool ConfigIntegrityGuard::enforceSecureFilePermissions(const QString &filePath) {
    if (const QFileInfo fi(filePath); !fi.exists()) {
        return false;
    }

    // Set Owner Read & Write only (0600)
    const QFile::Permissions safePermissions = QFileDevice::ReadOwner | QFileDevice::WriteOwner;
    return QFile::setPermissions(filePath, safePermissions);
}

bool ConfigIntegrityGuard::verifyFileIntegrity(const QString &filePath, QString *errorMsg) {
    const QFileInfo fi(filePath);
    if (!fi.exists()) {
        if (errorMsg) {
            *errorMsg = QCoreApplication::translate("ConfigIntegrityGuard", "File does not exist: %1").arg(filePath);
        }
        return false;
    }

    // Check against canonical system targets to prevent symlink traversal attacks
    const QString canonical = fi.canonicalFilePath();
    static const QStringList kSensitiveSystemPaths = {QStringLiteral("/etc/passwd"), QStringLiteral("/etc/shadow"),
                                                      QStringLiteral("/etc/sudoers"), QStringLiteral("/bin/sh"),
                                                      QStringLiteral("/bin/bash")};

    if (const bool isSensitive = std::ranges::any_of(
            kSensitiveSystemPaths, [&canonical](const QString &sysPath) { return canonical == sysPath; });
        isSensitive) {
        if (errorMsg) {
            *errorMsg =
                QCoreApplication::translate("ConfigIntegrityGuard", "Attempted access to restricted system file: %1")
                    .arg(canonical);
        }
        return false;
    }

    // Enforce 0600 permissions if file is currently world-writable
    if (fi.permissions().testFlag(QFileDevice::WriteOther)) {
        enforceSecureFilePermissions(filePath);
    }

    return true;
}

bool ConfigIntegrityGuard::isPayloadStructureSafe(const QByteArray &data, int maxDepth, qint64 maxSizeBytes,
                                                  QString *errorMsg) {
    if (data.size() > maxSizeBytes) {
        if (errorMsg) {
            *errorMsg = QCoreApplication::translate("ConfigIntegrityGuard",
                                                    "Payload exceeds safe maximum size limit (%1 bytes).")
                            .arg(maxSizeBytes);
        }
        return false;
    }

    if (data.trimmed().startsWith('<')) {
        return isXmlDepthSafe(data, maxDepth, errorMsg);
    }

    return true;
}
