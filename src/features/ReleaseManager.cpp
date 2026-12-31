/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry DS Alsyundawy (SparkNotePad Maintainer)
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "ReleaseManager.h"
#include "../dialogs/UpdateDialog.h"
#include "../utils/NetworkSecurityPolicy.h"

#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDesktopServices>
#include <QUrl>
#include <QApplication>
#include <QDebug>
#include <QRegularExpression>
#include <QSettings>
#include <QSysInfo>

ReleaseManager &ReleaseManager::instance() {
    static ReleaseManager inst;
    return inst;
}

ReleaseManager::ReleaseManager(QObject *parent) : QObject(parent) {
    m_netManager = new QNetworkAccessManager(this);
}

QString ReleaseManager::currentVersion() {
#ifdef APP_VERSION
    return QString(APP_VERSION);
#else
    return QString("0.9.0");
#endif
}

bool ReleaseManager::isNewerVersion(const QString &latestVersion, const QString &currentVersionStr) {
    // Clean versions: strip 'v' or 'V'
    QString l = latestVersion.trimmed();
    if (l.startsWith("v", Qt::CaseInsensitive)) {
        l.remove(0, 1);
    }
    QString c = currentVersionStr.trimmed();
    if (c.startsWith("v", Qt::CaseInsensitive)) {
        c.remove(0, 1);
    }

    // Split components before pre-release identifiers (e.g. 1.0.0-beta1)
    QString const lCore = l.section('-', 0, 0);
    QString const cCore = c.section('-', 0, 0);

    QStringList lParts = lCore.split('.');
    QStringList cParts = cCore.split('.');

    const auto maxLen = static_cast<int>(qMax(lParts.size(), cParts.size()));
    for (int i = 0; i < maxLen; ++i) {
        int const lNum = (i < lParts.size()) ? lParts[i].toInt() : 0;
        int const cNum = (i < cParts.size()) ? cParts[i].toInt() : 0;
        if (lNum > cNum) {
            return true;
        }
        if (lNum < cNum) {
            return false;
        }
    }

    // If core numeric parts are equal, check pre-release tags
    bool const lHasPre = l.contains('-');
    if (const bool cHasPre = c.contains('-'); !lHasPre && cHasPre) {
        return true;  // Full release is newer than pre-release
    }

    return false;
}

void ReleaseManager::checkForUpdates(QWidget *parent, bool silent) {
    m_parentWidget = parent;
    m_silent = silent;

    if (NetworkSecurityPolicy::isOfflineModeEnabled()) {
        qInfo() << "[ReleaseManager] Check for updates suppressed: Strict Offline Mode is active.";
        return;
    }

    // Tier 1: Query unmetered updates.json containing full build matrix & force update policy
    const QUrl updateJsonUrl(
        QStringLiteral("https://raw.githubusercontent.com/alsyundawy/SparkNotePad/main/updates.json"));
    QNetworkRequest request(updateJsonUrl);
    request.setHeader(QNetworkRequest::UserAgentHeader, QString("SparkNotePad-App/%1").arg(currentVersion()));
    NetworkSecurityPolicy::applySecureTlsConfiguration(request);

    qInfo() << "[ReleaseManager] Checking for updates via unmetered updates.json:" << updateJsonUrl.toString();
    QNetworkReply *reply = m_netManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] { onUpdatesJsonFinished(reply); });
}

