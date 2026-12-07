/*
 * This file is part of SparkNotePad.
 *
 * Adapted from Notepad4 (zufuliu/notepad4, Encoding.c) and Notepad3 (rizonesoft/Notepad3)
 * with Mozilla Universal Charset Detector (uchardet).
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "EncodingDetector.h"

#include <memory>

#ifdef SNP_USE_SIMDUTF
#include "simdutf.h"
#endif
#include "uchardet.h"

#include <QFile>
#include <algorithm>
#include <QStringDecoder>
#include <QStringEncoder>
#include <QTextCodec>
#include <QRegularExpression>
#include <QtGlobal>

#define BOM_UTF8_BYTES QByteArrayLiteral("\xEF\xBB\xBF")
#define BOM_UTF32LE_BYTES QByteArrayLiteral("\xFF\xFE\x00\x00")
#define BOM_UTF32BE_BYTES QByteArrayLiteral("\x00\x00\xFE\xFF")
#define BOM_UTF16LE_BYTES QByteArrayLiteral("\xFF\xFE")
#define BOM_UTF16BE_BYTES QByteArrayLiteral("\xFE\xFF")

EncodingDetector::DetectionResult EncodingDetector::detect(const QByteArray &data, bool autoDetect) {
    DetectionResult result;
    if (data.isEmpty()) {
        result.encoding = QStringLiteral("UTF-8");
        result.friendlyName = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("Empty Document");
        return result;
    }

    // Stage 1: Explicit Byte Order Mark (BOM)
    if (detectBom(data, result)) {
        result.friendlyName = formatDisplayName(result.encoding, result.bomType);
        return result;
    }

    // If auto-detection is disabled, default directly to UTF-8 without heuristic probing
    if (!autoDetect) {
        result.encoding = QStringLiteral("UTF-8");
        result.friendlyName = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("Default UTF-8 (Auto-Detect Disabled)");
        return result;
    }

    // Stage 2: Heuristic UTF-16 without BOM (interleaved NULs)
    if (detectInterleavedUtf16(data, result)) {
        result.friendlyName = formatDisplayName(result.encoding, result.bomType);
        return result;
    }

    // Stage 3: Document Header Declaration (XML, HTML, Python/Ruby coding cookies, CSS)
    if (detectHeaderDeclaration(data, result)) {
        result.friendlyName = formatDisplayName(result.encoding, result.bomType);
        return result;
    }

    // Stage 4: Strict RFC 3629 / W3C UTF-8 Validation
    if (detectStrictUtf8(data, result)) {
        result.friendlyName = formatDisplayName(result.encoding, result.bomType);
        return result;
    }

    // Stage 5: Mozilla Universal Charset Detector (uchardet)
    if (detectUchardet(data, result)) {
        result.friendlyName = formatDisplayName(result.encoding, result.bomType);
        return result;
    }

    // Stage 6: Fallback for 8-bit text with high-order bytes (>= 0x80)
    const bool hasHighBytes =
        std::any_of(data.cbegin(), data.cend(), [](char c) { return static_cast<unsigned char>(c) >= 0x80; });

    if (hasHighBytes) {
        result.encoding = QStringLiteral("windows-1252");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 60;
        result.detectionMethod = QStringLiteral("ANSI / Windows-1252 Fallback");
    } else {
        result.encoding = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 90;
        result.detectionMethod = QStringLiteral("ASCII Default");
    }

    result.friendlyName = formatDisplayName(result.encoding, result.bomType);
    return result;
}

bool EncodingDetector::detectBom(const QByteArray &data, DetectionResult &result) {
    if (data.startsWith(BOM_UTF8_BYTES)) {
        result.encoding = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::Utf8;
        result.bomLength = 3;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("UTF-8 BOM");
        return true;
    }
    if (data.startsWith(BOM_UTF32LE_BYTES)) {
        result.encoding = QStringLiteral("UTF-32LE");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 4;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("UTF-32LE BOM");
        return true;
    }
    if (data.startsWith(BOM_UTF32BE_BYTES)) {
        result.encoding = QStringLiteral("UTF-32BE");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 4;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("UTF-32BE BOM");
        return true;
    }
    if (data.startsWith(BOM_UTF16LE_BYTES)) {
        result.encoding = QStringLiteral("UTF-16LE");
        result.bomType = ScintillaNext::BomType::Utf16LE;
        result.bomLength = 2;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("UTF-16LE BOM");
        return true;
    }
    if (data.startsWith(BOM_UTF16BE_BYTES)) {
        result.encoding = QStringLiteral("UTF-16BE");
        result.bomType = ScintillaNext::BomType::Utf16BE;
        result.bomLength = 2;
        result.confidence = 100;
        result.detectionMethod = QStringLiteral("UTF-16BE BOM");
        return true;
    }
    return false;
}

EncodingDetector::DetectionResult EncodingDetector::detect3PointSample(QFile &file, bool autoDetect) {
    if (!file.isOpen() || file.size() <= 65536) {
        return detect(file.peek(65536), autoDetect);
    }

    const qint64 total = file.size();
    constexpr qint64 CHUNK = 16384;  // 16 KB

    const qint64 origPos = file.pos();
    file.seek(0);
    const QByteArray head = file.read(CHUNK);

    DetectionResult bomResult;
    if (detectBom(head, bomResult)) {
        bomResult.friendlyName = formatDisplayName(bomResult.encoding, bomResult.bomType);
        file.seek(origPos);
        return bomResult;
    }

    const qint64 midPos = qMax<qint64>(0, (total / 2) - (CHUNK / 2));
    file.seek(midPos);
    const QByteArray mid = file.read(CHUNK);

    const qint64 tailPos = qMax<qint64>(0, total - CHUNK);
    file.seek(tailPos);
    const QByteArray tail = file.read(CHUNK);

    file.seek(origPos);

    QByteArray compositeSample;
    compositeSample.reserve(head.size() + mid.size() + tail.size());
    compositeSample.append(head);
    compositeSample.append(mid);
    compositeSample.append(tail);

    DetectionResult res = detect(compositeSample, autoDetect);
    res.detectionMethod += QStringLiteral(" (3-Point Head/Mid/Tail Sample)");
    return res;
}

bool EncodingDetector::detectInterleavedUtf16(const QByteArray &data, DetectionResult &result) {
    const int sampleSize = qMin(static_cast<int>(data.size()), 4096);
    if (sampleSize < 16) {
        return false;
    }

    int nullsEven = 0;
    int nullsOdd = 0;
    int asciiEven = 0;
    int asciiOdd = 0;

    for (int i = 0; i < sampleSize; ++i) {
        const unsigned char c = static_cast<unsigned char>(data.at(i));
        const bool isAscii = (c >= 0x20 && c <= 0x7E) || c == '\t' || c == '\r' || c == '\n';
        if (i % 2 == 0) {
            if (c == 0x00) {
                nullsEven++;
            }
            if (isAscii) {
                asciiEven++;
            }
        } else {
            if (c == 0x00) {
                nullsOdd++;
            }
            if (isAscii) {
                asciiOdd++;
            }
        }
    }

    const int totalPairs = sampleSize / 2;
    // UTF-16LE: High byte is 0x00 (odd index), low byte is ASCII (even index)
    if (nullsOdd >= totalPairs * 0.70 && nullsEven <= totalPairs * 0.05 && asciiEven >= totalPairs * 0.60) {
        result.encoding = QStringLiteral("UTF-16LE");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 90;
        result.detectionMethod = QStringLiteral("UTF-16LE (Interleaved NULs)");
        return true;
    }

    // UTF-16BE: High byte is 0x00 (even index), low byte is ASCII (odd index)
    if (nullsEven >= totalPairs * 0.70 && nullsOdd <= totalPairs * 0.05 && asciiOdd >= totalPairs * 0.60) {
        result.encoding = QStringLiteral("UTF-16BE");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 90;
        result.detectionMethod = QStringLiteral("UTF-16BE (Interleaved NULs)");
        return true;
    }

    return false;
}

bool EncodingDetector::detectHeaderDeclaration(const QByteArray &data, DetectionResult &result) {
    const int headLen = qMin(static_cast<int>(data.size()), 2048);
    const QString head = QString::fromLatin1(data.constData(), headLen);

    // 1. XML: <?xml version="1.0" encoding="XYZ"?>
    static const QRegularExpression xmlRegex(QStringLiteral(R"(<\?xml\s+[^>]*encoding=["']([a-zA-Z0-9_\-]+)["'])"),
                                             QRegularExpression::CaseInsensitiveOption);
    const auto xmlMatch = xmlRegex.match(head);
    if (xmlMatch.hasMatch()) {
        QString enc = canonicalizeEncodingName(xmlMatch.captured(1));
        if (isSupportedEncoding(enc)) {
            result.encoding = std::move(enc);
            result.bomType = ScintillaNext::BomType::None;
            result.bomLength = 0;
            result.confidence = 95;
            result.detectionMethod = QStringLiteral("XML Declaration");
            return true;
        }
    }

    // 2. HTML: <meta charset="XYZ"> or <meta http-equiv="Content-Type" content="...; charset=XYZ">
    static const QRegularExpression htmlRegex1(QStringLiteral(R"(<meta\s+[^>]*charset=["']?([a-zA-Z0-9_\-]+)["']?)"),
                                               QRegularExpression::CaseInsensitiveOption);
    const auto htmlMatch1 = htmlRegex1.match(head);
    if (htmlMatch1.hasMatch()) {
        QString enc = canonicalizeEncodingName(htmlMatch1.captured(1));
        if (isSupportedEncoding(enc)) {
            result.encoding = std::move(enc);
            result.bomType = ScintillaNext::BomType::None;
            result.bomLength = 0;
            result.confidence = 95;
            result.detectionMethod = QStringLiteral("HTML charset");
            return true;
        }
    }

    static const QRegularExpression htmlRegex2(
        QStringLiteral(R"(<meta\s+[^>]*content=["'][^"']*charset=([a-zA-Z0-9_\-]+)["'])"),
        QRegularExpression::CaseInsensitiveOption);
    const auto htmlMatch2 = htmlRegex2.match(head);
    if (htmlMatch2.hasMatch()) {
        QString enc = canonicalizeEncodingName(htmlMatch2.captured(1));
        if (isSupportedEncoding(enc)) {
            result.encoding = std::move(enc);
            result.bomType = ScintillaNext::BomType::None;
            result.bomLength = 0;
            result.confidence = 95;
            result.detectionMethod = QStringLiteral("HTML Content-Type charset");
            return true;
        }
    }

    // 3. Shebang / Python / Ruby coding cookies: # -*- coding: utf-8 -*- or # coding=utf-8
    static const QRegularExpression cookieRegex(
        QStringLiteral(R"(^[#;].*coding[:=]\s*([a-zA-Z0-9_\-]+))"),
        QRegularExpression::CaseInsensitiveOption | QRegularExpression::MultilineOption);
    const auto cookieMatch = cookieRegex.match(head);
    if (cookieMatch.hasMatch()) {
        QString enc = canonicalizeEncodingName(cookieMatch.captured(1));
        if (isSupportedEncoding(enc)) {
            result.encoding = std::move(enc);
            result.bomType = ScintillaNext::BomType::None;
            result.bomLength = 0;
            result.confidence = 95;
            result.detectionMethod = QStringLiteral("Script Coding Cookie");
            return true;
        }
    }

    // 4. CSS: @charset "XYZ";
    static const QRegularExpression cssRegex(QStringLiteral(R"(@charset\s+["']([a-zA-Z0-9_\-]+)["'])"),
                                             QRegularExpression::CaseInsensitiveOption);
    const auto cssMatch = cssRegex.match(head);
    if (cssMatch.hasMatch()) {
        QString enc = canonicalizeEncodingName(cssMatch.captured(1));
        if (isSupportedEncoding(enc)) {
            result.encoding = std::move(enc);
            result.bomType = ScintillaNext::BomType::None;
            result.bomLength = 0;
            result.confidence = 95;
            result.detectionMethod = QStringLiteral("CSS @charset");
            return true;
        }
    }

    return false;
}

bool EncodingDetector::detectStrictUtf8(const QByteArray &data, DetectionResult &result) {
    const int len = qMin(static_cast<int>(data.size()), 65536);
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(data.constData());

#ifdef SNP_USE_SIMDUTF
    const char *raw = reinterpret_cast<const char *>(bytes);
    const size_t ulen = static_cast<size_t>(len);
    const simdutf::result utf8Res = simdutf::validate_utf8_with_errors(raw, ulen);
    const bool truncatedAtSampleBoundary = (data.size() > len && utf8Res.error == simdutf::TOO_SHORT &&
                                            utf8Res.count > 0 && ulen >= 3 && utf8Res.count >= ulen - 3);
    if (utf8Res.error != simdutf::SUCCESS && !truncatedAtSampleBoundary) {
        return false;
    }
    const size_t validPrefixLen = (utf8Res.error == simdutf::SUCCESS) ? ulen : utf8Res.count;
    const bool pureAscii = simdutf::validate_ascii(raw, validPrefixLen);
    if (!pureAscii && validPrefixLen > 0) {
        result.encoding = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 95;
        result.detectionMethod = QStringLiteral("Strict UTF-8 Validator");
        return true;
    }
    if (pureAscii && validPrefixLen > 0) {
        result.encoding = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 90;
        result.detectionMethod = QStringLiteral("ASCII (UTF-8 Compatible)");
        return true;
    }
    return false;
#else
    int validUtf8Count = 0;
    int asciiCount = 0;
    int i = 0;

    while (i < len) {
        const unsigned char b0 = bytes[i];
        if (b0 < 0x80) {
            asciiCount++;
            i++;
        } else if ((b0 >= 0xC2) && (b0 <= 0xDF)) {
            // 2-byte sequence
            if (i + 1 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            if (b1 < 0x80 || b1 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 2;
        } else if (b0 == 0xE0) {
            // 3-byte sequence starting with 0xE0
            if (i + 2 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            const unsigned char b2 = bytes[i + 2];
            if (b1 < 0xA0 || b1 > 0xBF || b2 < 0x80 || b2 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 3;
        } else if ((b0 >= 0xE1 && b0 <= 0xEC) || b0 == 0xEE || b0 == 0xEF) {
            // 3-byte sequence
            if (i + 2 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            const unsigned char b2 = bytes[i + 2];
            if (b1 < 0x80 || b1 > 0xBF || b2 < 0x80 || b2 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 3;
        } else if (b0 == 0xED) {
            // 3-byte sequence starting with 0xED (exclude surrogates U+D800..U+DFFF)
            if (i + 2 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            const unsigned char b2 = bytes[i + 2];
            if (b1 < 0x80 || b1 > 0x9F || b2 < 0x80 || b2 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 3;
        } else if (b0 == 0xF0) {
            // 4-byte sequence starting with 0xF0
            if (i + 3 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            const unsigned char b2 = bytes[i + 2];
            const unsigned char b3 = bytes[i + 3];
            if (b1 < 0x90 || b1 > 0xBF || b2 < 0x80 || b2 > 0xBF || b3 < 0x80 || b3 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 4;
        } else if (b0 >= 0xF1 && b0 <= 0xF3) {
            // 4-byte sequence
            if (i + 3 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            const unsigned char b2 = bytes[i + 2];
            const unsigned char b3 = bytes[i + 3];
            if (b1 < 0x80 || b1 > 0xBF || b2 < 0x80 || b2 > 0xBF || b3 < 0x80 || b3 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 4;
        } else if (b0 == 0xF4) {
            // 4-byte sequence starting with 0xF4 (limit to U+10FFFF)
            if (i + 3 >= len) {
                break;
            }
            const unsigned char b1 = bytes[i + 1];
            const unsigned char b2 = bytes[i + 2];
            const unsigned char b3 = bytes[i + 3];
            if (b1 < 0x80 || b1 > 0x8F || b2 < 0x80 || b2 > 0xBF || b3 < 0x80 || b3 > 0xBF) {
                return false;
            }
            validUtf8Count++;
            i += 4;
        } else {
            return false;
        }
    }

    if (validUtf8Count > 0) {
        result.encoding = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 95;
        result.detectionMethod = QStringLiteral("Strict UTF-8 Validator");
        return true;
    }

    if (asciiCount > 0 && validUtf8Count == 0) {
        result.encoding = QStringLiteral("UTF-8");
        result.bomType = ScintillaNext::BomType::None;
        result.bomLength = 0;
        result.confidence = 90;
        result.detectionMethod = QStringLiteral("ASCII (UTF-8 Compatible)");
        return true;
    }

    return false;
#endif
}

bool EncodingDetector::detectUchardet(const QByteArray &data, DetectionResult &result) {
    struct UchardetDeleter {
        void operator()(uchardet_t handle) const noexcept {
            if (handle != nullptr) {
                uchardet_delete(handle);
            }
        }
    };

    const std::unique_ptr<struct uchardet, UchardetDeleter> ud(uchardet_new());
    if (!ud) {
        return false;
    }

    const size_t sampleLen = static_cast<size_t>(qMin(static_cast<int>(data.size()), 65536));
    const int err = uchardet_handle_data(ud.get(), data.constData(), sampleLen);
    uchardet_data_end(ud.get());

    if (err == 0) {
        const char *cs = uchardet_get_charset(ud.get());
        if (cs != nullptr && cs[0] != '\0') {
            const QString detected = canonicalizeEncodingName(QString::fromLatin1(cs));
            if (isSupportedEncoding(detected)) {
                result.encoding = detected;
                result.bomType = ScintillaNext::BomType::None;
                result.bomLength = 0;
                result.confidence = 85;
                result.detectionMethod = QStringLiteral("Mozilla uchardet");
                return true;
            }
        }
    }

    return false;
}

QByteArray EncodingDetector::extractIncompleteTail(QByteArray &chunk, const QString &encodingName, bool isFinalChunk) {
    if (isFinalChunk || chunk.isEmpty()) {
        return {};
    }

    const QString encUpper = encodingName.toUpper();
    const qsizetype size = chunk.size();

    if (encUpper == QStringLiteral("UTF-8")) {
        // Scan at most 3 trailing bytes for an incomplete UTF-8 sequence
        qsizetype leadIdx = size - 1;
        qsizetype contCount = 0;
        while (leadIdx >= 0 && contCount < 3 && (static_cast<unsigned char>(chunk.at(leadIdx)) & 0xC0U) == 0x80U) {
            --leadIdx;
            ++contCount;
        }
        if (leadIdx >= 0 && leadIdx >= size - 3) {
            const auto leadByte = static_cast<unsigned char>(chunk.at(leadIdx));
            qsizetype expectedLen = 0;
            if ((leadByte & 0xE0U) == 0xC0U) {
                expectedLen = 2;
            } else if ((leadByte & 0xF0U) == 0xE0U) {
                expectedLen = 3;
            } else if ((leadByte & 0xF8U) == 0xF0U) {
                expectedLen = 4;
            }
            const qsizetype availableLen = size - leadIdx;
            if (expectedLen > 0 && availableLen < expectedLen) {
                const QByteArray tail = chunk.mid(leadIdx);
                chunk.truncate(leadIdx);
                return tail;
            }
        }
        return {};
    }

    if (encUpper == QStringLiteral("UTF-16LE") || encUpper == QStringLiteral("UTF-16BE")) {
        const bool isBE = (encUpper == QStringLiteral("UTF-16BE"));
        const qsizetype odd = size % 2;
        const qsizetype alignedLen = size - odd;
        qsizetype cutLen = odd;
        if (alignedLen >= 2) {
            const auto b0 = static_cast<unsigned char>(chunk.at(alignedLen - 2));
            const auto b1 = static_cast<unsigned char>(chunk.at(alignedLen - 1));
            const auto codeUnit = static_cast<quint16>(isBE ? ((b0 << 8U) | b1) : (b0 | (b1 << 8U)));
            if (codeUnit >= 0xD800U && codeUnit <= 0xDBFFU) {
                cutLen += 2;
            }
        }
        if (cutLen > 0 && cutLen < size) {
            const qsizetype cutStart = size - cutLen;
            const QByteArray tail = chunk.mid(cutStart);
            chunk.truncate(cutStart);
            return tail;
        }
        return {};
    }

    if (encUpper == QStringLiteral("UTF-32LE") || encUpper == QStringLiteral("UTF-32BE")) {
        const qsizetype rem = size % 4;
        if (rem > 0 && rem < size) {
            const QByteArray tail = chunk.mid(size - rem);
            chunk.truncate(size - rem);
            return tail;
        }
    }

    return {};
}

QByteArray EncodingDetector::decodeToUtf8(const QByteArray &data, const QString &encodingName,
                                          ScintillaNext::BomType bom, bool *ok) {
    if (ok) {
        *ok = true;
    }
    const QString encUpper = encodingName.toUpper();

    // 1. Direct UTF-8
    if (encUpper == QStringLiteral("UTF-8") || encUpper == QStringLiteral("ASCII") ||
        encUpper == QStringLiteral("US-ASCII")) {
        int offset = 0;
        if (bom == ScintillaNext::BomType::Utf8 && data.startsWith(BOM_UTF8_BYTES)) {
            offset = 3;
        }
        return data.mid(offset);
    }

    // 2. UTF-16
    if (encUpper == QStringLiteral("UTF-16LE") || encUpper == QStringLiteral("UTF-16BE")) {
        const bool isBE = (encUpper == QStringLiteral("UTF-16BE"));
        int offset = 0;
        if ((isBE && data.startsWith(BOM_UTF16BE_BYTES)) || (!isBE && data.startsWith(BOM_UTF16LE_BYTES))) {
            offset = 2;
        }

        QStringDecoder decoder(isBE ? QStringDecoder::Utf16BE : QStringDecoder::Utf16LE);
        const QString text = decoder(QByteArrayView(data.constData() + offset, data.size() - offset));
        return text.toUtf8();
    }

    // 3. General Multi-byte and 8-bit Encodings via QTextCodec
    const QTextCodec *codec = QTextCodec::codecForName(encodingName.toUtf8());
    if (!codec) {
        codec = QTextCodec::codecForName(canonicalizeEncodingName(encodingName).toUtf8());
    }
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }

    if (codec) {
        int offset = 0;
        if (bom == ScintillaNext::BomType::Utf8 && data.startsWith(BOM_UTF8_BYTES)) {
            offset = 3;
        }
        const QString text = codec->toUnicode(data.constData() + offset, static_cast<int>(data.size() - offset));
        return text.toUtf8();
    }

    if (ok) {
        *ok = false;
    }
    return data;
}

QByteArray EncodingDetector::encodeFromUtf8(const QByteArray &utf8Data, const QString &encodingName,
                                            ScintillaNext::BomType bom, bool *ok) {
    if (ok) {
        *ok = true;
    }
    const QString encUpper = encodingName.toUpper();

    QByteArray bomBytes;
    switch (bom) {
        case ScintillaNext::BomType::Utf8:
            bomBytes = BOM_UTF8_BYTES;
            break;
        case ScintillaNext::BomType::Utf16LE:
            bomBytes = BOM_UTF16LE_BYTES;
            break;
        case ScintillaNext::BomType::Utf16BE:
            bomBytes = BOM_UTF16BE_BYTES;
            break;
        case ScintillaNext::BomType::None:
            break;
    }

    // 1. Target is UTF-8
    if (encUpper == QStringLiteral("UTF-8") || encUpper == QStringLiteral("ASCII")) {
        return bomBytes + utf8Data;
    }

    // 2. Target is UTF-16
    if (encUpper == QStringLiteral("UTF-16LE") || encUpper == QStringLiteral("UTF-16BE")) {
        const bool isBE = (encUpper == QStringLiteral("UTF-16BE"));
        QStringEncoder encoder(isBE ? QStringEncoder::Utf16BE : QStringEncoder::Utf16LE);
        const QString text = QString::fromUtf8(utf8Data);
        return bomBytes + encoder(text);
    }

    // 3. Other encodings via QTextCodec
    const QTextCodec *codec = QTextCodec::codecForName(encodingName.toUtf8());
    if (!codec) {
        codec = QTextCodec::codecForName(canonicalizeEncodingName(encodingName).toUtf8());
    }
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }

    if (codec) {
        const QString text = QString::fromUtf8(utf8Data);
        const QByteArray encoded = codec->fromUnicode(text);
        return bomBytes + encoded;
    }

    if (ok) {
        *ok = false;
    }
    return bomBytes + utf8Data;
}

QString EncodingDetector::canonicalizeEncodingName(const QString &rawName) {
    QString s = rawName.trimmed();
    const QString lower = s.toLower().remove('-').remove('_');

    if (lower == "utf8") {
        return QStringLiteral("UTF-8");
    }
    if (lower == "utf16" || lower == "utf16le") {
        return QStringLiteral("UTF-16LE");
    }
    if (lower == "utf16be") {
        return QStringLiteral("UTF-16BE");
    }
    if (lower == "ascii" || lower == "usascii") {
        return QStringLiteral("UTF-8");
    }
    if (lower == "cp1252" || lower == "windows1252" || lower == "win1252" || lower == "ansi") {
        return QStringLiteral("windows-1252");
    }
    if (lower == "latin1" || lower == "iso88591") {
        return QStringLiteral("ISO-8859-1");
    }
    if (lower == "latin9" || lower == "iso885915") {
        return QStringLiteral("ISO-8859-15");
    }
    if (lower == "cp1250" || lower == "windows1250" || lower == "win1250") {
        return QStringLiteral("windows-1250");
    }
    if (lower == "cp1251" || lower == "windows1251" || lower == "win1251") {
        return QStringLiteral("windows-1251");
    }
    if (lower == "cp1253" || lower == "windows1253") {
        return QStringLiteral("windows-1253");
    }
    if (lower == "cp1254" || lower == "windows1254") {
        return QStringLiteral("windows-1254");
    }
    if (lower == "cp1255" || lower == "windows1255") {
        return QStringLiteral("windows-1255");
    }
    if (lower == "cp1256" || lower == "windows1256") {
        return QStringLiteral("windows-1256");
    }
    if (lower == "cp1257" || lower == "windows1257") {
        return QStringLiteral("windows-1257");
    }
    if (lower == "sjis" || lower == "shiftjis" || lower == "cp932") {
        return QStringLiteral("Shift-JIS");
    }
    if (lower == "eucjp") {
        return QStringLiteral("EUC-JP");
    }
    if (lower == "gb2312" || lower == "gbk" || lower == "gb18030" || lower == "cp936") {
        return QStringLiteral("GB18030");
    }
    if (lower == "big5" || lower == "big5hkscs" || lower == "cp950") {
        return QStringLiteral("Big5");
    }
    if (lower == "euckr" || lower == "cp949") {
        return QStringLiteral("EUC-KR");
    }
    if (lower == "koi8r") {
        return QStringLiteral("KOI8-R");
    }
    if (lower == "koi8u") {
        return QStringLiteral("KOI8-U");
    }
    if (lower == "cp437" || lower == "ibm437" || lower == "oem437") {
        return QStringLiteral("IBM850");
    }
    if (lower == "macroman" || lower == "macintosh") {
        return QStringLiteral("macintosh");
    }

    return s;
}

bool EncodingDetector::isSupportedEncoding(const QString &encodingName) {
    const QString encUpper = encodingName.toUpper();
    if (encUpper == "UTF-8" || encUpper == "UTF-16LE" || encUpper == "UTF-16BE") {
        return true;
    }

    const QTextCodec *codec = QTextCodec::codecForName(encodingName.toUtf8());
    return codec != nullptr;
}

QString EncodingDetector::formatDisplayName(const QString &encodingName, ScintillaNext::BomType bom) {
    const QString encUpper = encodingName.toUpper();
    if (encUpper == "UTF-8") {
        return (bom == ScintillaNext::BomType::Utf8) ? QStringLiteral("UTF-8 BOM") : QStringLiteral("UTF-8");
    }
    if (encUpper == "UTF-16LE") {
        return (bom == ScintillaNext::BomType::Utf16LE) ? QStringLiteral("UTF-16LE BOM") : QStringLiteral("UTF-16LE");
    }
    if (encUpper == "UTF-16BE") {
        return (bom == ScintillaNext::BomType::Utf16BE) ? QStringLiteral("UTF-16BE BOM") : QStringLiteral("UTF-16BE");
    }
    if (encodingName.compare("windows-1252", Qt::CaseInsensitive) == 0) {
        return QStringLiteral("Windows-1252 (ANSI)");
    }
    return encodingName;
}

QList<EncodingDetector::EncodingInfo> EncodingDetector::supportedEncodings() {
    return {
        // Unicode
        {QStringLiteral("UTF-8"), QStringLiteral("Unicode"), QStringLiteral("UTF-8")},
        {QStringLiteral("UTF-16LE"), QStringLiteral("Unicode"), QStringLiteral("UTF-16 Little Endian (LE)")},
        {QStringLiteral("UTF-16BE"), QStringLiteral("Unicode"), QStringLiteral("UTF-16 Big Endian (BE)")},

        // Western European & ANSI
        {QStringLiteral("windows-1252"), QStringLiteral("Western European"),
         QStringLiteral("Windows-1252 (ANSI / Western)")},
        {QStringLiteral("ISO-8859-1"), QStringLiteral("Western European"), QStringLiteral("ISO-8859-1 (Latin-1)")},
        {QStringLiteral("ISO-8859-15"), QStringLiteral("Western European"), QStringLiteral("ISO-8859-15 (Latin-9)")},
        {QStringLiteral("macintosh"), QStringLiteral("Western European"), QStringLiteral("Macintosh (Mac Roman)")},
        {QStringLiteral("IBM850"), QStringLiteral("Legacy DOS/OEM"), QStringLiteral("DOS-850 (Western European)")},

        // Central & Eastern European
        {QStringLiteral("windows-1250"), QStringLiteral("Central European"),
         QStringLiteral("Windows-1250 (Central European)")},
        {QStringLiteral("ISO-8859-2"), QStringLiteral("Central European"),
         QStringLiteral("ISO-8859-2 (Central European)")},

        // Cyrillic
        {QStringLiteral("windows-1251"), QStringLiteral("Cyrillic"), QStringLiteral("Windows-1251 (Cyrillic)")},
        {QStringLiteral("KOI8-R"), QStringLiteral("Cyrillic"), QStringLiteral("KOI8-R (Russian)")},
        {QStringLiteral("KOI8-U"), QStringLiteral("Cyrillic"), QStringLiteral("KOI8-U (Ukrainian)")},

        // East Asian
        {QStringLiteral("Shift-JIS"), QStringLiteral("East Asian"), QStringLiteral("Shift-JIS (Japanese)")},
        {QStringLiteral("EUC-JP"), QStringLiteral("East Asian"), QStringLiteral("EUC-JP (Japanese)")},
        {QStringLiteral("GB18030"), QStringLiteral("East Asian"), QStringLiteral("GB18030 / GBK (Simplified Chinese)")},
        {QStringLiteral("Big5"), QStringLiteral("East Asian"), QStringLiteral("Big5 (Traditional Chinese)")},
        {QStringLiteral("EUC-KR"), QStringLiteral("East Asian"), QStringLiteral("EUC-KR (Korean)")},

        // Middle Eastern & Mediterranean
        {QStringLiteral("windows-1256"), QStringLiteral("Middle Eastern"), QStringLiteral("Windows-1256 (Arabic)")},
        {QStringLiteral("windows-1255"), QStringLiteral("Middle Eastern"), QStringLiteral("Windows-1255 (Hebrew)")},
        {QStringLiteral("windows-1254"), QStringLiteral("Middle Eastern"), QStringLiteral("Windows-1254 (Turkish)")},
        {QStringLiteral("windows-1253"), QStringLiteral("Middle Eastern"), QStringLiteral("Windows-1253 (Greek)")},

        // Baltic
        {QStringLiteral("windows-1257"), QStringLiteral("Baltic"), QStringLiteral("Windows-1257 (Baltic)")}};
}
