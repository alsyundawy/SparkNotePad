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

#ifndef RELEASEMANAGER_H
#define RELEASEMANAGER_H

#include <QObject>
#include <QPointer>
#include <QString>

class QNetworkAccessManager;
class QNetworkReply;
class QWidget;

struct ReleaseInfo {
    QString versionTag;
    QString releaseName;
    QString releaseNotes;
    QString htmlUrl;
    QString downloadUrl;
    QString publishedAt;
    bool isPrerelease = false;
    bool isMandatory = false;
};

class ReleaseManager : public QObject {
    Q_OBJECT

public:
    static ReleaseManager &instance();

    void checkForUpdates(QWidget *parent = nullptr, bool silent = false);
    static QString currentVersion();
    static bool isNewerVersion(const QString &latestVersion, const QString &currentVersionStr);

signals:
    void updateCheckFinished(bool updateAvailable, const ReleaseInfo &info);

private slots:
    void onUpdatesJsonFinished(QNetworkReply *reply);
    void onReplyFinished(QNetworkReply *reply);
    void onFallbackReplyFinished(QNetworkReply *reply);

private:
    void queryGitHubApi();
    void triggerWebFallback();

    explicit ReleaseManager(QObject *parent = nullptr);
    ~ReleaseManager() override = default;
    ReleaseManager(const ReleaseManager &) = delete;
    ReleaseManager &operator=(const ReleaseManager &) = delete;

    QNetworkAccessManager *m_netManager = nullptr;
    QPointer<QWidget> m_parentWidget;
    bool m_silent = false;
};

#endif  // RELEASEMANAGER_H
