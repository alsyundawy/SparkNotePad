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

#include "MarkdownBrowser.h"
#include "../utils/ConfigIntegrityGuard.h"
#include "../utils/NetworkSecurityPolicy.h"
#include "sparknotepad/version.h"
#include <QAbstractTextDocumentLayout>
#include <QBuffer>
#include <QFile>
#include <QFileInfo>
#include <QHostAddress>
#include <QImageReader>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSysInfo>
#include <QSvgRenderer>
#include <QWindow>
#include <algorithm>
#include <cmath>
#include <string_view>

namespace {

QByteArray normalizeSvgForRendering(const QByteArray &data) {
    if (!data.contains("scale(.1)") && !data.contains("scale(0.1)")) {
        return data;
    }

    QString svg = QString::fromUtf8(data);
    svg.replace(QStringLiteral("font-size=\"100\""), QStringLiteral("font-size=\"10\""));
    svg.replace(QStringLiteral("font-size:100"), QStringLiteral("font-size:10"));
    svg.replace(QStringLiteral("font-family=\"Verdana,Geneva,DejaVu Sans,sans-serif\""),
                QStringLiteral("font-family=\"'Helvetica Neue', Helvetica, Arial, sans-serif\""));

    static const QRegularExpression textTagRegex(QStringLiteral("<text\\b([^>]*?)>"),
                                                 QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression transformScaleRegex(
        QStringLiteral("\\s*transform\\s*=\\s*[\"']scale\\(0?\\.1\\)[\"']"), QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression numAttrRegex(QStringLiteral("\\b(x|y|textLength)\\s*=\\s*[\"']([0-9.]+)[\"']"),
                                                 QRegularExpression::CaseInsensitiveOption);

    auto matchIt = textTagRegex.globalMatch(svg);
    qsizetype offset = 0;
    while (matchIt.hasNext()) {
        const auto match = matchIt.next();
        QString tag = match.captured(0);
        tag.remove(transformScaleRegex);

        auto attrIt = numAttrRegex.globalMatch(tag);
        qsizetype innerOffset = 0;
        while (attrIt.hasNext()) {
            const auto am = attrIt.next();
            bool ok = false;
            const double val = am.captured(2).toDouble(&ok);
            if (ok) {
                const QString scaled =
                    QStringLiteral("%1=\"%2\"").arg(am.captured(1), QString::number(val * 0.1, 'f', 2));
                tag.replace(am.capturedStart() + innerOffset, am.capturedLength(), scaled);
                innerOffset += scaled.length() - am.capturedLength();
            }
        }

        const qsizetype start = match.capturedStart() + offset;
        const qsizetype len = match.capturedLength();
        svg.replace(start, len, tag);
        offset += tag.length() - len;
    }

    return svg.toUtf8();
}

constexpr int kMaxImageDimensionPx = 8192;

bool isSafeRemoteImageHost(const QUrl &url) {
    QString host = url.host().trimmed().toLower();
    if (host.isEmpty()) {
        return false;
    }
    if (host.startsWith(QLatin1Char('[')) && host.endsWith(QLatin1Char(']'))) {
        host = host.mid(1, host.size() - 2);
    }
    QHostAddress addr;
    if (addr.setAddress(host)) {
        if (addr.isNull() || addr.isMulticast()) {
            return false;
        }
        // Block cloud metadata link-local and unspecified addresses (including IPv4-mapped IPv6)
        bool isV4 = false;
        const quint32 ipv4 = addr.toIPv4Address(&isV4);
        if (isV4) {
            if ((ipv4 & 0xFFFF0000U) == 0xA9FE0000U || ipv4 == 0U) {
                return false;
            }
        } else if (addr.protocol() == QAbstractSocket::IPv6Protocol) {
            const QString canonical = addr.toString().toLower();
            if (canonical.startsWith(QLatin1String("fe80:")) || canonical == QLatin1String("::")) {
                return false;
            }
        }
    }
    return true;
}

QImage decodeRasterImageSafely(const QByteArray &data) {
    QBuffer buffer;
    buffer.setData(data);
    if (!buffer.open(QIODevice::ReadOnly)) {
        return QImage();
    }
    QImageReader reader(&buffer);
    const QSize imgSize = reader.size();
    if (imgSize.isValid() && (imgSize.width() > kMaxImageDimensionPx || imgSize.height() > kMaxImageDimensionPx)) {
        return QImage();
    }
    reader.setAutoTransform(true);
    return reader.read();
}

QImage decodeLocalRasterImageSafely(const QString &localPath) {
    QImageReader reader(localPath);
    const QSize imgSize = reader.size();
    if (imgSize.isValid() && (imgSize.width() > kMaxImageDimensionPx || imgSize.height() > kMaxImageDimensionPx)) {
        return QImage();
    }
    reader.setAutoTransform(true);
    return reader.read();
}

}  // namespace

MarkdownBrowser::MarkdownBrowser(QWidget *parent)
    : QTextBrowser(parent), m_networkManager(new QNetworkAccessManager(this)), m_relayoutTimer(new QTimer(this)) {
    setOpenExternalLinks(false);
    setOpenLinks(false);
    m_relayoutTimer->setSingleShot(true);
    connect(m_relayoutTimer, &QTimer::timeout, this, &MarkdownBrowser::performDeferredRelayout);
}

MarkdownBrowser::~MarkdownBrowser() = default;

void MarkdownBrowser::setDocumentSourcePath(const QString &filePath) {
    if (filePath.isEmpty()) {
        document()->setBaseUrl(QUrl());
        return;
    }

    const QFileInfo fi(filePath);
    if (fi.exists() || fi.isAbsolute()) {
        document()->setBaseUrl(QUrl::fromLocalFile(fi.absolutePath() + QLatin1Char('/')));
    } else {
        document()->setBaseUrl(QUrl());
    }
}

void MarkdownBrowser::setDocumentHtml(const QString &html) {
    m_currentHtml = html;
    setHtml(html);
}

void MarkdownBrowser::performDeferredRelayout() {
    if (m_currentHtml.isEmpty()) {
        if (document()) {
            document()->markContentsDirty(0, document()->characterCount());
            document()->adjustSize();
            if (auto *layout = document()->documentLayout()) {
                emit layout->update();
            }
        }
        viewport()->update();
        return;
    }

    const int scrollVal = verticalScrollBar() ? verticalScrollBar()->value() : 0;
    setHtml(m_currentHtml);
    if (verticalScrollBar() && scrollVal > 0) {
        verticalScrollBar()->setValue(scrollVal);
    }
}

void MarkdownBrowser::clearImageCache() {
    m_imageCache.clear();
    m_pendingUrls.clear();
    m_failedUrls.clear();
    m_downloadQueue.clear();
}

QImage MarkdownBrowser::renderSvgToImage(const QByteArray &data, qreal devicePixelRatio) {
    // Defense-in-depth against CVE-2026-6210 / CVE-2026-105925 / billion-laughs SVG bombs
    if (data.isEmpty() || data.size() > s_maxRemoteImageBytes) {
        return QImage();
    }
    constexpr std::string_view kEntityMarker = "<!entity";
    const bool hasEntityDecl =
        std::search(data.cbegin(), data.cend(), kEntityMarker.begin(), kEntityMarker.end(), [](char a, char b) {
            const unsigned char ua = static_cast<unsigned char>(a);
            const char lowerA = (ua >= 'A' && ua <= 'Z') ? static_cast<char>(ua + ('a' - 'A')) : a;
            return lowerA == b;
        }) != data.cend();
    if (hasEntityDecl || !ConfigIntegrityGuard::isPayloadStructureSafe(data, 64, s_maxRemoteImageBytes)) {
        return QImage();
    }
    const QByteArray cleanData = normalizeSvgForRendering(data);
    QSvgRenderer renderer(cleanData);
    if (!renderer.isValid()) {
        return QImage();
    }

    const QRectF viewBox = renderer.viewBoxF();
    qreal w = viewBox.width();
    qreal h = viewBox.height();
    if (w <= 0.0 || h <= 0.0) {
        const QSize ds = renderer.defaultSize();
        w = ds.width();
        h = ds.height();
    }
    if (w <= 0.0 || h <= 0.0) {
        w = 120.0;
        h = 28.0;
    }

    const qreal dpr = (devicePixelRatio > 0.0) ? devicePixelRatio : 1.0;
    const QSize pixelSize(std::clamp(static_cast<int>(std::ceil(w * dpr)), 1, kMaxImageDimensionPx),
                          std::clamp(static_cast<int>(std::ceil(h * dpr)), 1, kMaxImageDimensionPx));
    QImage image(pixelSize, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(dpr);
    image.fill(Qt::transparent);

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.setClipRect(QRectF(0.0, 0.0, w, h));
    renderer.render(&painter, QRectF(0.0, 0.0, w, h));
    return image;
}

QImage MarkdownBrowser::renderSvgFileToImage(const QString &filePath, qreal devicePixelRatio) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return QImage();
    }
    if (file.size() > s_maxRemoteImageBytes) {
        return QImage();
    }
    const QByteArray rawData = file.read(s_maxRemoteImageBytes);
    file.close();
    return renderSvgToImage(rawData, devicePixelRatio);
}

void MarkdownBrowser::fetchRemoteImage(const QUrl &url) {
    if (NetworkSecurityPolicy::isOfflineModeEnabled()) {
        m_downloadQueue.clear();
        return;
    }

    if (!NetworkSecurityPolicy::isSafeUriScheme(url) || !isSafeRemoteImageHost(url)) {
        m_failedUrls.insert(url);
        return;
    }

    if (m_pendingUrls.contains(url) || m_failedUrls.contains(url)) {
        return;
    }

    if (m_pendingUrls.size() >= s_maxConcurrentDownloads) {
        if (!m_downloadQueue.contains(url)) {
            m_downloadQueue.enqueue(url);
        }
        return;
    }

    m_pendingUrls.insert(url);

    QNetworkRequest request(url);
    NetworkSecurityPolicy::applySecureTlsConfiguration(request);
    request.setTransferTimeout(15000);
    request.setHeader(QNetworkRequest::UserAgentHeader,
                      QStringLiteral("SparkNotePad/%1 (%2; %3; Scintilla/%4)")
                          .arg(QStringLiteral(APP_VERSION), QSysInfo::kernelType(), QSysInfo::currentCpuArchitecture(),
                               QStringLiteral(SNP_SCINTILLA_VERSION)));
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::redirected, this, [reply](const QUrl &redirectUrl) {
        const QUrl resolved = reply->url().resolved(redirectUrl);
        if (!NetworkSecurityPolicy::isSafeUriScheme(resolved) || !isSafeRemoteImageHost(resolved)) {
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::metaDataChanged, this, [reply] {
        bool ok = false;
        const qint64 contentLen = reply->header(QNetworkRequest::ContentLengthHeader).toLongLong(&ok);
        if (ok && contentLen > s_maxRemoteImageBytes) {
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::downloadProgress, this, [reply](qint64 bytesReceived, qint64 bytesTotal) {
        if (bytesReceived > s_maxRemoteImageBytes || bytesTotal > s_maxRemoteImageBytes) {
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, url] { handleImageReply(reply, url); });
}

void MarkdownBrowser::processDownloadQueue() {
    if (NetworkSecurityPolicy::isOfflineModeEnabled()) {
        m_downloadQueue.clear();
        return;
    }
    while (!m_downloadQueue.isEmpty() && m_pendingUrls.size() < s_maxConcurrentDownloads) {
        const QUrl nextUrl = m_downloadQueue.dequeue();
        if (!m_imageCache.contains(nextUrl) && !m_failedUrls.contains(nextUrl) && !m_pendingUrls.contains(nextUrl)) {
            fetchRemoteImage(nextUrl);
        }
    }
}

void MarkdownBrowser::handleImageReply(QNetworkReply *reply, const QUrl &url) {
    m_pendingUrls.remove(url);

    if (reply->error() != QNetworkReply::NoError || NetworkSecurityPolicy::isOfflineModeEnabled()) {
        m_failedUrls.insert(url);
        reply->deleteLater();
        processDownloadQueue();
        return;
    }

    const QByteArray data = reply->read(s_maxRemoteImageBytes + 1);
    reply->deleteLater();

    if (data.isEmpty() || data.size() > s_maxRemoteImageBytes) {
        m_failedUrls.insert(url);
        processDownloadQueue();
        return;
    }

    const qreal dpr = devicePixelRatioF();
    QImage image;

    const QString path = url.path().toLower();
    const QByteArray trimmedHeader = data.left(256).trimmed().toLower();
    const bool isSvg =
        path.endsWith(QStringLiteral(".svg")) || trimmedHeader.contains("<svg") || trimmedHeader.contains("<?xml");

    if (isSvg) {
        image = renderSvgToImage(data, dpr);
    }

    if (image.isNull()) {
        image = decodeRasterImageSafely(data);
    }

    if (image.isNull()) {
        m_failedUrls.insert(url);
        processDownloadQueue();
        return;
    }

    const int availableWidth = std::max(200, (viewport() ? viewport()->width() : 800) - 32);
    const int maxImgWidth = std::min(availableWidth, 850);
    if (image.width() > maxImgWidth && !isSvg) {
        image = image.scaledToWidth(maxImgWidth, Qt::SmoothTransformation);
    }

    if (m_imageCache.size() >= s_maxCacheEntries) {
        m_imageCache.erase(m_imageCache.begin());
    }
    m_imageCache.insert(url, image);

    document()->addResource(QTextDocument::ImageResource, url, image);
    document()->markContentsDirty(0, document()->characterCount());
    emit remoteImageLoaded(url);
    if (m_relayoutTimer) {
        m_relayoutTimer->start(60);
    }
    viewport()->update();

    processDownloadQueue();
}

QVariant MarkdownBrowser::loadResource(int type, const QUrl &name) {
    if (type == QTextDocument::ImageResource) {
        const QString scheme = name.scheme().toLower();
        if (scheme == QStringLiteral("http") || scheme == QStringLiteral("https")) {
            if (const auto it = m_imageCache.constFind(name); it != m_imageCache.constEnd()) {
                return QVariant::fromValue(*it);
            }

            if (NetworkSecurityPolicy::isOfflineModeEnabled()) {
                return QVariant();
            }

            if (!m_failedUrls.contains(name)) {
                fetchRemoteImage(name);
            }
            return QVariant();
        }

        QUrl resolvedUrl = name;
        if (name.isRelative() && document()->baseUrl().isValid()) {
            resolvedUrl = document()->baseUrl().resolved(name);
        }

        if (resolvedUrl.isLocalFile()) {
            const QString localPath = resolvedUrl.toLocalFile();
            if (const auto it = m_imageCache.constFind(resolvedUrl); it != m_imageCache.constEnd()) {
                return QVariant::fromValue(*it);
            }
            if (localPath.endsWith(QStringLiteral(".svg"), Qt::CaseInsensitive)) {
                const QImage svgImg = renderSvgFileToImage(localPath, devicePixelRatioF());
                if (!svgImg.isNull()) {
                    if (m_imageCache.size() >= s_maxCacheEntries) {
                        m_imageCache.erase(m_imageCache.begin());
                    }
                    m_imageCache.insert(resolvedUrl, svgImg);
                    return QVariant::fromValue(svgImg);
                }
            } else {
                QImage img = decodeLocalRasterImageSafely(localPath);
                if (!img.isNull()) {
                    const int availableWidth = std::max(200, (viewport() ? viewport()->width() : 800) - 32);
                    const int maxImgWidth = std::min(availableWidth, 850);
                    if (img.width() > maxImgWidth) {
                        img = img.scaledToWidth(maxImgWidth, Qt::SmoothTransformation);
                    }
                    if (m_imageCache.size() >= s_maxCacheEntries) {
                        m_imageCache.erase(m_imageCache.begin());
                    }
                    m_imageCache.insert(resolvedUrl, img);
                    return QVariant::fromValue(img);
                }
            }
        }
        return QTextBrowser::loadResource(type, resolvedUrl);
    }

    return QTextBrowser::loadResource(type, name);
}
