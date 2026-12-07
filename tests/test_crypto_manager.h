#pragma once
/*
 * SparkNotePad Cryptographic Engine Unit Tests
 * Verifies AES-256-CBC + HMAC-SHA256 (Encrypt-then-MAC) implementation,
 * dual-format container support (SPKENC01 / NSPENC01), and tamper-resistance.
 */

#include <QObject>
#include <QTest>
#include <array>
#include <cstddef>
#include "utils/CryptoManager.h"

class TestCryptoManager : public QObject {
    Q_OBJECT

private slots:
    void testAesRoundtrip() const {
        const QByteArray plain = "Confidential SparkNotePad Source Code 2026!";
        const auto pass = QStringLiteral("UltraSecurePassword#123");

        const auto enc = CryptoManager::encrypt(plain, pass);
        QVERIFY(enc.success);
        QVERIFY(!enc.data.isEmpty());
        QVERIFY(enc.data != plain);
        QVERIFY(CryptoManager::isEncryptedData(enc.data));

        const auto dec = CryptoManager::decrypt(enc.data, pass);
        QVERIFY(dec.success);
        QCOMPARE(dec.data, plain);
    }

    void testWrongPassphraseRejection() const {
        const QByteArray plain = "Sensitive user notes that must remain confidential.";
        const auto correctPass = QStringLiteral("CorrectMasterKey_2026$");
        const auto wrongPass = QStringLiteral("IncorrectMasterKey_2026$");

        const auto enc = CryptoManager::encrypt(plain, correctPass);
        QVERIFY(enc.success);

        const auto dec = CryptoManager::decrypt(enc.data, wrongPass);
        QVERIFY(!dec.success);
        QVERIFY(dec.data.isEmpty());
        QVERIFY(!dec.errorMessage.isEmpty());
    }

    void testTamperedCiphertextHmacRejection() const {
        const QByteArray plain = "Financial and identity records protected by SparkNotePad.";
        const auto pass = QStringLiteral("Crypt0_T3st_P@ssphr@se");

        const auto enc = CryptoManager::encrypt(plain, pass);
        QVERIFY(enc.success);

        QByteArray tampered = enc.data;
        const auto cipherOffset = static_cast<int>(CryptoManager::HEADER_META_LEN);
        QVERIFY(tampered.size() > cipherOffset);
        tampered[cipherOffset] = static_cast<char>(static_cast<std::byte>(tampered[cipherOffset]) ^ std::byte{0x5A});

        const auto dec = CryptoManager::decrypt(tampered, pass);
        QVERIFY2(!dec.success, "Decryption must fail when ciphertext body is modified (HMAC verification failure)");
        QVERIFY(dec.data.isEmpty());
    }

    void testTamperedMacRejection() const {
        const QByteArray plain = "Tamper detection test for MAC integrity.";
        const auto pass = QStringLiteral("MacIntegrityTestKey!42");

        const auto enc = CryptoManager::encrypt(plain, pass);
        QVERIFY(enc.success);

        const auto macOffset = 8 + 4 + 16 + 16;
        QByteArray tampered = enc.data;
        tampered[macOffset] = static_cast<char>(static_cast<std::byte>(tampered[macOffset]) ^ std::byte{0xFF});

        const auto dec = CryptoManager::decrypt(tampered, pass);
        QVERIFY2(!dec.success, "Decryption must fail when MAC byte is flipped");
        QVERIFY(dec.data.isEmpty());
    }

    void testTamperedIvRejection() const {
        const QByteArray plain = "IV modification test vector.";
        const auto pass = QStringLiteral("IvTestKey!2026");

        const auto enc = CryptoManager::encrypt(plain, pass);
        QVERIFY(enc.success);

        const auto ivOffset = 8 + 4 + 16;
        QByteArray tampered = enc.data;
        tampered[ivOffset] = static_cast<char>(static_cast<std::byte>(tampered[ivOffset]) ^ std::byte{0xAA});

        const auto dec = CryptoManager::decrypt(tampered, pass);
        QVERIFY2(!dec.success, "Decryption must fail when IV is tampered with (HMAC covers IV)");
        QVERIFY(dec.data.isEmpty());
    }

