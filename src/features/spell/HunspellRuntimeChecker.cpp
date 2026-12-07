#include "HunspellRuntimeChecker.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLocale>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTextCodec>
#include <QTextStream>

namespace {
QString normalizeLocaleCode(const QString &raw) {
    QString loc = raw.trimmed();
    const qsizetype dotIdx = loc.indexOf(QLatin1Char('.'));
    if (dotIdx > 0) {
        loc = loc.left(dotIdx);
    }
    const qsizetype atIdx = loc.indexOf(QLatin1Char('@'));
    if (atIdx > 0) {
        loc = loc.left(atIdx);
    }
    loc.replace(QLatin1Char('-'), QLatin1Char('_'));
    return loc;
}

QByteArray detectAffixEncoding(const QString &affPath) {
    QFile aff(affPath);
    if (!aff.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QByteArrayLiteral("UTF-8");
    }
    for (int i = 0; i < 40 && !aff.atEnd(); ++i) {
        const QString line = QString::fromUtf8(aff.readLine()).trimmed();
        if (line.startsWith(QLatin1String("SET "), Qt::CaseInsensitive)) {
            const QString enc = line.mid(4).trimmed();
            if (!enc.isEmpty()) {
                return enc.toLatin1();
            }
        }
    }
    return QByteArrayLiteral("UTF-8");
}
}  // namespace

QStringList HunspellRuntimeChecker::defaultLibraryNames() {
    return {
        QStringLiteral("hunspell-1.7"),
        QStringLiteral("hunspell-1.6"),
        QStringLiteral("hunspell"),
    };
}

QStringList HunspellRuntimeChecker::defaultDictionaryDirs() {
    return {
        QStringLiteral("/usr/share/hunspell"),
        QStringLiteral("/usr/local/share/hunspell"),
        QDir::homePath() + QStringLiteral("/.local/share/hunspell"),
        QStringLiteral("/usr/share/myspell"),
    };
}

QString HunspellRuntimeChecker::defaultPersonalDictionaryPath() {
    const QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    if (appData.isEmpty()) {
        return {};
    }
    return QDir(appData).filePath(QStringLiteral("spell_personal.dic"));
}

QPair<QString, QString> HunspellRuntimeChecker::resolveDictionaryPair(const QStringList &preferredLocales,
                                                                      const QStringList &searchDirs) {
    QStringList normalizedPrefs;
    for (const QString &raw : preferredLocales) {
        const QString norm = normalizeLocaleCode(raw);
        if (!norm.isEmpty() && !normalizedPrefs.contains(norm)) {
            normalizedPrefs.append(norm);
        }
    }

    // 1. Exact locale matches first (e.g. en_US.aff + en_US.dic)
    for (const QString &loc : normalizedPrefs) {
        for (const QString &dirPath : searchDirs) {
            const QDir dir(dirPath);
            if (!dir.exists()) {
                continue;
            }
            const QString aff = dir.filePath(loc + QStringLiteral(".aff"));
            const QString dic = dir.filePath(loc + QStringLiteral(".dic"));
            if (QFileInfo::exists(aff) && QFileInfo::exists(dic)) {
                return {aff, dic};
            }
        }
    }

    // 2. Any valid .aff + .dic pair inside searchDirs
    for (const QString &dirPath : searchDirs) {
        const QDir dir(dirPath);
        if (!dir.exists()) {
            continue;
        }
        const QStringList dicFiles = dir.entryList({QStringLiteral("*.dic")}, QDir::Files, QDir::Name);
        for (const QString &dicName : dicFiles) {
            const QString stem = dicName.left(dicName.size() - 4);
            const QString aff = dir.filePath(stem + QStringLiteral(".aff"));
            const QString dic = dir.filePath(dicName);
            if (QFileInfo::exists(aff) && QFileInfo::exists(dic)) {
                return {aff, dic};
            }
        }
    }

    return {};
}

HunspellRuntimeChecker::HunspellRuntimeChecker(const QStringList &libraryCandidates, const QStringList &dictSearchDirs,
                                               const QString &personalDictPath)
    : m_personalDictPath(personalDictPath) {
    const QStringList preferredLocales{
        QLocale::system().name(),  // flawfinder: ignore
        QStringLiteral("en_US"),
        QStringLiteral("en_GB"),
    };
    const auto dictPair = resolveDictionaryPair(preferredLocales, dictSearchDirs);
    if (dictPair.first.isEmpty() || dictPair.second.isEmpty()) {
        return;
    }

    bool symbolsResolved = false;
    for (const QString &libName : libraryCandidates) {
        m_library.setFileName(libName);
        if (!m_library.load()) {
            continue;
        }
        m_createFn = reinterpret_cast<HunspellCreateFn>(m_library.resolve("Hunspell_create"));
        m_destroyFn = reinterpret_cast<HunspellDestroyFn>(m_library.resolve("Hunspell_destroy"));
        m_spellFn = reinterpret_cast<HunspellSpellFn>(m_library.resolve("Hunspell_spell"));
        m_suggestFn = reinterpret_cast<HunspellSuggestFn>(m_library.resolve("Hunspell_suggest"));
        m_freeListFn = reinterpret_cast<HunspellFreeListFn>(m_library.resolve("Hunspell_free_list"));
        m_addFn = reinterpret_cast<HunspellAddFn>(m_library.resolve("Hunspell_add"));
        if (m_createFn != nullptr && m_destroyFn != nullptr && m_spellFn != nullptr && m_suggestFn != nullptr &&
            m_freeListFn != nullptr) {
            symbolsResolved = true;
            break;
        }
        m_library.unload();
    }

    if (!symbolsResolved) {
        return;
    }

    const QByteArray affEnc = detectAffixEncoding(dictPair.first);
    m_codec = QTextCodec::codecForName(affEnc);
    if (m_codec == nullptr) {
        m_codec = QTextCodec::codecForName("UTF-8");
    }

    const QByteArray affBytes = QFile::encodeName(dictPair.first);
    const QByteArray dicBytes = QFile::encodeName(dictPair.second);
    m_handle = m_createFn(affBytes.constData(), dicBytes.constData());
    if (m_handle == nullptr) {
        m_library.unload();
        return;
    }

    m_dictionaryName = QFileInfo(dictPair.second).baseName();
    loadPersonalDictionary();
}

