/*
 * This file is part of SparkNotePad.
 *
 * Adapted from Notepad4 (zufuliu/notepad4, UrlThreshold) and Notepad3 URL features.
 * Sources: zufuliu/notepad4 & rizonesoft/Notepad3
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include <QDesktopServices>
#include <QRegularExpression>
#include <QStringView>
#include <QTimer>
#include <QUrl>

#include "URLFinder.h"
#include "UrlUtils.h"

URLFinder::URLFinder(ScintillaNext *editor) : EditorDecorator(editor), timer(new QTimer(this)), m_urlThresholdMB(5) {
    // Setup the indicator
    indicator = editor->allocateIndicator("url_finder");

    editor->indicSetStyle(indicator, INDIC_PLAIN);
    editor->indicSetFore(indicator, 0xFF0000);

    editor->indicSetHoverStyle(indicator, INDIC_DOTS);
    editor->indicSetHoverFore(indicator, 0xFF0000);

    // Resizing the window could reveal more text
    connect(editor, &ScintillaNext::resized, timer, qOverload<>(&QTimer::start));

    timer->setInterval(200);
    timer->setSingleShot(true);
    connect(timer, &QTimer::timeout, this, &URLFinder::findURLs);

    connect(this, &EditorDecorator::stateChanged, this, [this](bool b) {
        if (b) {
            connect(this->editor, &ScintillaNext::resized, timer, qOverload<>(&QTimer::start));
            connect(this->editor, &ScintillaNext::reloaded, timer, qOverload<>(&QTimer::start));
            findURLs();
        } else {
            disconnect(this->editor, &ScintillaNext::resized, timer, qOverload<>(&QTimer::start));
            clearURLs();
        }
    });
}

void URLFinder::setUrlThreshold(int thresholdMB) {
    if (m_urlThresholdMB != thresholdMB) {
        m_urlThresholdMB = thresholdMB;
        findURLs();
    }
}

void URLFinder::findURLs() {
    clearURLs();

    if (!isEnabled() || !editor) {
        return;
    }

    if (UrlUtils::exceedsUrlThreshold(editor, m_urlThresholdMB)) {
        return;
    }

    auto currentLine = static_cast<int>(editor->docLineFromVisible(editor->firstVisibleLine()));
    auto linesLeftToProcess = static_cast<int>(editor->linesOnScreen());
    static const QRegularExpression urlRegex(QString::fromUtf8(UrlUtils::urlRegexPattern()),
                                             QRegularExpression::CaseInsensitiveOption);

    while (linesLeftToProcess >= 0 && currentLine < editor->lineCount()) {
        // Should only happen if the line is hidden
        if (!editor->lineVisible(currentLine)) {
            currentLine++;
            continue;
        }

        const auto startPos = static_cast<int>(editor->positionFromLine(currentLine));
        const QByteArray rawLineBytes = editor->getLine(currentLine);

        if (const QString lineText = QString::fromUtf8(rawLineBytes); !lineText.isEmpty()) {
            auto it = urlRegex.globalMatch(lineText);
            while (it.hasNext()) {
                auto const m = it.next();
                const auto matchStartChar = static_cast<int>(m.capturedStart());
                const auto matchLengthChar = static_cast<int>(m.capturedLength());
                if (matchLengthChar <= 0) {
                    continue;
                }

                // Correctly map UTF-16 character indices to UTF-8 byte offsets (emoji/multi-byte safe)
                const auto byteOffset = static_cast<int>(QStringView(lineText).left(matchStartChar).toUtf8().size());
                const auto byteLen =
                    static_cast<int>(QStringView(lineText).mid(matchStartChar, matchLengthChar).toUtf8().size());

                const int startUrl = startPos + byteOffset;
                int endUrl = startUrl + byteLen;

                if (startUrl > 0 && endUrl > startUrl) {
                    const auto prevChar = static_cast<int>(editor->charAt(startUrl - 1));
                    const auto nextChar = static_cast<int>(editor->charAt(endUrl - 1));

                    if ((prevChar == '(' && nextChar == ')') || (prevChar == '[' && nextChar == ']') ||
                        (prevChar == '<' && nextChar == '>') || (prevChar == '"' && nextChar == '"')) {
                        endUrl--;
                    }
                }

                if (endUrl > startUrl) {
                    editor->indicatorFillRange(startUrl, endUrl - startUrl);
                }
            }
        }

        // If a line is wrapped, skip however many lines it takes up on the screen
        linesLeftToProcess -= static_cast<int>(editor->wrapCount(currentLine));

        // If the current line is a fold header and the fold is not expanded, skip
        if (((editor->foldLevel(currentLine) & SC_FOLDLEVELHEADERFLAG) == SC_FOLDLEVELHEADERFLAG) &&
            (!editor->foldExpanded(currentLine))) {
            currentLine = static_cast<int>(editor->lastChild(currentLine, -1)) + 1;
        } else {
            currentLine++;
        }
    }
}

void URLFinder::clearURLs() {
    editor->setIndicatorCurrent(indicator);
    editor->indicatorClearRange(0, editor->length());
}

void URLFinder::notify(const Scintilla::NotificationData *pscn) {
    // Reprocess any time the content was updated or the editor was vertically scrolled
    if (pscn->nmhdr.code == Scintilla::Notification::UpdateUI) {
        if (FlagSet(pscn->updated, Scintilla::Update::VScroll)) {
            timer->start();
        }
    } else if (pscn->nmhdr.code == Scintilla::Notification::Modified) {
        if (FlagSet(pscn->modificationType, Scintilla::ModificationFlags::InsertText) ||
            FlagSet(pscn->modificationType, Scintilla::ModificationFlags::DeleteText)) {
            timer->start();
        }
    } else if (pscn->nmhdr.code == Scintilla::Notification::Zoom) {
        timer->start();
    } else if (pscn->nmhdr.code == Scintilla::Notification::IndicatorClick &&
               FlagSet(pscn->modifiers, Scintilla::KeyMod::Ctrl)) {
        const auto indicators = static_cast<int>(editor->indicatorAllOnFor(pscn->position));

        if (indicators & (1 << indicator)) {
            const auto indicatorStart = static_cast<int>(editor->indicatorStart(indicator, pscn->position));
            const auto indicatorEnd = static_cast<int>(editor->indicatorEnd(indicator, pscn->position));

            QUrl const url(editor->get_text_range(indicatorStart, indicatorEnd));

            if (url.isValid()) {
                qInfo("URL hotspot click: \"%s\"", editor->get_text_range(indicatorStart, indicatorEnd).constData());
                QDesktopServices::openUrl(url);
            } else {
                qWarning("Invalid url \"%s\"", qUtf8Printable(url.errorString()));
            }
        }
    }
}

bool URLFinder::isURL(int position) const {
    const auto indicators = static_cast<int>(editor->indicatorAllOnFor(position));
    return indicators & (1 << indicator);
}

void URLFinder::openURLAt(int position) const {
    if (!isURL(position)) {
        return;
    }

    const auto indicatorStart = static_cast<int>(editor->indicatorStart(indicator, position));
    const auto indicatorEnd = static_cast<int>(editor->indicatorEnd(indicator, position));

    QUrl const url(editor->get_text_range(indicatorStart, indicatorEnd));

    if (url.isValid()) {
        qInfo("Open URL: \"%s\"", editor->get_text_range(indicatorStart, indicatorEnd).constData());
        QDesktopServices::openUrl(url);
    } else {
        qWarning("Invalid url \"%s\"", qUtf8Printable(url.errorString()));
    }
}

void URLFinder::copyURLToClipboard(int position) const {
    const auto indicatorStart = static_cast<int>(editor->indicatorStart(indicator, position));
    const auto indicatorEnd = static_cast<int>(editor->indicatorEnd(indicator, position));

    QUrl const url(editor->get_text_range(indicatorStart, indicatorEnd));

    if (url.isValid()) {
        qInfo("Copy URL to clipboard: \"%s\"", editor->get_text_range(indicatorStart, indicatorEnd).constData());
        editor->copyRange(indicatorStart, indicatorEnd);
    } else {
        qWarning("Invalid url \"%s\"", qUtf8Printable(url.errorString()));
    }
}