    void testTamperedSaltRejection() const {
        const QByteArray plain = "Salt modification test vector.";
        const auto pass = QStringLiteral("SaltTestKey!2026");

        const auto enc = CryptoManager::encrypt(plain, pass);
        QVERIFY(enc.success);

        const auto saltOffset = 8 + 4;
        QByteArray tampered = enc.data;
        tampered[saltOffset] = static_cast<char>(static_cast<std::byte>(tampered[saltOffset]) ^ std::byte{0x33});

        const auto dec = CryptoManager::decrypt(tampered, pass);
        QVERIFY2(!dec.success, "Decryption must fail when Salt is tampered with");
        QVERIFY(dec.data.isEmpty());
    }

    void testMagicHeaderRecognition() const {
        const QByteArray currentHeader = QByteArray(CryptoManager::MAGIC_HEADER) + QByteArray(68, '\0');
        QVERIFY(CryptoManager::isEncryptedData(currentHeader));

        const QByteArray legacyHeader = QByteArray(CryptoManager::LEGACY_MAGIC_HEADER) + QByteArray(68, '\0');
        QVERIFY(CryptoManager::isEncryptedData(legacyHeader));

        const QByteArray invalidHeader = "NOTMAGIC" + QByteArray(68, '\0');
        QVERIFY(!CryptoManager::isEncryptedData(invalidHeader));
    }

    void testEmptyPassphraseAndCorruptedInput() const {
        const auto res1 = CryptoManager::encrypt("Some data", "");
        QVERIFY(!res1.success);

        const auto res2 = CryptoManager::decrypt("SPKENC01_too_short", "pass");
        QVERIFY(!res2.success);

        const auto res3 = CryptoManager::decrypt(QByteArray(), "pass");
        QVERIFY(!res3.success);
    }

    static void testPasswordStrengthEvaluator() {
        auto const weak = CryptoManager::evaluatePasswordStrength("12345");
        QVERIFY(weak.score < 50);

        auto const strong = CryptoManager::evaluatePasswordStrength("S#p@rk!N0teP@d_2026_UltraLongSecret");
        QVERIFY(strong.score >= 70);
    }

    void testPbkdf2Rfc8018VectorsAndLargeStreamingHmac() const {
        const auto saltBytes = QByteArray("salt");
        std::array<uint8_t, 32> aesKey{};
        std::array<uint8_t, 32> hmacKey{};
        QVERIFY(CryptoManager::deriveKeys(QStringLiteral("password"),
                                          reinterpret_cast<const uint8_t *>(saltBytes.constData()),
                                          static_cast<size_t>(saltBytes.size()), 1, aesKey.data(), hmacKey.data()));
        const QByteArray derivedHex = QByteArray(reinterpret_cast<const char *>(aesKey.data()), 32).toHex() +
                                      QByteArray(reinterpret_cast<const char *>(hmacKey.data()), 32).toHex();
        QCOMPARE(derivedHex, QByteArray("120fb6cffcf8b32c43e7225256c4f837a86548c92ccc35480805987cb70be17b"
                                        "4dbf3a2f3dad3377264bb7b8e8330d4efc7451418617dabef683735361cdc18c"));

        // Large unaligned payload verifies streaming HMAC + std::memcpy header iteration parsing
        QByteArray largePlain(131079, 'S');
        const auto pass = QStringLiteral("StreamingHmac!2026");
        const auto enc = CryptoManager::encrypt(largePlain, pass);
        QVERIFY(enc.success);
        const auto dec = CryptoManager::decrypt(enc.data, pass);
        QVERIFY(dec.success);
        QCOMPARE(dec.data, largePlain);
    }
};
