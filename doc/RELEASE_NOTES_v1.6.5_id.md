# Catatan Rilis SparkNotePad v1.6.5 (Bahasa Indonesia)

**Tanggal Rilis:** 2027-01-01  
**Mesin Inti:** Scintilla `5.7.0` · Lexilla `5.6.0` · Lua `5.5.1` (ter-patch) · Qt `6.2–6.12` (C++20)

## Ringkasan

SparkNotePad **v1.6.5** menyelesaikan audit menyeluruh atas handler Qt, keamanan, performa, dan kode mati di seluruh repositori, menuntaskan fitur yang belum lengkap, memperkeras kriptografi/jaringan/sandbox, menghapus modul duplikat mati, serta menyelaraskan seluruh manifes dan dokumentasi ke versi `1.6.5`.

## Perbaikan Utama

- **CryptoManager (`CWE-327`, `CWE-316`)**: Mengganti tabel lookup `PortableAes` non-macOS dengan OpenSSL `EVP_aes_256_cbc()` (padding PKCS#7 manual dan kompatibilitas byte-per-byte tetap terjaga), memindahkan `KeyScopeGuard` sebelum `deriveKeys()`, dan membersihkan buffer `passBytes` / `padded` di seluruh jalur keluar.
- **Pengerasan `LocalMcpServer`**: Mengganti hardcode `"1.6.0"` dengan `APP_VERSION`, mencegah overflow `bodyOffset + parsed` (`CWE-190`), membatasi maksimal `16` klien simultan (`CWE-400`), menolak metode HTTP tak didukung (`405`) dan `chunked` (`501`), serta menangani notifikasi MCP `notifications/*` (`202 Accepted`).
- **Keamanan `MarkdownBrowser` & Pembaruan**: Memblokir SVG `<!ENTITY` / bom kedalaman XML (`CVE-2026-6210` / `CVE-2026-105925`), membatasi dimensi raster (`<= 8192px`, `CWE-409`), memblokir target SSRF link-local (`169.254.0.0/16`, `fe80::`, `0.0.0.0`, `::`), mewajibkan `https://` + `NetworkSecurityPolicy::isSafeUriScheme()` di `ReleaseManager` / `UpdateDialog`, dan melakukan HTML escape pada label RichText.
- **Sandbox & Penjaga Sistem**: Menjalankan `JsEvaluator` Linux/FreeBSD dalam sandbox `node:vm` dengan batas waktu dan pemisah `--` (`CWE-94`), memblokir bundle `.app` dan symlink eksekutable pada URI `file://`, menghapus karakter kontrol AppleScript di `ExternalToolManager::openTerminal`, melewati symlink saat ekspor `.sparkbundle` (`CWE-59`), serta melindungi blok GCD `MacServicesHandler.mm` (`QPointer`) dan `NSString` `nil`.
- **Kelengkapan Handler, Performa & Pembersihan**: Mengimplementasikan pintasan makro persisten (`QSettings` `"MacroShortcuts"` dengan kunci aman INI `QUrl::toPercentEncoding`), validasi duplikasi nama makro, perbaikan kebocoran memori destruktor `MacroManager`, konfirmasi hapus ter-escape HTML, `QPointer<MainWindow>` di `PreferencesDialog`, pengindeksan multiline `O(N)` di `FindInFilesEngine`, penggantian multi-caret terurut balik di `ColumnEditorDialog`, penyegaran cache terverifikasi byte di `DocumentationManager`, penerusan kueri dokumentasi Rust/Python, penghapusan modul mati (`InlineMathEvaluator.{h,cpp}`, `ScrollbarNavigationMarkers.{h,cpp}`, `EditorSelectionIterator.h`), penghapusan duplikasi CMake/`#include`, pembaruan `<title>` `HtmlConverter.cpp` ke `SparkNotePad`, perbaikan 4 tautan rusak di `wiki/_Sidebar.md`, dan penyelarasan teks `AboutDialog`.
- **Pengerasan Audit Tahap Kedua**: Memperbaiki signed integer overflow UBSan `radix_digits` pada `LexErlang.cxx` (`CWE-190`, `thirdparty/PATCHES.md`), memperketat `MarkdownBrowser` dengan deteksi `<!entity` tanpa alokasi yang peka huruf besar/kecil, pemblokiran link-local IPv4-mapped IPv6, dan validasi SSRF `QNetworkReply::redirected`, menambahkan guard overflow `plaintext.size()` serta pembersihan buffer `decrypted` di `CryptoManager` (`CWE-316`), dan menambahkan timer idle disconnect 10 detik per soket klien di `LocalMcpServer`.

## Status Verifikasi

Lihat [CHANGELOG.md](../CHANGELOG.md), [DOCNOTE.md](../DOCNOTE.md), serta alur CI `.github/workflows/build.yml` (`verify-gates`, `verify-sanitizers-fuzz`, `freebsd-ci`, dan paket DMG macOS).
