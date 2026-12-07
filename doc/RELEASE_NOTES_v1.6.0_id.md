# Catatan Rilis Resmi SparkNotePad v1.6.0 — Find in Files Multi-Thread + `ripgrep` Opsional, Pemeriksa Ejaan Hibrida Tanpa Bloat, Integrasi MCP Opt-In, OpenSSL PBKDF2, Python Asinkron & CI FreeBSD 14.4

**Versi Rilis:** `v1.6.0`<br/>
**Tanggal Rilis:** 2026-12-07<br/>
**Pengembang & Pengelola:** [HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)](https://github.com/alsyundawy) — [ALSYUNDAWY IT SOLUTION](https://alsyundawy.com)<br/>
**Engine Penyunting Inti:** Scintilla `5.7.0` (Vendored Official) & Lexilla `5.6.0` (Vendored Official, `139` Lexer / `181` Profil)<br/>
**Engine Lua Tertanam:** Sandboxed Lua `5.5.1` (Sumber Resmi Ter-patch #1–#4 + metadata read-only `sparknotepad`)<br/>
**Engine UTF-8 Cepat Opsional:** `simdutf` `v8.2.0` minimal terpin (`-DSNP_USE_SIMDUTF=ON`, default `OFF`)<br/>
**Standar:** ISO C++20 / Qt `6.2–6.12`<br/>
**Target Platform:** macOS `12.0–26.0` (Apple Silicon `arm64` & Intel `x86_64`) | Linux (Ubuntu `22.04–26.04`, Debian `12–14`, Fedora `40–44`, RHEL/Rocky `9–11`, openSUSE) | FreeBSD `13.x / 14.x / 15.x` (`amd64`, KDE Plasma 6 & XFCE)

---

> Pengembang Utama & Pengelola:<br>
> **[`HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)`](https://github.com/alsyundawy)** — [`ALSYUNDAWY IT SOLUTION`](https://alsyundawy.com)<br>
>
> 🍏 **[`Rilis Terbaru (v1.6.0)`](https://github.com/alsyundawy/SparkNotePad/releases/latest)** &nbsp;|&nbsp;
> 📖 **[`DocNotes Rilis (DOCNOTE.md)`](../DOCNOTE.md)** &nbsp;|&nbsp;
> 📜 **[`Riwayat Perubahan (CHANGELOG.md)`](../CHANGELOG.md)** &nbsp;|&nbsp;
> 🌐 **[`Matriks Dukungan Platform`](PLATFORM_SUPPORT.md)** &nbsp;|&nbsp;
> 🐛 **[`Pelacak Masalah (Issue Tracker)`](https://github.com/alsyundawy/SparkNotePad/issues)** &nbsp;|&nbsp;
> 💖 **[`Dukungan via PayPal`](https://www.paypal.me/alsyundawy)**

---

## Ringkasan Eksekutif

SparkNotePad **v1.6.0** membangun di atas fondasi `v1.5.5` (`Scintilla 5.7.0` / `Lexilla 5.6.0` / `139` lexer / `181` profil / toolbar gelap permanen `#21252b`) di seluruh macOS, Linux, dan FreeBSD melalui **7 tonggak fitur, keamanan, dan verifikasi (`SNP-160-01` s.d. `SNP-160-07`)**:

1. **Find in Files Multi-Thread + `ripgrep` Opsional (`SNP-160-01`)**:
   - Menghadirkan tab ke-4 (**Find in Files**) pada `FindReplaceDialog` dan menghubungkan `actionFindInFiles` (`Cmd+Shift+F` / `Ctrl+Shift+F`) di `MainWindow`.
   - Membangun worker streaming `FindInFilesEngine` (`src/features/FindInFilesEngine.{h,cpp}`) lengkap dengan filter glob, opsi ikuti symlink + proteksi siklus kanonis, lewati berkas biner, pelompatan baris raksasa `1 MiB` (`readLine(kMaxLineBytes + 2)`), pembatalan `< 100 ms` + `wait()` destruktor aman, dan akselerasi opsional `rg --json --` dari `$PATH` tanpa membundel biner eksternal.
   - Menambahkan entri hasil berkas disk yang dapat diklik untuk langsung melompat ke baris target di `SearchResultsDock` beserta keamanan pointer saat `deleteAll()`/`deleteEntry()`.

2. **Pemeriksa Ejaan Native Hibrida Tanpa Bloat (`SNP-160-02`)**:
   - Garis gelombang berbasis viewport (`±150` baris terlihat, debounce `180 ms`, batas baris `2.048` byte) pada indikator `"spell_checker"` (`src/features/spell/`) dengan proteksi offset byte UTF-8 rusak lewat `QStringDecoder`.
   - **macOS (`MacSpellChecker.mm`)**: memakai AppKit `NSSpellChecker` dalam `@autoreleasepool` dengan guard main-thread dan tag per-dokumen (`+0 KB` pustaka tambahan).
   - **Linux & FreeBSD (`HunspellRuntimeChecker`)**: probing runtime opsional lewat `QLibrary` (`hunspell-1.7` -> `hunspell-1.6` -> `hunspell`) ke direktori kamus OS standar (`/usr/share/hunspell`, `/usr/local/share/hunspell`, `~/.local/share/hunspell`, `/usr/share/myspell`), mendukung kamus pribadi berizin `0600` yang disanitasi baris barunya (`spell_personal.dic`), serta fallback diam ke `NullSpellChecker` saat pustaka/kamus tidak terpasang.
   - Mendukung saran ejaan di menu konteks editor, `Add to Dictionary`, `Ignore Word`, serta tombol Preferences (`SpellCheckEnabled`).

3. **Pemangkasan Dependensi Mati & `simdutf` Minimal Opt-In (`SNP-160-03`)**:
   - Menghapus submodul mati `QSimpleUpdater` beserta konteks terjemahan usangnya (`ReleaseManager` menangani pemeriksaan rilis 3-tingkat secara mandiri).
   - Menambahkan amalgamasi minimal `simdutf` `v8.2.0` (`thirdparty/simdutf/`, terpin SHA-256 `033a91b1d7d1cb818c1eff49e61faaa1b64a3a530d59ef9efef0195e56bda8b1`, tanpa `-march=native`) di balik opsi `-DSNP_USE_SIMDUTF=ON` (default `OFF` agar ukuran DMG rilis nyaman di bawah batas `40 MB`).
   - Penamaan `thirdparty/simdutf/version.txt` mencegah tabrakan `#include <version>` pada filesystem macOS APFS case-insensitive.

4. **Akselerasi OpenSSL, CSP HTML, Python Asinkron & Makro Berbatas (`SNP-160-04`)**:
   - Mempercepat `CryptoManager` non-macOS menggunakan OpenSSL `PKCS5_PBKDF2_HMAC` + `OPENSSL_cleanse` dengan guard overflow `INT_MAX` (tetap kompatibel 100% dengan `SPKENC01` / `NSPENC01`), HMAC streaming incremental, pembacaan pointer aman `std::memcpy`, serta guard RAII `OPENSSL_cleanse` & `EVP_CIPHER_CTX` di `DeveloperToolsEngine`.
   - Memperketat pengecekan kontainer `.sparkbundle` (`SparkTransferManager::isPathContained()`) terhadap symlink menggantung serta menambahkan `<meta http-equiv="Content-Security-Policy">` dan `addEventListener` pada HTML terproteksi kata sandi di `DeveloperToolsEngine`.
   - Memindahkan `PythonScriptEngine` ke eksekusi asinkron `PythonScriptTask` non-blocking (`QPointer<ScintillaNext>`, timeout, batal, deteksi Python `3.13+`/`3.15`, preservasi `stderr`, dan propagasi status gagal akurat) serta membatasi `Macro::replayTillEndOfFile()` maksimal `100.000` iterasi.

5. **`LocalMcpServer` Opt-In & Tab `&Integrations` (`SNP-160-05`)**:
   - Memisahkan `LocalMcpServer` dari ketergantungan RTTI `EditorManager` lewat sinyal/slot, memperbaiki klasifikasi HTTP `401` agar tidak salah mendeteksi string `-32001` pada isi dokumen beserta pembersihan soket `Connection: close`, lalu menambahkan tab **&Integrations** di `PreferencesDialog` (non-aktif default, loopback `127.0.0.1` / `::1`, kontrol salin & rotasi token Bearer).

6. **Kebersihan Visibilitas, CI Otomatis FreeBSD 14.4 & Perbaikan Sanitizer (`SNP-160-06`)**:
   - Mengisolasi `-fvisibility=hidden` secara ketat pada target internal `lua` dan `uchardet` tanpa mengganggu RTTI Qt/ADS.
   - Menambahkan job `freebsd-ci` (`vmactions/freebsd-vm` 14.4 SHA terpin, `IGNORE_OSVERSION=yes`) pada `.github/workflows/build.yml` dengan `-DSNP_WERROR=ON`, `ctest`, `lexer_probe`, dan `profile_probe`.
   - Menutup bug double-free `CWE-415` pada `EncodingDetector::detectUchardet()` (`std::unique_ptr`), pelanggaran `UBSan` `-fsanitize=vptr` pada `TailMonitoringManager::onEditorDestroyed()`, menambal hang `CWE-835` infinite loop pada `thirdparty/lexilla/lexers/LexModula.cxx` (`sc.Forward(kl > 0 ? kl : 1)`) yang tertangkap libFuzzer `G9`, dan membersihkan fungsi mati (`MainWindow::checkForUpdatesFinished`, helper SciTE tak terpakai di `LuaExtension.cpp`).

---

## Verifikasi & Checksum Artefak Rilis (`v1.6.0`)

- **Installer macOS (`x86_64`):** `SparkNotePad-v1.6.0-x64.dmg`
  - **Ukuran:** `38.995.731` byte (`37M` / `37,19 MiB`, aman di rentang `31.457.280..41.943.040 B`)
  - **SHA-256:** `45f46cac279d40d9701557315d97c17c6d40a2eb9568b029e2f1a616b54f3aee`
  - **Verifikasi DMG:** `hdiutil verify` `VALID`, aset latar `.background/dmg-background*.png` + `backgroundImageAlias` utuh, uji peluncuran biner dari DMG mounted lulus (`SparkNotePad 1.6.0`)
- **Rangkaian Pengujian Otomatis:** `SparkNotePadTests` (`36` suite uji, `257` kasus uji lulus di Release, `-DSNP_USE_SIMDUTF=ON`, & `ASan+UBSan`)
- **Gerbang Katalog & Lokalisasi:** `139` lexer / `181` profil Lua, `2.589` entri terjemahan EN/ID (`0` unfinished), CycloneDX `artifacts/sbom-1.6.0.cdx.json` (`10` komponen)
