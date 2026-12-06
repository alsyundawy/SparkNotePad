# Catatan Rilis SparkNotePad v1.5.5 — Pembaruan Engine Scintilla 5.7.0 & Lexilla 5.6.0, 139 Lexer / 181 Profil Terverifikasi, Stabilitas Gaya Simbolik & Integritas Rilis

**Versi Rilis:** `v1.5.5`<br/>
**Pengembang & Pengelola:** [HARRY DERTIN SUTISNA ALSYUNDAWY (@alsyundawy)](https://github.com/alsyundawy) — [ALSYUNDAWY IT SOLUTION](https://alsyundawy.com)<br/>
**Engine Penyunting Inti:** Scintilla 5.7.0 (Vendored Official) & Lexilla 5.6.0 (Vendored Official, termasuk perbaikan UB ASan pada `LexDMIS.cxx`)<br/>
**Engine Lua Tertanam:** Sandboxed Lua 5.5.1 (Patch Resmi #1–#4 + metadata read-only `sparknotepad`)<br/>
**Standar:** ISO C++20 / Qt 6.2–6.12<br/>
**Target Platform:** macOS (Intel x86_64 terverifikasi lokal; Universal/ARM64 via CI) | Linux / FreeBSD (dibangun di CI)

---

## Ringkasan Eksekutif

SparkNotePad **v1.5.5** memperbarui engine inti dari `v1.5.0` (`Scintilla 5.6.9` / `Lexilla 5.5.5`) ke rilis upstream terpin **`Scintilla 5.7.0`** dan **`Lexilla 5.6.0`**, memperluas cakupan seluruh **139** lexer Lexilla (`181` profil bahasa Lua teraudit), menambahkan lapisan stabilitas ID gaya simbolik `SCE_*` (`2.211` konstanta dengan `0` regresi numerik dibanding `v1.5.0`), memvalidasi batas indeks keyword `KEYWORDSET_MAX` (`0..8`), menyediakan dukungan substyle opt-in yang aman, serta menerapkan sumber tunggal versi (`VERSION` = `1.5.5`) lengkap dengan gerbang sanitizer, fuzzing, benchmark, SBOM, i18n, dan pengemasan DMG macOS.

## Poin Teknis Utama

1. **Pembaruan Engine Inti & Provenans Terpin (`G0`–`G2`)**:
   - Sinkronisasi `thirdparty/scintilla` (`5.6.9 -> 5.7.0`) dan `thirdparty/lexilla` (`5.5.5 -> 5.6.0`), mempertahankan Lua `5.5.1` ter-patch.
   - Verifikasi digest SHA-256 arsip upstream resmi melalui `cmake/pins.cmake` dan `tools/verify_pins.py`.
   - Penambahan `tools/lexer_probe`, `tools/profile_probe`, dan `tools/compare_lexer_catalogs.py` untuk menjamin kesetaraan 100% katalog lexer (`139/139`) sebelum dan sesudah dead-stripping.

2. **139 Lexer Lexilla & 181 Profil Terverifikasi (`G3`)**:
   - Memperbaiki 16 ketidaksesuaian `L.lexer` lama dan menambahkan 52 profil bahasa Lexilla `5.6.0` yang belum ada pada `src/languages/*.lua`.
   - Lolos gerbang `tools/gate_profiles.py --min 125` (`181` profil valid, `139` lexer berbeda, `styleMap` simbolik lengkap).

3. **Stabilitas Gaya Simbolik, Keyword Terbatas & Substyles Opt-In (`G4`, `F4`)**:
   - Menghasilkan `src/StyleNames.h` (`2.211` simbol `SCE_*`), `migrations/style-id-map-1.5.5.json`, serta helper `LexerStyleHelper` dengan mekanisme fallback aman non-destruktif.
   - Mempertahankan `76` palet tema, `69` paket ikon toolbar, serta invarian toolbar gelap permanen `#21252b` di seluruh mode Light/Dark/Auto.

4. **Sumber Tunggal Versi (`VERSION = 1.5.5`) (`G5`)**:
   - Menghilangkan konstanta versi usang (`1.3.9`, `1.5.0`, `${QMAKE_FULL_VERSION}`, `5.6.9`, `5.5.5`) dengan mengarahkan CMake, header C++, `Info.plist`, Windows `.rc`, AppStream metainfo, dan tabel read-only Lua `sparknotepad.*` ke berkas `VERSION`.

5. **Sanitizer, Perbaikan UB Upstream & Fuzzing (`G8`, `G9`)**:
   - Mendeteksi dan menambal perilaku tidak terdefinisi `strncpy-param-overlap` pada `thirdparty/lexilla/lexers/LexDMIS.cxx` (`thirdparty/PATCHES.md`).
   - Seluruh `28` suite uji `SparkNotePadTests` (`100%` lulus) lolos di bawah `ASan + UBSan` (`halt_on_error=1`) serta `leaks --atExit` (`0` kebocoran memori pada probe).

---

## Pembaruan & Rollback Non-Destruktif ke `v1.5.0`

- **Pengaturan & Sesi:** `v1.5.5` mempertahankan skema preferensi (`ApplicationSettings`), format sesi, serta format bundel `.sparkbundle` (`1.4.7`) tanpa migrasi destruktif.
- **Rollback Aman:** Pengguna macOS dapat mengembalikan bundel aplikasi `SparkNotePad v1.5.0` ke `/Applications/SparkNotePad.app` kapan saja tanpa kehilangan konfigurasi atau sesi kerja yang tersimpan.