void ReleaseManager::onUpdatesJsonFinished(QNetworkReply *reply) {
    reply->deleteLater();

    const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (reply->error() != QNetworkReply::NoError || statusCode < 200 || statusCode >= 300) {
        qWarning() << "[ReleaseManager] Failed to fetch updates.json (HTTP" << statusCode << ":" << reply->errorString()
                   << "). Falling back to Tier 2 (GitHub REST API)...";
        queryGitHubApi();
        return;
    }

    constexpr qint64 kMaxJsonBytes = 10LL * 1024LL * 1024LL;
    const QByteArray data = reply->read(kMaxJsonBytes + 1);
    if (data.size() > kMaxJsonBytes) {
        qWarning() << "[ReleaseManager] updates.json response exceeded 10 MiB safety cap.";
        queryGitHubApi();
        return;
    }
    QJsonParseError parseErr;
    const QJsonDocument doc = QJsonDocument::fromJson(data, &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "[ReleaseManager] Failed to parse updates.json:" << parseErr.errorString()
                   << ". Falling back to Tier 2 (GitHub REST API)...";
        queryGitHubApi();
        return;
    }

    const QJsonObject rootObj = doc.object();
    const QJsonObject updatesObj = rootObj.value(QStringLiteral("updates")).toObject();

    // Select optimal target build matching current OS and hardware architecture
    QString targetKey;
#ifdef Q_OS_MACOS
    const QString arch = QSysInfo::currentCpuArchitecture().toLower();
    if (arch.contains(QStringLiteral("arm")) || arch.contains(QStringLiteral("aarch64"))) {
        targetKey = QStringLiteral("macos-arm64");
    } else {
        targetKey = QStringLiteral("macos-x64");
    }
#elif defined(Q_OS_LINUX)
    const QString arch = QSysInfo::currentCpuArchitecture().toLower();
    if (arch.contains(QStringLiteral("arm")) || arch.contains(QStringLiteral("aarch64"))) {
        targetKey = QStringLiteral("linux-deb-arm64");
    } else {
        targetKey = QStringLiteral("linux-deb-x64");
    }
#elif defined(Q_OS_FREEBSD)
    const QString arch = QSysInfo::currentCpuArchitecture().toLower();
    if (arch.contains(QStringLiteral("arm")) || arch.contains(QStringLiteral("aarch64"))) {
        targetKey = QStringLiteral("freebsd-arm64");
    } else {
        targetKey = QStringLiteral("freebsd-x64");
    }
#else
    targetKey = QStringLiteral("linux");
#endif

    QJsonObject platformObj = updatesObj.value(targetKey).toObject();
    if (platformObj.isEmpty()) {
#ifdef Q_OS_MACOS
        platformObj = updatesObj.value(QStringLiteral("macos")).toObject();
#elif defined(Q_OS_FREEBSD)
        platformObj = updatesObj.value(QStringLiteral("freebsd")).toObject();
        if (platformObj.isEmpty()) {
            platformObj = updatesObj.value(QStringLiteral("linux")).toObject();
        }
#else
        platformObj = updatesObj.value(QStringLiteral("linux")).toObject();
#endif
    }

    QString latestVer = platformObj.value(QStringLiteral("latest-version")).toString().trimmed();
    if (latestVer.isEmpty()) {
        latestVer = rootObj.value(QStringLiteral("latest-version")).toString().trimmed();
    }

    const bool forceGlobal = rootObj.value(QStringLiteral("force-update")).toBool() ||
                             rootObj.value(QStringLiteral("mandatory")).toBool() ||
                             rootObj.value(QStringLiteral("mandatory-update")).toBool();
    const bool forcePlatform = platformObj.value(QStringLiteral("force-update")).toBool() ||
                               platformObj.value(QStringLiteral("mandatory")).toBool() ||
                               platformObj.value(QStringLiteral("mandatory-update")).toBool();
    const bool isMandatory = forceGlobal || forcePlatform;

    ReleaseInfo info;
    info.versionTag =
        latestVer.startsWith(QLatin1Char('v'), Qt::CaseInsensitive) ? latestVer : QStringLiteral("v%1").arg(latestVer);
    info.releaseName = rootObj.value(QStringLiteral("title")).toString();
    if (info.releaseName.isEmpty()) {
        info.releaseName = QStringLiteral("SparkNotePad %1").arg(info.versionTag);
    }
    info.releaseNotes = rootObj.value(QStringLiteral("description")).toString();
    const QUrl parsedHtmlUrl(platformObj.value(QStringLiteral("open-url")).toString().trimmed());
    const QUrl fallbackHtmlUrl(rootObj.value(QStringLiteral("open-url")).toString().trimmed());
    if (parsedHtmlUrl.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) == 0 &&
        NetworkSecurityPolicy::isSafeUriScheme(parsedHtmlUrl)) {
        info.htmlUrl = parsedHtmlUrl.toString();
    } else if (fallbackHtmlUrl.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) == 0 &&
               NetworkSecurityPolicy::isSafeUriScheme(fallbackHtmlUrl)) {
        info.htmlUrl = fallbackHtmlUrl.toString();
    }
    const QUrl parsedDownloadUrl(platformObj.value(QStringLiteral("download-url")).toString().trimmed());
    if (parsedDownloadUrl.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) == 0 &&
        NetworkSecurityPolicy::isSafeUriScheme(parsedDownloadUrl)) {
        info.downloadUrl = parsedDownloadUrl.toString();
    }
    info.publishedAt = rootObj.value(QStringLiteral("release-date")).toString();
    info.isPrerelease = false;
    info.isMandatory = isMandatory;

    const QString curVer = currentVersion();
    const bool updateAvail = isNewerVersion(info.versionTag, curVer);

    emit updateCheckFinished(updateAvail, info);

    if (updateAvail) {
        if (m_parentWidget) {
            UpdateDialog::showUpdateAvailable(m_parentWidget, curVer, info);
        }
    } else {
        if (!m_silent && m_parentWidget) {
            UpdateDialog::showUpToDate(m_parentWidget, curVer);
        }
    }
}

