/*
 * This file is part of SparkNotePad.
 *
 * Implements AES-256 authenticated encryption (AES-256-CBC + HMAC-SHA256
 * Encrypt-then-MAC with PBKDF2-HMAC-SHA256 key derivation) following
 * NIST SP 800-38A, NIST SP 800-132, and RFC 8018 standards.
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "CryptoManager.h"

#include <QFile>
#include <QFileInfo>
#include <QRandomGenerator>
#include <QCryptographicHash>
#include <QMessageAuthenticationCode>
#include <QtEndian>
#include <vector>
#include <cstring>
#include <limits>
#include <algorithm>
#include <utility>

#ifndef Q_OS_MACOS
#include <openssl/crypto.h>
#include <openssl/evp.h>
#endif

// Portable secure memory zeroing: prevents compiler optimization from eliding the memset
// (equivalent to explicit_bzero on Linux, SecureZeroMemory on Windows).
// Uses volatile pointer indirection which compilers must not eliminate.
namespace {
void secureZeroMemory(void *ptr, size_t len) noexcept {
    volatile uint8_t *p = static_cast<volatile uint8_t *>(ptr);
    for (size_t i = 0; i < len; ++i) {
        p[i] = 0;
    }
}

QByteArray computeContainerMac(const char *magic, quint32 iterBigEndian, const uint8_t *salt, const uint8_t *iv,
                               const QByteArray &cipher, const uint8_t *hmacKey, size_t hmacKeyLen) {
    QByteArray keyBytes(reinterpret_cast<const char *>(hmacKey), static_cast<qsizetype>(hmacKeyLen));
    QMessageAuthenticationCode macCalc(QCryptographicHash::Sha256, keyBytes);
    macCalc.addData(magic, static_cast<qsizetype>(CryptoManager::MAGIC_HEADER_LEN));
    macCalc.addData(reinterpret_cast<const char *>(&iterBigEndian), sizeof(iterBigEndian));
    macCalc.addData(reinterpret_cast<const char *>(salt), static_cast<qsizetype>(CryptoManager::SALT_LEN));
    macCalc.addData(reinterpret_cast<const char *>(iv), static_cast<qsizetype>(CryptoManager::IV_LEN));
    macCalc.addData(cipher);
    const QByteArray digest = macCalc.result();
    secureZeroMemory(keyBytes.data(), static_cast<size_t>(keyBytes.size()));
    return digest;
}

struct KeyScopeGuard {
    uint8_t *k1;
    size_t s1;
    uint8_t *k2;
    size_t s2;
    ~KeyScopeGuard() {
        if (k1 && s1 > 0) {
            secureZeroMemory(k1, s1);
        }
        if (k2 && s2 > 0) {
            secureZeroMemory(k2, s2);
        }
    }
};
}  // namespace

#ifdef Q_OS_MACOS
#include <CommonCrypto/CommonCryptor.h>
#include <CommonCrypto/CommonKeyDerivation.h>
#include <CommonCrypto/CommonHMAC.h>
#endif

// --- CryptoManager Implementation ---

bool CryptoManager::isEncryptedData(const QByteArray &data) {
    return data.size() >= static_cast<int>(MAGIC_HEADER_LEN) &&
           (data.startsWith(MAGIC_HEADER) || data.startsWith(LEGACY_MAGIC_HEADER));
}

bool CryptoManager::isEncryptedFile(const QString &filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray header = file.read(MAGIC_HEADER_LEN);
    file.close();
    return isEncryptedData(header);
}

bool CryptoManager::constantTimeCompare(const uint8_t *a, const uint8_t *b, size_t length) {
    uint8_t diff = 0;
    for (size_t i = 0; i < length; ++i) {
        diff |= (a[i] ^ b[i]);
    }
    return diff == 0;
}

QByteArray CryptoManager::hmacSha256(const QByteArray &data, const uint8_t *key, size_t keyLen) {
    return QMessageAuthenticationCode::hash(
        data, QByteArray(reinterpret_cast<const char *>(key), static_cast<int>(keyLen)), QCryptographicHash::Sha256);
}

bool CryptoManager::deriveKeys(const QString &passphrase, const uint8_t *salt, size_t saltLen, uint32_t iterations,
                               uint8_t *aesKey, uint8_t *hmacKey) {
    if (passphrase.isEmpty() || !salt || saltLen == 0 || iterations == 0 || !aesKey || !hmacKey) {
        return false;
    }

    QByteArray passBytes = passphrase.toUtf8();
    uint8_t derived[64]{};

#ifdef Q_OS_MACOS
    int const res = CCKeyDerivationPBKDF(kCCPBKDF2, passBytes.constData(), passBytes.size(), salt, saltLen,
                                         kCCPRFHmacAlgSHA256, iterations, derived, sizeof(derived));
    if (res != kCCSuccess) {
        secureZeroMemory(derived, sizeof(derived));
        secureZeroMemory(passBytes.data(), static_cast<size_t>(passBytes.size()));
        return false;
    }
#else
    if (passBytes.size() > std::numeric_limits<int>::max() ||
        saltLen > static_cast<size_t>(std::numeric_limits<int>::max()) ||
        iterations > static_cast<uint32_t>(std::numeric_limits<int>::max())) {
        OPENSSL_cleanse(passBytes.data(), static_cast<size_t>(passBytes.size()));
        return false;
    }
    if (PKCS5_PBKDF2_HMAC(passBytes.constData(), static_cast<int>(passBytes.size()), salt, static_cast<int>(saltLen),
                          static_cast<int>(iterations), EVP_sha256(), sizeof(derived), derived) != 1) {
        OPENSSL_cleanse(derived, sizeof(derived));
        OPENSSL_cleanse(passBytes.data(), static_cast<size_t>(passBytes.size()));
        return false;
    }
#endif

    std::memcpy(aesKey, derived, 32);
    std::memcpy(hmacKey, derived + 32, 32);
    secureZeroMemory(derived, sizeof(derived));  // CWE-316: erase key material from stack
    secureZeroMemory(passBytes.data(), static_cast<size_t>(passBytes.size()));
    return true;
}

QByteArray CryptoManager::aes256CbcEncrypt(const QByteArray &plaintext, const uint8_t *key, const uint8_t *iv) {
    if (plaintext.size() > std::numeric_limits<int>::max() - 16) {
        return QByteArray();
    }
    // Apply PKCS#7 padding
    int const padLen = 16 - static_cast<int>(plaintext.size() % 16);
    QByteArray padded = plaintext;
    padded.append(padLen, static_cast<char>(padLen));

#ifdef Q_OS_MACOS
    QByteArray ciphertext;
    ciphertext.resize(padded.size());
    size_t bytesMoved = 0;
    CCCryptorStatus const status = CCCrypt(kCCEncrypt, kCCAlgorithmAES,
                                           0,  // No hardware padding, we padded manually via PKCS#7
                                           key, kCCKeySizeAES256, iv, padded.constData(), padded.size(),
                                           ciphertext.data(), ciphertext.size(), &bytesMoved);
    secureZeroMemory(padded.data(), static_cast<size_t>(padded.size()));
    if (status == kCCSuccess) {
        ciphertext.resize(static_cast<int>(bytesMoved));
        return ciphertext;
    }
    return QByteArray();
#else
    if (!key || !iv || padded.size() > std::numeric_limits<int>::max()) {
        OPENSSL_cleanse(padded.data(), static_cast<size_t>(padded.size()));
        return QByteArray();
    }
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        OPENSSL_cleanse(padded.data(), static_cast<size_t>(padded.size()));
        return QByteArray();
    }
    QByteArray ciphertext;
    ciphertext.resize(padded.size());
    int outLen1 = 0;
    int outLen2 = 0;
    const bool ok =
        EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key, iv) == 1 && EVP_CIPHER_CTX_set_padding(ctx, 0) == 1 &&
        EVP_EncryptUpdate(ctx, reinterpret_cast<unsigned char *>(ciphertext.data()), &outLen1,
                          reinterpret_cast<const unsigned char *>(padded.constData()),
                          static_cast<int>(padded.size())) == 1 &&
        EVP_EncryptFinal_ex(ctx, reinterpret_cast<unsigned char *>(ciphertext.data()) + outLen1, &outLen2) == 1;
    EVP_CIPHER_CTX_free(ctx);
    OPENSSL_cleanse(padded.data(), static_cast<size_t>(padded.size()));
    if (!ok) {
        return QByteArray();
    }
    ciphertext.resize(outLen1 + outLen2);
    return ciphertext;
#endif
}

QByteArray CryptoManager::aes256CbcDecrypt(const QByteArray &ciphertext, const uint8_t *key, const uint8_t *iv,
                                           bool *ok) {
    if (ok) {
        *ok = false;
    }
    if (ciphertext.isEmpty() || ciphertext.size() % 16 != 0) {
        return QByteArray();
    }

    QByteArray decrypted;
    decrypted.resize(ciphertext.size());

#ifdef Q_OS_MACOS
    size_t bytesMoved = 0;
    CCCryptorStatus const status = CCCrypt(kCCDecrypt, kCCAlgorithmAES,
                                           0,  // No hardware unpadding, unpad manually to avoid padding oracle leakage
                                           key, kCCKeySizeAES256, iv, ciphertext.constData(), ciphertext.size(),
                                           decrypted.data(), decrypted.size(), &bytesMoved);
    if (status != kCCSuccess) {
        secureZeroMemory(decrypted.data(), static_cast<size_t>(decrypted.size()));
        return QByteArray();
    }
#else
    if (!key || !iv || ciphertext.size() > std::numeric_limits<int>::max()) {
        return QByteArray();
    }
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx) {
        return QByteArray();
    }
    int outLen1 = 0;
    int outLen2 = 0;
    const bool decOk =
        EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, key, iv) == 1 && EVP_CIPHER_CTX_set_padding(ctx, 0) == 1 &&
        EVP_DecryptUpdate(ctx, reinterpret_cast<unsigned char *>(decrypted.data()), &outLen1,
                          reinterpret_cast<const unsigned char *>(ciphertext.constData()),
                          static_cast<int>(ciphertext.size())) == 1 &&
        EVP_DecryptFinal_ex(ctx, reinterpret_cast<unsigned char *>(decrypted.data()) + outLen1, &outLen2) == 1;
    EVP_CIPHER_CTX_free(ctx);
    if (!decOk) {
        OPENSSL_cleanse(decrypted.data(), static_cast<size_t>(decrypted.size()));
        return QByteArray();
    }
    decrypted.resize(outLen1 + outLen2);
#endif

    // Validate PKCS#7 padding in constant time
    if (decrypted.isEmpty()) {
        return QByteArray();
    }

    const uint8_t *dataPtr = reinterpret_cast<const uint8_t *>(decrypted.constData());
    const qsizetype totalLen = decrypted.size();
    uint8_t const padVal = dataPtr[totalLen - 1];

    if (padVal == 0 || padVal > 16 || padVal > totalLen) {
        secureZeroMemory(decrypted.data(), static_cast<size_t>(decrypted.size()));
        return QByteArray();
    }

    uint8_t padDiff = 0;
    for (int i = 0; i < padVal; ++i) {
        padDiff |= (dataPtr[totalLen - 1 - i] ^ padVal);
    }

    if (padDiff != 0) {
        secureZeroMemory(decrypted.data(), static_cast<size_t>(decrypted.size()));
        return QByteArray();
    }

    decrypted.chop(padVal);
    if (ok) {
        *ok = true;
    }
    return decrypted;
}

CryptoManager::CryptoResult CryptoManager::encrypt(const QByteArray &plaintext, const QString &passphrase) {
    CryptoResult res;
    if (passphrase.isEmpty()) {
        res.errorMessage = QStringLiteral("Passphrase cannot be empty.");
        return res;
    }
    if (plaintext.size() > std::numeric_limits<int>::max() - 16) {
        res.errorMessage = QStringLiteral("Plaintext exceeds maximum supported encryption size.");
        return res;
    }

    // 1. Generate 16 bytes Salt and 16 bytes IV
    uint8_t salt[SALT_LEN];
    uint8_t iv[IV_LEN];
    QRandomGenerator::system()->fillRange(reinterpret_cast<quint32 *>(salt),  // flawfinder: ignore
                                          SALT_LEN / sizeof(quint32));
    QRandomGenerator::system()->fillRange(reinterpret_cast<quint32 *>(iv),  // flawfinder: ignore
                                          IV_LEN / sizeof(quint32));

    // 2. Derive 32 bytes AES Key + 32 bytes HMAC Key
    uint8_t aesKey[32]{};
    uint8_t hmacKey[32]{};
    // CWE-316: RAII scope guard guarantees keys are zeroed on ANY return path (including deriveKeys failure)
    const KeyScopeGuard keyGuard{aesKey, sizeof(aesKey), hmacKey, sizeof(hmacKey)};
    if (!deriveKeys(passphrase, salt, SALT_LEN, DEFAULT_PBKDF2_ITERATIONS, aesKey, hmacKey)) {
        res.errorMessage = QStringLiteral("Failed to derive encryption keys.");
        return res;
    }

    // 3. Encrypt AES-256-CBC
    const QByteArray cipher = aes256CbcEncrypt(plaintext, aesKey, iv);
    if (cipher.isEmpty() && !plaintext.isEmpty()) {
        res.errorMessage = QStringLiteral("AES encryption failed.");
        return res;
    }

    // 4. Calculate streaming HMAC-SHA256 without copying full payload buffer
    quint32 const iterBigEndian = qToBigEndian<quint32>(DEFAULT_PBKDF2_ITERATIONS);
    const QByteArray mac = computeContainerMac(MAGIC_HEADER, iterBigEndian, salt, iv, cipher, hmacKey, sizeof(hmacKey));

    // 5. Final format: Magic (8) + Iter (4) + Salt (16) + IV (16) + MAC (32) + Ciphertext
    QByteArray container;
    container.reserve(static_cast<qsizetype>(HEADER_META_LEN) + cipher.size());
    container.append(MAGIC_HEADER, static_cast<int>(MAGIC_HEADER_LEN));
    container.append(reinterpret_cast<const char *>(&iterBigEndian), sizeof(iterBigEndian));
    container.append(reinterpret_cast<const char *>(salt), static_cast<int>(SALT_LEN));
    container.append(reinterpret_cast<const char *>(iv), static_cast<int>(IV_LEN));
    container.append(mac);
    container.append(cipher);

    res.success = true;
    res.data = std::move(container);

    // CWE-316: Securely zero all key material before return to prevent stack residue
    secureZeroMemory(aesKey, sizeof(aesKey));
    secureZeroMemory(hmacKey, sizeof(hmacKey));
    return res;
}

CryptoManager::CryptoResult CryptoManager::decrypt(const QByteArray &ciphertext, const QString &passphrase) {
    CryptoResult res;
    if (passphrase.isEmpty()) {
        res.errorMessage = QStringLiteral("Passphrase cannot be empty.");
        return res;
    }
    if (plaintext.size() > std::numeric_limits<int>::max() - 16) {
        res.errorMessage = QStringLiteral("Plaintext exceeds maximum supported encryption size.");
        return res;
    }

    if (!isEncryptedData(ciphertext) || ciphertext.size() < static_cast<int>(HEADER_META_LEN)) {
        res.errorMessage = QStringLiteral("Invalid file format: not a recognized SparkNotePad encrypted file.");
        return res;
    }

    const char *ptr = ciphertext.constData();
    const char *fileMagic = ptr;
    ptr += MAGIC_HEADER_LEN;

    // Parse iterations safely without unaligned pointer cast
    quint32 iterRaw = 0;
    std::memcpy(&iterRaw, ptr, sizeof(iterRaw));
    quint32 const iterations = qFromBigEndian<quint32>(iterRaw);
    ptr += sizeof(quint32);

    if (iterations < 1000 || iterations > 5000000) {
        res.errorMessage = QStringLiteral("Invalid KDF iteration count in container.");
        return res;
    }

    // Parse salt
    const uint8_t *salt = reinterpret_cast<const uint8_t *>(ptr);
    ptr += SALT_LEN;

    // Parse IV
    const uint8_t *iv = reinterpret_cast<const uint8_t *>(ptr);
    ptr += IV_LEN;

    // Parse stored MAC
    const uint8_t *storedMac = reinterpret_cast<const uint8_t *>(ptr);

    // Remaining is ciphertext (zero-copy view bounded to ciphertext buffer lifetime)
    int const cipherOffset = static_cast<int>(HEADER_META_LEN);
    const QByteArray actualCipher =
        QByteArray::fromRawData(ciphertext.constData() + cipherOffset, ciphertext.size() - cipherOffset);

    // 1. Derive Keys
    uint8_t aesKey[32]{};
    uint8_t hmacKey[32]{};
    // CWE-316: RAII scope guard guarantees keys are zeroed on ANY return path (including deriveKeys failure)
    const KeyScopeGuard keyGuard{aesKey, sizeof(aesKey), hmacKey, sizeof(hmacKey)};
    if (!deriveKeys(passphrase, salt, SALT_LEN, iterations, aesKey, hmacKey)) {
        res.errorMessage = QStringLiteral("Key derivation failed.");
        return res;
    }

    // 2. Compute and verify HMAC-SHA256 in streaming mode
    const QByteArray calculatedMac =
        computeContainerMac(fileMagic, iterRaw, salt, iv, actualCipher, hmacKey, sizeof(hmacKey));

    if (!constantTimeCompare(reinterpret_cast<const uint8_t *>(calculatedMac.constData()), storedMac, MAC_LEN)) {
        res.errorMessage = QStringLiteral("Incorrect passphrase or file has been corrupted/tampered with.");
        return res;
    }

    // 3. Decrypt ciphertext
    bool decryptOk = false;
    const QByteArray plaintext = aes256CbcDecrypt(actualCipher, aesKey, iv, &decryptOk);
    if (!decryptOk) {
        res.errorMessage = QStringLiteral("Decryption failed: corrupted data padding.");
        return res;
    }

    // CWE-316: Securely zero all key material before return to prevent stack residue
    secureZeroMemory(aesKey, sizeof(aesKey));
    secureZeroMemory(hmacKey, sizeof(hmacKey));

    res.success = true;
    res.data = plaintext;
    return res;
}

CryptoManager::StrengthResult CryptoManager::evaluatePasswordStrength(const QString &passphrase) {
    StrengthResult res;
    const qsizetype len = passphrase.length();
    if (len == 0) {
        res.strength = PasswordStrength::VeryWeak;
        res.score = 0;
        res.label = QStringLiteral("Empty");
        return res;
    }

    int score = 0;

    // Length score (up to 35 pts)
    if (len >= 16) {
        score += 35;
    } else if (len >= 12) {
        score += 25;
    } else if (len >= 8) {
        score += 15;
    } else {
        score += 5;
    }

    // Character varieties
    bool hasLower = false, hasUpper = false, hasDigit = false, hasSymbol = false;
    for (const QChar &ch : passphrase) {
        if (ch.isLower()) {
            hasLower = true;
        } else if (ch.isUpper()) {
            hasUpper = true;
        } else if (ch.isDigit()) {
            hasDigit = true;
        } else {
            hasSymbol = true;
        }
    }

    int varietyCount = 0;
    if (hasLower) {
        score += 10;
        varietyCount++;
    }
    if (hasUpper) {
        score += 15;
        varietyCount++;
    }
    if (hasDigit) {
        score += 15;
        varietyCount++;
    }
    if (hasSymbol) {
        score += 20;
        varietyCount++;
    }

    // Variety combo bonus
    if (varietyCount >= 4) {
        score += 10;
    } else if (varietyCount >= 3) {
        score += 5;
    }

    // Penalties for common patterns
    const QString lower = passphrase.toLower();
    if (lower.contains(QStringLiteral("password")) || lower.contains(QStringLiteral("123456")) ||
        lower.contains(QStringLiteral("qwerty")) || lower.contains(QStringLiteral("admin"))) {
        score -= 25;
    }

    score = std::clamp(score, 0, 100);
    res.score = score;

    if (score < 25) {
        res.strength = PasswordStrength::VeryWeak;
        res.label = QStringLiteral("Very Weak");
    } else if (score < 50) {
        res.strength = PasswordStrength::Weak;
        res.label = QStringLiteral("Weak");
    } else if (score < 70) {
        res.strength = PasswordStrength::Fair;
        res.label = QStringLiteral("Fair");
    } else if (score < 85) {
        res.strength = PasswordStrength::Good;
        res.label = QStringLiteral("Good");
    } else {
        res.strength = PasswordStrength::Strong;
        res.label = QStringLiteral("Strong");
    }

    return res;
}