HunspellRuntimeChecker::~HunspellRuntimeChecker() {
    if (m_handle != nullptr && m_destroyFn != nullptr) {
        m_destroyFn(m_handle);
        m_handle = nullptr;
    }
    if (m_library.isLoaded()) {
        m_library.unload();
    }
}

bool HunspellRuntimeChecker::isAvailable() const {
    return m_handle != nullptr;
}

QString HunspellRuntimeChecker::backendName() const {
    if (!isAvailable()) {
        return QStringLiteral("Hunspell (not installed)");
    }
    return QStringLiteral("Hunspell runtime (%1)").arg(m_dictionaryName);
}

QByteArray HunspellRuntimeChecker::encodeWord(const QString &word) const {
    if (m_codec != nullptr) {
        return m_codec->fromUnicode(word);
    }
    return word.toUtf8();
}

QString HunspellRuntimeChecker::decodeWord(const char *raw) const {
    if (raw == nullptr) {
        return {};
    }
    if (m_codec != nullptr) {
        return m_codec->toUnicode(raw);
    }
    return QString::fromUtf8(raw);
}

void HunspellRuntimeChecker::loadPersonalDictionary() {
    if (m_personalDictPath.isEmpty() || !QFileInfo::exists(m_personalDictPath)) {
        return;
    }
    QFile file(m_personalDictPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }
    QTextStream in(&file);
    while (!in.atEnd()) {
        const QString word = in.readLine().trimmed();
        if (word.isEmpty()) {
            continue;
        }
        m_personalWords.insert(word);
        if (m_handle != nullptr && m_addFn != nullptr) {
            const QByteArray encoded = encodeWord(word);
            m_addFn(m_handle, encoded.constData());
        }
    }
}

bool HunspellRuntimeChecker::isCorrect(const QString &word) const {
    if (!isAvailable() || word.trimmed().isEmpty()) {
        return true;
    }
    if (m_ignoredWords.contains(word) || m_personalWords.contains(word)) {
        return true;
    }
    const QByteArray encoded = encodeWord(word);
    return m_spellFn(m_handle, encoded.constData()) != 0;
}

QStringList HunspellRuntimeChecker::suggestions(const QString &word, int maxSuggestions) const {
    QStringList result;
    if (!isAvailable() || word.trimmed().isEmpty() || maxSuggestions <= 0) {
        return result;
    }
    char **list = nullptr;
    const QByteArray encoded = encodeWord(word);
    const int count = m_suggestFn(m_handle, &list, encoded.constData());
    if (list != nullptr && count > 0) {
        const int limit = qMin(count, maxSuggestions);
        for (int i = 0; i < limit; ++i) {
            const QString decoded = decodeWord(list[i]);
            if (!decoded.isEmpty()) {
                result.append(decoded);
            }
        }
        m_freeListFn(m_handle, &list, count);
    }
    return result;
}

bool HunspellRuntimeChecker::addToPersonalDictionary(const QString &word) {
    const QString cleaned = word.trimmed();
    if (!isAvailable() || cleaned.isEmpty() || cleaned.contains(QLatin1Char('\n')) ||
        cleaned.contains(QLatin1Char('\r'))) {
        return false;
    }
    if (m_personalWords.contains(cleaned)) {
        return true;
    }
    m_personalWords.insert(cleaned);
    if (m_addFn != nullptr) {
        const QByteArray encoded = encodeWord(cleaned);
        m_addFn(m_handle, encoded.constData());
    }
    if (!m_personalDictPath.isEmpty()) {
        const QFileInfo fi(m_personalDictPath);
        QDir().mkpath(fi.absolutePath());
        QFile file(m_personalDictPath);
        if (file.open(QIODevice::Append | QIODevice::Text)) {
            file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
            QTextStream out(&file);
            out << cleaned << '\n';
        }
    }
    return true;
}

bool HunspellRuntimeChecker::ignoreWord(const QString &word) {
    const QString cleaned = word.trimmed();
    if (!isAvailable() || cleaned.isEmpty()) {
        return false;
    }
    m_ignoredWords.insert(cleaned);
    return true;
}
