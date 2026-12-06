# Catatan Rilis SparkNotePad v1.5.5 — Pembaruan Engine Scintilla 5.7.0 & Lexilla 5.6.0, 139 Lexer / 181 Profil Terverifikasi, Stabilitas Gaya Simbolik & Integritas Rilis

**Versi Rilis:** `v1.5.5`<br/>
**Tanggal Rilis:** 2026-12-06<br/>
**Pengembang & Pengelola:** [HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)](https://github.com/alsyundawy) — [ALSYUNDAWY IT SOLUTION](https://alsyundawy.com)<br/>
**Engine Penyunting Inti:** Scintilla 5.7.0 (Vendored Official) & Lexilla 5.6.0 (Vendored Official, termasuk perbaikan UB ASan pada `LexDMIS.cxx`)<br/>
**Engine Lua Tertanam:** Sandboxed Lua 5.5.1 (Sumber Resmi Ter-patch #1–#4 + metadata read-only `sparknotepad`)<br/>
**Runtime Skrip:** Python 3.13+ Perkakas & Validasi Rilis<br/>
**Standar:** ISO C++20 / Qt 6.2–6.12<br/>
**Target Platform:** macOS 11.0–26.0 (Apple Silicon ARM64 & Intel x86_64) | Linux (Ubuntu 22.04–26.04, Debian 12–14, Fedora 40–44, RHEL/Rocky 9–11, openSUSE, Slackware) | FreeBSD 13.x / 14.x / 15.x (KDE Plasma 6 & XFCE)

---

<p align="center">
  <a href="https://github.com/alsyundawy/SparkNotePad">
    <img src="../assets/sparknotepad-desktop-banner.jpg" width="100%" alt="SparkNotePad Desktop Suite — Native Scintilla &amp; Qt Text and Source Code Editor for Linux &amp; macOS" />
  </a>
</p>

<p align="center">
  <a href="https://github.com/alsyundawy/SparkNotePad">
    <img src="../logo.png" width="128" height="128" alt="SparkNotePad Native macOS &amp; Linux Application Icon" />
  </a>
</p>

<h1 align="center">SparkNotePad</h1>

<p align="center">
  <b>SparkNotePad — editor teks dan kode sumber native yang ringan dan cepat untuk Linux, FreeBSD, dan macOS.</b><br>
  <i>Dibangun dengan Qt 6 dan engine Scintilla 5.7.0 / Lexilla 5.6.0 native untuk performa maksimal dan efisiensi memori tinggi</i>
</p>

---

> Lead Developer & Maintainer:<br>
> **[`HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)`](https://github.com/alsyundawy)** — [`ALSYUNDAWY IT SOLUTION`](https://alsyundawy.com)<br>
>
> 🍏 **[`Rilis Terbaru (v1.5.5)`](https://github.com/alsyundawy/SparkNotePad/releases/latest)** &nbsp;|&nbsp;
> 📖 **[`DocNotes Rilis (DOCNOTE.md)`](../DOCNOTE.md)** &nbsp;|&nbsp;
> 📜 **[`Riwayat Perubahan (CHANGELOG.md)`](../CHANGELOG.md)** &nbsp;|&nbsp;
> 🌐 **[`Matriks Dukungan Platform`](PLATFORM_SUPPORT.md)** &nbsp;|&nbsp;
> 🐛 **[`Pelacak Masalah (Issue Tracker)`](https://github.com/alsyundawy/SparkNotePad/issues)** &nbsp;|&nbsp;
> 💖 **[`Dukungan via PayPal`](https://www.paypal.me/alsyundawy)**

---

## ⚡ Ringkasan Eksekutif

SparkNotePad **v1.5.5** memperbarui engine inti dari `v1.5.0` (`Scintilla 5.6.9` / `Lexilla 5.5.5`) ke rilis upstream terpin **`Scintilla 5.7.0`** dan **`Lexilla 5.6.0`**, memperluas cakupan seluruh **139** lexer Lexilla (`181` profil bahasa Lua teraudit), menambahkan lapisan stabilitas ID gaya simbolik `SCE_*` (`2.211` konstanta dengan `0` regresi numerik dibanding `v1.5.0`), memvalidasi batas indeks keyword `KEYWORDSET_MAX` (`0..8`), menyediakan dukungan substyle opt-in yang aman, serta menerapkan sumber tunggal versi (`VERSION` = `1.5.5`) beserta audit statis dan gerbang rilis lengkap:

1. **Pembaruan Engine Inti & Provenans Terpin (`G0`–`G2`)**:
   - Sinkronisasi `thirdparty/scintilla` (`5.6.9 -> 5.7.0`) dan `thirdparty/lexilla` (`5.5.5 -> 5.6.0`), mempertahankan Lua `5.5.1` ter-patch (`#1–#4`).
   - Verifikasi digest SHA-256 dan teks lisensi arsip upstream resmi melalui `cmake/pins.cmake` dan `tools/verify_pins.py`.
   - Penambahan `tools/lexer_probe`, `tools/profile_probe`, dan `tools/compare_lexer_catalogs.py` untuk menjamin kesetaraan 100% katalog lexer (`139/139`) sebelum dan sesudah dead-stripping.

2. **139 Lexer Lexilla & 181 Profil Terverifikasi (`G3`)**:
   - Memperbaiki 16 ketidaksesuaian `L.lexer` lama dan menambahkan 52 profil bahasa Lexilla `5.6.0` yang belum ada pada `src/languages/*.lua`.
   - Lolos gerbang `tools/gate_profiles.py --min 125` (`181` profil valid, `139` lexer berbeda, `styleMap` simbolik lengkap).
   - Regenerasi deterministik `doc/LANGUAGES.md` dan `doc/LEXER_PROPERTIES.md`.

3. **Stabilitas Gaya Simbolik, Keyword Terbatas & Substyles Opt-In (`G4`, `F4`)**:
   - Menghasilkan `src/StyleNames.h` (`2.211` simbol `SCE_*`), `migrations/style-id-map-1.5.5.json`, serta helper `LexerStyleHelper` dengan mekanisme fallback aman non-destruktif.
   - Mempertahankan **76 palet tema** across **26 keluarga tema**, **69 paket ikon toolbar**, serta invarian toolbar gelap permanen **`#21252b`** di seluruh mode Light/Dark/Auto.

4. **Sumber Tunggal Versi (`VERSION = 1.5.5`), Lokalisasi & Audit Statis (`G5`, `G6`, `G12`)**:
   - Menghilangkan konstanta versi usang dengan mengarahkan CMake, header C++, `Info.plist`, Windows `.rc`, AppStream metainfo, dan tabel read-only Lua `sparknotepad.*` ke berkas `VERSION`.
   - Menyelesaikan seluruh `2.536` entri aktif pada `SparkNotePad_en.ts` dan `SparkNotePad_id.ts` (`0` belum diterjemahkan, paritas placeholder `100%`).
   - Menyeragamkan ukuran ikon menu `16x16` (`@1x`/`@2x`) dan kolom perataan vertikal teks di seluruh menu bilah utama macOS, submenu dinamis, dan menu konteks (mengganti ikon lawas `SparkNotePad.svg` pada `File -> New Window` serta memperbaiki jalur ikon `:/icons/save.svg` & `:/icons/wrench.svg`), dan menyembunyikan aksi menu non-aktif `actionFindInFiles` pada `1.5.5`.
   - Lolos `-DSNP_WERROR=ON`, `clang-tidy` 182 unit translasi (`0` isu), `cppcheck` ketat (`0` isu), `flawfinder` (`0` hits), `ruff`, `yamllint`, `actionlint`, dan `trunk check --all --no-fix` (`0` isu lintas 664 berkas), disertai perbaikan kunci duplikat `.vscode/settings.json` dan pengayaan `764` entri `compile_commands.json`.

5. **Addendum Keamanan/Integritas Data, Sanitizer, Perbaikan UB Upstream & DMG macOS (`G7`–`G10`, `G13`, `ADD-155-01`..`ADD-155-10`)**:
   - **Sandbox Lua `5.5.1` & Stabilitas**: Mengunci `package.searchers` ke resource QRC, memblokir `require("debug")` / `os.*` / `io.*` pasca-reinitialisasi `LuaExtension`, menerapkan kuota alokator `32 MiB` + hook instruksi + panic non-fatal (`0` `qFatal`), memperbarui `LuaConsoleDock`, dan mengaktifkan uji VM live (`TestLuaSecurity`, `TestLuaSandbox`).
   - **Jaringan, Alat POSIX, Seam `4 MiB` & Paritas FreeBSD**: Menegakkan mode offline ketat / TLS / batas `10 MiB` pada `MarkdownBrowser`, mengganti hardcode `/bin/bash` ke fallback `/bin/sh` + quoting aman + paritas `Q_OS_FREEBSD` di 6 berkas, mengamankan token `LocalMcpServer` (tetap non-aktif di `1.5.5`), menambah carry-over UTF-8/UTF-16/UTF-32 `4 MiB` + `writeToDisk()` symlink-safe, memigrasikan `AutosaveRecoveryManager` ke `QSaveFile` (`0600` + UUID unik), mengganti diff `O(N*M)` dengan Hirschberg LCS terbatasi + ReDoS abort di `FindReplaceDialog`, menambah watcher refcounted `TailMonitoringManager`, dan memperbaiki kontras tema gelap `SearchResultsDock`.
   - Mendeteksi dan menambal perilaku tidak terdefinisi `strncpy-param-overlap` pada `thirdparty/lexilla/lexers/LexDMIS.cxx` (`thirdparty/PATCHES.md`).
   - Seluruh `32` suite uji `SparkNotePadTests` (`224` kasus uji, `100%` lulus) lolos di bawah Release `-Werror` serta `ASan + UBSan` (`halt_on_error=1`).
   - Menghasilkan installer DMG macOS `x64` terverifikasi `40M` (`41.463.775` B, dalam rentang `30–40 MB`) via `scripts/package-dmg.sh` dengan `.background/dmg-background*.png` dan `backgroundImageAlias`.

---

## 🛡️ Pembaruan & Rollback Non-Destruktif ke `v1.5.0`

- **Pengaturan & Sesi:** `v1.5.5` mempertahankan skema preferensi (`ApplicationSettings`), format sesi, serta format bundel `.sparkbundle` (`1.4.7`) tanpa migrasi destruktif.
- **Rollback Aman:** Pengguna dapat mengembalikan aplikasi `/Applications/SparkNotePad.app` (atau paket `.deb`/`.rpm` Linux) ke `v1.5.0` kapan saja tanpa kehilangan konfigurasi atau sesi kerja yang tersimpan.

---

_Catatan: SparkNotePad adalah proyek independen yang tidak berafiliasi dengan, didukung oleh, atau terkait dengan Notepad++, NotepadNext, Notepad4, atau Notepad3._