void ReleaseManager::queryGitHubApi() {
    QUrl const apiUrl("https://api.github.com/repos/alsyundawy/SparkNotePad/releases/latest");
    QNetworkRequest request(apiUrl);
    request.setHeader(QNetworkRequest::UserAgentHeader, QString("SparkNotePad-App/%1").arg(currentVersion()));
    request.setRawHeader("Accept", "application/vnd.github.v3+json");

    // ETag caching to avoid burning rate limits
    const QSettings settings;
    if (const QString cachedEtag = settings.value(QStringLiteral("ReleaseManager/LatestETag")).toString();
        !cachedEtag.isEmpty()) {
        request.setRawHeader("If-None-Match", cachedEtag.toUtf8());
    }

    // Security: CVE-2026-95620 & CVE-2025-14575 mitigations
    NetworkSecurityPolicy::applySecureTlsConfiguration(request);

    qInfo() << "[ReleaseManager] Checking for updates via Tier 2 (GitHub API):" << apiUrl.toString();
    QNetworkReply *reply = m_netManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply] { onReplyFinished(reply); });
}

void ReleaseManager::onReplyFinished(QNetworkReply *reply) {
    reply->deleteLater();

    const int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    // 1. HTTP 304 Not Modified: Cache is fresh, no rate limit consumed, app is up-to-date
    if (statusCode == 304) {
        qInfo() << "[ReleaseManager] Release check returned 304 Not Modified. App is up-to-date.";
        emit updateCheckFinished(false, ReleaseInfo{});
        if (!m_silent && m_parentWidget) {
            UpdateDialog::showUpToDate(m_parentWidget, currentVersion());
        }
        return;
    }

    // 2. HTTP 403 (Rate limit exceeded) or other network failure -> Fall back to unmetered web redirect
    if (statusCode == 403 || reply->error() == QNetworkReply::ContentAccessDenied ||
        reply->error() != QNetworkReply::NoError) {
        qWarning() << "[ReleaseManager] GitHub REST API rate limit hit or error (HTTP" << statusCode << ":"
                   << reply->errorString() << "). Activating unmetered GitHub web redirect fallback...";
        triggerWebFallback();
        return;
    }

    // 3. Cache ETag if provided by GitHub
    if (const QByteArray etag = reply->rawHeader("ETag"); !etag.isEmpty()) {
        QSettings settings;
        settings.setValue(QStringLiteral("ReleaseManager/LatestETag"), QString::fromUtf8(etag));
    }

    constexpr qint64 kMaxJsonBytes = 10LL * 1024LL * 1024LL;
    QByteArray const data = reply->read(kMaxJsonBytes + 1);
    if (data.size() > kMaxJsonBytes) {
        qWarning() << "[ReleaseManager] GitHub API JSON response exceeded 10 MiB safety cap.";
        triggerWebFallback();
        return;
    }
    QJsonParseError parseErr;
    QJsonDocument const doc = QJsonDocument::fromJson(data, &parseErr);
    if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "[ReleaseManager] Failed to parse JSON response:" << parseErr.errorString()
                   << ". Falling back to web redirect...";
        triggerWebFallback();
        return;
    }

    QJsonObject const obj = doc.object();
    ReleaseInfo info;
    info.versionTag = obj.value("tag_name").toString().trimmed();
    info.releaseName = obj.value("name").toString().trimmed();
    info.releaseNotes = obj.value("body").toString();
    const QUrl apiHtmlUrl(obj.value("html_url").toString().trimmed());
    if (apiHtmlUrl.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) == 0 &&
        NetworkSecurityPolicy::isSafeUriScheme(apiHtmlUrl)) {
        info.htmlUrl = apiHtmlUrl.toString();
    }
    info.publishedAt = obj.value("published_at").toString();
    info.isPrerelease = obj.value("prerelease").toBool();

    QString const curVer = currentVersion();
    bool const updateAvail = isNewerVersion(info.versionTag, curVer);

    emit updateCheckFinished(updateAvail, info);

    if (updateAvail) {
        if (m_parentWidget) {
            UpdateDialog::showUpdateAvailable(m_parentWidget, curVer, info);
        }
    } else {
        if (!m_silent && m_parentWidget) {
            UpdateDialog::showUpToDate(m_parentWidget, curVer);
        }
    }
}

