/*
 *
 * This file is part of SparkNotepad.
 *
 * Copyright 2018-2026 Justin Dailey
 * Copyright 2025-2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 * ALSYUNDAWY IT SOLUTION <https://alsyundawy.com>
 *
 * SparkNotepad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Notepad Next is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Notepad Next.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "ScintillaNext.h"
#include "ApplicationSettings.h"
#include "EncodingDetector.h"
#include "FileTimeUtils.h"
#include "Finder.h"
#include "ScintillaCommenter.h"
#include "features/LexerStyleHelper.h"

#include "ByteArrayUtils.h"

#include <QByteArrayView>
#include <QDir>
#include <QDropEvent>
#include <QMimeData>
#include <QSaveFile>
#include <QTextCodec>

#ifdef Q_OS_UNIX
#include <sys/stat.h>
#include <unistd.h>
#endif

const int CHUNK_SIZE = 1024 * 1024 * 4;  // Not sure what is best

namespace {
QFileDevice::FileError writeToDisk(const QByteArray &data, const QString &path, ScintillaNext::BomType bom,
                                   const QString &encoding) {
    qInfo(Q_FUNC_INFO);

    QFileInfo targetInfo(path);
    QString writeTarget = path;
    if (targetInfo.isSymLink()) {
        if (const QString canonical = targetInfo.canonicalFilePath();
            !canonical.isEmpty() && QFile::exists(canonical)) {
            writeTarget = canonical;
            targetInfo.setFile(writeTarget);
        }
    }

    const QString dirPath = targetInfo.dir().absolutePath();
    const QString fileName = targetInfo.fileName();
    const QString tempPath = QDir(dirPath).filePath(QStringLiteral(".%1.sparktmp").arg(fileName));

    const QByteArray encodedData = EncodingDetector::encodeFromUtf8(data, encoding, bom);

#ifdef Q_OS_UNIX
    struct stat origStat{};
    const bool origExists = (::stat(QFile::encodeName(writeTarget).constData(), &origStat) == 0);
#endif

    QFile tempFile(tempPath);
    if (!tempFile.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        qWarning("writeToDisk() failed to open temp file %s: %s", qPrintable(tempPath),
                 qPrintable(tempFile.errorString()));
        return tempFile.error();
    }

#ifdef Q_OS_UNIX
    // Enforce 0600 owner-only permissions on temporary file
    ::fchmod(tempFile.handle(), S_IRUSR | S_IWUSR);
#endif

    qint64 totalWritten = 0;
    while (totalWritten < encodedData.size()) {
        const qint64 chunkWritten =
            tempFile.write(encodedData.constData() + totalWritten, encodedData.size() - totalWritten);
        if (chunkWritten <= 0) {
            qWarning("writeToDisk() failed writing to temp file %s: %s", qPrintable(tempPath),
                     qPrintable(tempFile.errorString()));
            const QFileDevice::FileError err =
                (tempFile.error() != QFileDevice::NoError) ? tempFile.error() : QFileDevice::WriteError;
            tempFile.close();
            QFile::remove(tempPath);
            return err;
        }
        totalWritten += chunkWritten;
    }

    tempFile.flush();
#ifdef Q_OS_UNIX
    ::fsync(tempFile.handle());
    if (origExists) {
        ::fchmod(tempFile.handle(), origStat.st_mode & 07777);
    }
#endif
    tempFile.close();

#ifdef Q_OS_UNIX
    if (::rename(QFile::encodeName(tempPath).constData(), QFile::encodeName(writeTarget).constData()) != 0) {
        qWarning("writeToDisk() atomic rename failed for %s (preserving existing target)", qPrintable(writeTarget));
        QFile::remove(tempPath);
        return QFileDevice::WriteError;
    }
#else
    const QString backupPath = QDir(dirPath).filePath(QStringLiteral(".%1.sparkbak").arg(fileName));
    const bool hadExisting = QFile::exists(writeTarget);
    if (hadExisting) {
        QFile::remove(backupPath);
        if (!QFile::rename(writeTarget, backupPath)) {
            QFile::remove(tempPath);
            return QFileDevice::WriteError;
        }
    }
    if (!tempFile.rename(writeTarget)) {
        if (hadExisting) {
            QFile::rename(backupPath, writeTarget);
        }
        qWarning("writeToDisk() failed to rename %s to %s", qPrintable(tempPath), qPrintable(writeTarget));
        QFile::remove(tempPath);
        return QFileDevice::WriteError;
    }
    if (hadExisting) {
        QFile::remove(backupPath);
    }
#endif

    return QFileDevice::NoError;
}

bool isNewlineCharacter(char c) {
    return c == '\n' || c == '\r';
}
}  // namespace

ScintillaNext::ScintillaNext(QString initialName, QWidget *parent)
    : ScintillaEdit(parent), name(std::move(initialName)), indicatorResources(INDICATOR_MAX + 1) {
    // Explicitly set UTF-8 codepage so multi-byte Unicode/emojis and text selection work accurately
    setCodePage(SC_CP_UTF8);

    // Optimize font quality and double-buffering across macOS Retina (Intel & Apple Silicon),
    // Linux high-DPI / fractional scaling, 1366x768 / 1080p, and 2K/4K/5K/6K external monitors
    setFontQuality(SC_EFF_QUALITY_LCD_OPTIMIZED);
    setBufferedDraw(true);
    setScaleTechnique(SCALE_TECHNIQUE_PIXEL_ALIGNED);

    // Per the scintilla documentation, some parts of the range are not generally available
    indicatorResources.disableRange(0, 7);
    indicatorResources.disableRange(INDICATOR_IME, INDICATOR_IME_MAX);
    indicatorResources.disableRange(INDICATOR_HISTORY_REVERTED_TO_ORIGIN_INSERTION,
                                    INDICATOR_HISTORY_REVERTED_TO_MODIFIED_DELETION);
}

ScintillaNext::~ScintillaNext() {
    sparknotepad::lexer::releaseSubstylesSafely(this);
}

bool ScintillaNext::setKeywordSetChecked(int index, const QString &keywords, QString *diagnostic) {
    return sparknotepad::lexer::applyKeywordSetSafely(this, index, keywords, diagnostic);
}

void ScintillaNext::resetSubstylesSafely() {
    sparknotepad::lexer::releaseSubstylesSafely(this);
}

ScintillaNext *ScintillaNext::fromFile(const QString &filePath, bool tryToCreate) {
    QFile file(filePath);
    auto editor = std::make_unique<ScintillaNext>(file.fileName());

    if (tryToCreate && !file.exists()) {
        qInfo("Trying to create %s", qUtf8Printable(filePath));
        if (const QDir d; !d.mkpath(QFileInfo(file).path())) {
            qWarning("Failed to create path: %s", qUtf8Printable(QFileInfo(file).path()));
        }

        if (QFile f(filePath); f.open(QIODevice::WriteOnly)) {
            f.close();
        }
    }

    if (const bool readSuccessful = editor->readFromDisk(file); !readSuccessful) {
        return Q_NULLPTR;
    }

    editor->setFileInfo(filePath);

    return editor.release();
}

QString ScintillaNext::eolModeToString(int eolMode) {
    if (eolMode == SC_EOL_CRLF) {
        return QStringLiteral("crlf");
    }
    if (eolMode == SC_EOL_CR) {
        return QStringLiteral("cr");
    }
    if (eolMode == SC_EOL_LF) {
        return QStringLiteral("lf");
    }
    return QString();  // unknown
}

int ScintillaNext::stringToEolMode(const QString &eolMode) {
    if (eolMode == QStringLiteral("crlf")) {
        return SC_EOL_CRLF;
    }
    if (eolMode == QStringLiteral("cr")) {
        return SC_EOL_CR;
    }
    if (eolMode == QStringLiteral("lf")) {
        return SC_EOL_LF;
    }
    return -1;
}

int ScintillaNext::allocateIndicator(const QString &indicatorName) {
    return indicatorResources.requestResource(indicatorName);
}

void ScintillaNext::setExtraLineSpacing(int extraAscent, int extraDescent) {
    setExtraAscent(std::clamp(extraAscent, 0, 30));
    setExtraDescent(std::clamp(extraDescent, 0, 30));
}

void ScintillaNext::goToRange(const Sci_CharacterRange &range) {
    qInfo(Q_FUNC_INFO);

    if (isRangeValid(range)) {
        // Lines can be folded so make sure they are visible
        ensureVisible(lineFromPosition(range.cpMin));
        ensureVisible(lineFromPosition(range.cpMax));

        setSelection(range.cpMax, range.cpMin);
        scrollRange(range.cpMax, range.cpMin);
    }
}

QByteArray ScintillaNext::eolString() const {
    const auto eol = static_cast<int>(eOLMode());

    if (eol == SC_EOL_LF) {
        return QByteArrayLiteral("\n");
    }
    if (eol == SC_EOL_CRLF) {
        return QByteArrayLiteral("\r\n");
    }
    return QByteArrayLiteral("\r");
}

bool ScintillaNext::lineIsEmpty(int line) {
    return (lineEndPosition(line) - positionFromLine(line)) == 0;
}

void ScintillaNext::deleteLine(int line) {
    deleteRange(positionFromLine(line), lineLength(line));
}

// cppcheck-suppress duplInheritedMember
void ScintillaNext::cutAllowLine() {  // NOSONAR(cpp:S5495)
    if (selectionEmpty()) {
        copyAllowLine();
        lineDelete();
    } else {
        cut();
    }
}

Sci_CharacterRange ScintillaNext::getContextText() {
    if (!selectionEmpty()) {
        if (selections() == 1) {
            const auto start = static_cast<int>(selectionStart());
            const auto end = static_cast<int>(selectionEnd());

            if (end - start < 1024 && lineFromPosition(start) == lineFromPosition(end)) {
                return {start, end};
            }
        }

        return {INVALID_POSITION, INVALID_POSITION};
    }

    return wordAtPosition(static_cast<int>(currentPos()));
}

Sci_CharacterRange ScintillaNext::wordAtPosition(int pos) {
    const auto start = static_cast<int>(wordStartPosition(pos, true));
    if (const auto end = static_cast<int>(wordEndPosition(pos, true)); end > start) {
        return {start, end};
    }

    return {INVALID_POSITION, INVALID_POSITION};
}

void ScintillaNext::modifyFoldLevels(int level, int action) {  // NOLINT(bugprone-easily-swappable-parameters)
    const auto totalLines = static_cast<int>(lineCount());

    int line = 0;
    while (line < totalLines) {
        const auto foldFlags =
            static_cast<int>(foldLevel(line));  // Even though its called fold level it contains several other flags
        const bool isHeader = (foldFlags & SC_FOLDLEVELHEADERFLAG) != 0;
        const int actualLevel = (foldFlags & SC_FOLDLEVELNUMBERMASK) - SC_FOLDLEVELBASE;

        if (isHeader && actualLevel == level) {
            foldLine(line, action);
            line = static_cast<int>(lastChild(line, -1)) + 1;
        } else {
            ++line;
        }
    }
}

void ScintillaNext::foldAllLevels(int level) {
    modifyFoldLevels(level, SC_FOLDACTION_CONTRACT);
}

void ScintillaNext::unFoldAllLevels(int level) {
    modifyFoldLevels(level, SC_FOLDACTION_EXPAND);
}

void ScintillaNext::deleteLeadingEmptyLines() {
    while (lineCount() > 1 && lineIsEmpty(0)) {
        deleteLine(0);
    }
}

void ScintillaNext::deleteTrailingEmptyLines() {
    const auto docLength = static_cast<int>(length());
    int position = docLength;

    while (position > 0 && isNewlineCharacter(static_cast<char>(charAt(position - 1)))) {
        position--;
    }

    deleteRange(position, docLength - position);
}

bool ScintillaNext::isSavedToDisk() const {
    return !canSaveToDisk();
}

bool ScintillaNext::canSaveToDisk() const {
    using enum BufferType;
    // The buffer can be saved if:
    // - It is marked as a temporary since as soon as it gets saved it is no longer a temporary buffer
    // - A modified file
    // - A missing file since as soon as it is saved it is no longer missing.
    return temporary || (bufferType == New && modify()) || (bufferType == File && modify()) ||
           (bufferType == FileMissing);
}

void ScintillaNext::setName(const QString &newName) {
    this->name = newName;

    emit renamed();
}

bool ScintillaNext::isFile() const {
    return bufferType == BufferType::File || bufferType == BufferType::FileMissing;
}

QFileInfo ScintillaNext::getFileInfo() const {
    Q_ASSERT(isFile());

    return fileInfo;
}

QString ScintillaNext::getPath() const {
    if (!isFile()) {
        return QString();
    }

    return QDir::toNativeSeparators(fileInfo.canonicalPath());
}

QString ScintillaNext::getFilePath() const {
    if (!isFile()) {
        return QString();
    }

    return QDir::toNativeSeparators(fileInfo.canonicalFilePath());
}

QString ScintillaNext::getToolTip() const {
    return isFile() ? getFilePath() : getName();
}

void ScintillaNext::setFoldMarkers(const QString &type) {
    QMap<QString, QList<int>> map{
        {"simple",
         {SC_MARK_MINUS, SC_MARK_PLUS, SC_MARK_EMPTY, SC_MARK_EMPTY, SC_MARK_EMPTY, SC_MARK_EMPTY, SC_MARK_EMPTY}},
        {"arrow",
         {SC_MARK_ARROWDOWN, SC_MARK_ARROW, SC_MARK_EMPTY, SC_MARK_EMPTY, SC_MARK_EMPTY, SC_MARK_EMPTY, SC_MARK_EMPTY}},
        {"circle",
         {SC_MARK_CIRCLEMINUS, SC_MARK_CIRCLEPLUS, SC_MARK_VLINE, SC_MARK_LCORNERCURVE, SC_MARK_CIRCLEPLUSCONNECTED,
          SC_MARK_CIRCLEMINUSCONNECTED, SC_MARK_TCORNERCURVE}},
        {"box",
         {SC_MARK_BOXMINUS, SC_MARK_BOXPLUS, SC_MARK_VLINE, SC_MARK_LCORNER, SC_MARK_BOXPLUSCONNECTED,
          SC_MARK_BOXMINUSCONNECTED, SC_MARK_TCORNER}},
    };

    if (!map.contains(type)) {
        return;
    }

    const auto &types = map[type];
    markerDefine(SC_MARKNUM_FOLDEROPEN, types[0]);
    markerDefine(SC_MARKNUM_FOLDER, types[1]);
    markerDefine(SC_MARKNUM_FOLDERSUB, types[2]);
    markerDefine(SC_MARKNUM_FOLDERTAIL, types[3]);
    markerDefine(SC_MARKNUM_FOLDEREND, types[4]);
    markerDefine(SC_MARKNUM_FOLDEROPENMID, types[5]);
    markerDefine(SC_MARKNUM_FOLDERMIDTAIL, types[6]);
}

void ScintillaNext::close() {
    emit closed();

    deleteLater();
}

QFileDevice::FileError ScintillaNext::save(bool preserveTimestamp) {
    qInfo(Q_FUNC_INFO);

    Q_ASSERT(isFile());

    emit aboutToSave();

    QDateTime originalTime;
    QDateTime originalAccessTime;
    if (preserveTimestamp && fileInfo.exists()) {
        fileInfo.refresh();
        originalTime = fileInfo.lastModified();
        originalAccessTime = fileInfo.lastRead();
    }

    const QByteArray data = rawBufferData();
    const QString path = fileInfo.filePath();
    const QFileDevice::FileError writeSuccessful = writeToDisk(data, path, bomType, fileEncoding);

    if (writeSuccessful == QFileDevice::NoError) {
        if (preserveTimestamp && originalTime.isValid()) {
            FileTimeUtils::setFileTimes(path, originalTime, originalAccessTime);
        }
        updateTimestamp();
        setSavePoint();

        // If this was a temporary file, make sure it is not any more
        setTemporary(false);

        emit saved();
    }

    return writeSuccessful;
}

void ScintillaNext::reload() {
    Q_ASSERT(isFile());

    // Ensure the file still exists.
    if (!QFile::exists(fileInfo.canonicalFilePath())) {
        return;
    }

    const auto line = static_cast<int>(firstVisibleLine());
    const auto caret = static_cast<int>(selectionNCaret(mainSelection()));
    const auto anchor = static_cast<int>(selectionNAnchor(mainSelection()));

    // Remove all the text
    {
        const QSignalBlocker blocker(this);
        setUndoCollection(false);
        emptyUndoBuffer();
        setText("");
        setUndoCollection(true);
    }

    // NOTE: if the read fails then the buffer will be completely empty...which probably
    // isn't a good thing, but this should be a rare occurrence.
    QFile f(fileInfo.canonicalFilePath());
    if (const bool readSuccessful = readFromDisk(f); !readSuccessful) {
        return;
    }

    updateTimestamp();
    setSavePoint();

    // If this was a temporary file, make sure it is not any more
    if (isTemporary()) {
        setTemporary(false);
    }

    scrollVertical(line, 0);
    setSelection(caret, anchor);

    emit reloaded();
}

void ScintillaNext::omitModifications() {
    // If file modifications will be omitted just update file timestamp
    // so pop-up will be displayed only once per file modifications.
    updateTimestamp();
    setTemporary(true);
}

QFileDevice::FileError ScintillaNext::saveAs(const QString &newFilePath) {
    const bool isRenamed = bufferType == BufferType::New || fileInfo.canonicalFilePath() != newFilePath;

    emit aboutToSave();

    const QByteArray data = rawBufferData();
    const QFileDevice::FileError saveSuccessful = writeToDisk(data, newFilePath, bomType, fileEncoding);

    if (saveSuccessful == QFileDevice::NoError) {
        setFileInfo(newFilePath);
        setSavePoint();

        // If this was a temporary file, make sure it is not any more
        setTemporary(false);

        emit saved();

        if (isRenamed) {
            emit renamed();
        }
    }

    return saveSuccessful;
}

QFileDevice::FileError ScintillaNext::saveCopyAs(const QString &destPath) const {
    const QByteArray data = rawBufferData();
    return writeToDisk(data, destPath, bomType, fileEncoding);
}

bool ScintillaNext::rename(const QString &newFilePath) {
    emit aboutToSave();

    // Write out the buffer to the new path
    if (saveCopyAs(newFilePath) == QFileDevice::NoError) {
        // Remove the old file
        const QString oldPath = fileInfo.canonicalFilePath();
        QFile::remove(oldPath);

        // Everything worked fine, so update the buffer's info
        setFileInfo(newFilePath);
        setSavePoint();

        // If this was a temporary file, make sure it is not any more
        setTemporary(false);

        emit saved();

        emit renamed();

        return true;
    }

    return false;
}

ScintillaNext::FileStateChange ScintillaNext::checkFileForStateChange() {
    using enum FileStateChange;
    if (bufferType == BufferType::New) {
        return NoChange;
    }
    if (bufferType == BufferType::File) {
        // refresh else exists() fails to notice missing file
        fileInfo.refresh();

        if (!fileInfo.exists()) {
            bufferType = BufferType::FileMissing;

            emit savePointChanged(false);

            return Deleted;
        }

        // See if the timestamp changed
        if (modifiedTime != fileTimestamp()) {
            return Modified;
        }
        return NoChange;
    }
    if (bufferType == BufferType::FileMissing) {
        // See if it reappeared
        fileInfo.refresh();

        if (fileInfo.exists()) {
            bufferType = BufferType::File;

            return Restored;
        }
        return NoChange;
    }

    qInfo("type() = %d", static_cast<int>(bufferType));
    Q_ASSERT(false);

    return NoChange;
}

bool ScintillaNext::moveToTrash() const {
    if (QFile::exists(fileInfo.canonicalFilePath())) {
        QFile f(fileInfo.canonicalFilePath());

        return f.moveToTrash();
    }

    return false;
}

void ScintillaNext::toggleCommentSelection() {
    ScintillaCommenter sc(this);
    sc.toggleSelection();
}

void ScintillaNext::commentLineSelection() {
    ScintillaCommenter sc(this);
    sc.commentSelection();
}

void ScintillaNext::uncommentLineSelection() {
    ScintillaCommenter sc(this);
    sc.uncommentSelection();
}

void ScintillaNext::removeDuplicateLines() {
    const QByteArray data = rawBufferData();
    const QByteArray delim = eolString();

    auto lines = ByteArrayUtils::split(data, delim);
    const auto originalLineCount = static_cast<int>(lines.length());
    ByteArrayUtils::removeDuplicates(lines);

    if (originalLineCount == lines.length()) {
        return;  // No lines were removed
    }

    const QByteArray result = ByteArrayUtils::join(lines, delim);

    const UndoAction ua(this);
    setTargetRange(0, textLength());
    replaceTarget(result.length(), result.constData());
}

void ScintillaNext::removeConsecutiveDuplicateLines() {
    const QByteArray data = rawBufferData();
    const QByteArray delim = eolString();

    auto lines = ByteArrayUtils::split(data, delim);
    const auto originalLineCount = static_cast<int>(lines.length());
    ByteArrayUtils::removeConsecutiveDuplicates(lines);
    const QByteArray result = ByteArrayUtils::join(lines, delim);

    if (originalLineCount == lines.length()) {
        return;  // No lines were removed
    }

    const UndoAction ua(this);
    setTargetRange(0, textLength());
    replaceTarget(result.length(), result.constData());
}

void ScintillaNext::trimTrailingWhitespace() {
    Finder f(this);
    const UndoAction ua(this);

    // $ alone only matches before \n, so handle CRLF and CR line endings explicitly
    f.options().text = QStringLiteral("[ \\t]+(?=[\\r\\n]|$)");
    f.options().flags = Scintilla::FindOption::RegExp;
    f.replaceAll(QString());
}

void ScintillaNext::changeEvent(QEvent *event) {
    ScintillaEdit::changeEvent(event);
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
    const bool isDpiChange =
        event && (event->type() == QEvent::DevicePixelRatioChange || event->type() == QEvent::ScreenChangeInternal);
#else
    const bool isDpiChange = event && (event->type() == QEvent::ScreenChangeInternal);
#endif
    if (isDpiChange) {
        // High-DPI display scale factor change: re-assert LCD optimization and buffered draw, then refresh
        setFontQuality(SC_EFF_QUALITY_LCD_OPTIMIZED);
        setBufferedDraw(true);
        update();
    }
}

void ScintillaNext::dragEnterEvent(QDragEnterEvent *event) {
    // Ignore all drag and drop events with urls and let the main application handle it
    if (event->mimeData()->hasUrls()) {
        return;
    }

    ScintillaEdit::dragEnterEvent(event);
}

void ScintillaNext::dropEvent(QDropEvent *event) {
    // Ignore all drag and drop events with urls and let the main application handle it
    if (event->mimeData()->hasUrls()) {
        return;
    }

    ScintillaEdit::dropEvent(event);
}

bool ScintillaNext::readFromDisk(QFile &file) {
    if (!file.exists()) {
        qWarning("Cannot read \"%s\": doesn't exist", qUtf8Printable(file.fileName()));
        return false;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("QFile::open() failed when opening \"%s\" - error code %d: %s", qUtf8Printable(file.fileName()),
                 file.error(), qUtf8Printable(file.errorString()));
        return false;
    }

    // Pre-allocate buffer according to file size
    allocate(file.size());

    // Turn off undo collection and block signals during loading
    setUndoCollection(false);
    blockSignals(true);
    // Note: notifications suppressed during bulk file load

    // Multi-stage 3-point encoding & BOM detection (Head/Mid/Tail)
    const ApplicationSettings appSettings;
    const EncodingDetector::DetectionResult det =
        EncodingDetector::detect3PointSample(file, appSettings.autoDetectEncoding());
    bomType = det.bomType;
    fileEncoding = det.encoding;

    QByteArray chunk;
    QByteArray carryOver;
    qint64 bytesRead = 0;
    bool first_read = true;

    do {
        chunk.resize(CHUNK_SIZE);
        bytesRead = file.read(chunk.data(), CHUNK_SIZE);
        if (bytesRead <= 0) {
            break;
        }
        chunk.resize(bytesRead);

        int offset = 0;
        if (first_read) {
            first_read = false;
            offset = det.bomLength;
        }

        QByteArray rawChunk = (offset > 0) ? chunk.mid(offset) : chunk;
        if (!carryOver.isEmpty()) {
            rawChunk.prepend(carryOver);
            carryOver.clear();
        }

        const bool isFinalChunk = file.atEnd() || (bytesRead < CHUNK_SIZE);
        carryOver = EncodingDetector::extractIncompleteTail(rawChunk, fileEncoding, isFinalChunk);

        if (!rawChunk.isEmpty()) {
            const QByteArray utf8 = EncodingDetector::decodeToUtf8(rawChunk, fileEncoding, BomType::None);
            appendText(utf8.size(), utf8.constData());
        }
    } while (!file.atEnd() && status() == SC_STATUS_OK);

    if (!carryOver.isEmpty() && status() == SC_STATUS_OK) {
        const QByteArray remUtf8 = EncodingDetector::decodeToUtf8(carryOver, fileEncoding, BomType::None);
        appendText(remUtf8.size(), remUtf8.constData());
    }

    file.close();

    // Restore it back
    this->blockSignals(false);
    setUndoCollection(true);
    // modEventMask(SC_MODEVENTMASKALL)?

    if (status() != SC_STATUS_OK) {
        qWarning("something bad happened in document->add_data() %ld", status());
        return false;
    }

    if (bytesRead == -1) {
        qWarning("Something bad happened when reading disk %d %s", file.error(), qUtf8Printable(file.errorString()));
        return false;
    }

    if (!QFileInfo(file).isWritable()) {
        qInfo("Setting file as read-only");
        setReadOnly(true);
    }

    return true;
}

QDateTime ScintillaNext::fileTimestamp() {
    Q_ASSERT(bufferType != BufferType::New);

    fileInfo.refresh();
    qInfo("%s last modified %s", qUtf8Printable(fileInfo.fileName()),
          qUtf8Printable(fileInfo.lastModified().toString()));
    return fileInfo.lastModified();
}

void ScintillaNext::updateTimestamp() {
    modifiedTime = fileTimestamp();
}

void ScintillaNext::setFileInfo(const QString &targetFilePath) {
    fileInfo.setFile(targetFilePath);
    fileInfo.makeAbsolute();

    Q_ASSERT(fileInfo.exists());

    name = fileInfo.fileName();
    bufferType = BufferType::File;

    updateTimestamp();
}

void ScintillaNext::detachFileInfo(const QString &newName) {
    setName(newName);

    bufferType = BufferType::New;
}

void ScintillaNext::setTemporary(bool temp) {
    temporary = temp;

    // Fake this signal
    emit savePointChanged(temporary);
}

void ScintillaNext::convertToEncoding(const QString &newEncoding, BomType newBom) {
    fileEncoding = newEncoding;
    bomType = newBom;
    emit savePointChanged(false);
}

bool ScintillaNext::reloadWithEncoding(const QString &newEncoding) {
    if (bufferType != BufferType::File) {
        fileEncoding = newEncoding;
        return true;
    }

    QFile file(fileInfo.filePath());
    if (!file.exists()) {
        return false;
    }

    clearAll();
    fileEncoding = newEncoding;
    return readFromDisk(file);
}

QByteArray ScintillaNext::rawBufferData() const {
    // NOLINTBEGIN(performance-no-int-to-ptr)
    return QByteArray::fromRawData(reinterpret_cast<const char *>(characterPointer()), textLength());  // NOSONAR
    // NOLINTEND(performance-no-int-to-ptr)
}