void ReleaseManager::triggerWebFallback() {
    QUrl const webUrl("https://github.com/alsyundawy/SparkNotePad/releases/latest");
    QNetworkRequest request(webUrl);
    request.setHeader(QNetworkRequest::UserAgentHeader, QString("SparkNotePad-App/%1").arg(currentVersion()));
    NetworkSecurityPolicy::applySecureTlsConfiguration(request);

    qInfo() << "[ReleaseManager] Triggering unmetered web redirect fallback via:" << webUrl.toString();
    QNetworkReply *fallbackReply = m_netManager->get(request);
    connect(fallbackReply, &QNetworkReply::finished, this,
            [this, fallbackReply] { onFallbackReplyFinished(fallbackReply); });
}

void ReleaseManager::onFallbackReplyFinished(QNetworkReply *reply) {
    reply->deleteLater();

    // Check redirect target or final redirected URL
    QUrl targetUrl = reply->attribute(QNetworkRequest::RedirectionTargetAttribute).toUrl();
    if (targetUrl.isEmpty()) {
        targetUrl = reply->url();
    }

    QString const fullUrl = targetUrl.toString();
    static const QRegularExpression tagRegex(QStringLiteral("tag/(v?[0-9]+\\.[0-9]+(?:\\.[0-9]+)?)"));
    auto match = tagRegex.match(fullUrl);

    if (!match.hasMatch()) {
        const QByteArray locHeader = reply->rawHeader("Location");
        if (!locHeader.isEmpty()) {
            match = tagRegex.match(QString::fromUtf8(locHeader));
        }
    }

    if (match.hasMatch()) {
        const QString versionTag = match.captured(1);
        qInfo() << "[ReleaseManager] Unmetered web fallback successfully resolved latest release tag:" << versionTag;

        ReleaseInfo info;
        info.versionTag = versionTag;
        info.releaseName = QStringLiteral("SparkNotePad %1").arg(versionTag);
        info.releaseNotes = tr("SparkNotePad %1 is available on GitHub.").arg(versionTag);
        info.htmlUrl = QStringLiteral("https://github.com/alsyundawy/SparkNotePad/releases/tag/%1").arg(versionTag);
        info.isPrerelease = false;

        const QString curVer = currentVersion();
        const bool updateAvail = isNewerVersion(info.versionTag, curVer);

        emit updateCheckFinished(updateAvail, info);

        if (updateAvail) {
            if (m_parentWidget) {
                UpdateDialog::showUpdateAvailable(m_parentWidget, curVer, info);
            }
        } else {
            if (!m_silent && m_parentWidget) {
                UpdateDialog::showUpToDate(m_parentWidget, curVer);
            }
        }
        return;
    }

    qWarning() << "[ReleaseManager] Web fallback failed or could not parse tag from URL:" << fullUrl;
    if (!m_silent && m_parentWidget) {
        UpdateDialog::showCheckFailed(
            m_parentWidget, tr("Unable to check for updates. GitHub rate limit exceeded and fallback redirect failed."),
            m_parentWidget);
    }
}
