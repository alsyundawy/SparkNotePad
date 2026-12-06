# SparkNotePad v1.5.5 — Addendum Implementation Plan (Security, Stability & 3-OS Parity)

**Status:** Review Gate Only (`PENDING MAINTAINER APPROVAL — DO NOT EXECUTE YET`)  
**Target Versi:** Tetap **`1.5.5`** (Addendum/Hotfix non-breaking di atas commit `d3e1ff2`)  
**Target Platform:** macOS (`x86_64` & `arm64`), Linux (`x86_64` & `arm64`, X11 & Wayland), FreeBSD `13.x`/`14.x`/`15.x` (`Clang + libc++`, KDE Plasma 6 & XFCE)  
**Dokumen Task Terkait:**

- Addendum `v1.5.5`: [tasks/v1.5.5_addendum_tasklist.md](../tasks/v1.5.5_addendum_tasklist.md) (`ADD-155-01` .. `ADD-155-10`)
- Next Release `v1.6.0` (Terpisah): [tasks/v1.6.0_tasklist.md](../tasks/v1.6.0_tasklist.md) (`SNP-160-01` .. `SNP-160-07`)

---

## 1. Pemisahan Scope Tegas: `v1.5.5 Addendum` vs `v1.6.0 Release`

Agar rilis stabil **`1.5.5`** cepat diamankan tanpa mengganggu kompatibilitas paket maupun headroom DMG (`41,421,513 B` vs batas `41,943,040 B`), cakupan dipisah tegas:

| Aspek                 | Track 1: **`v1.5.5 Addendum`** (`ADD-155-01..10`)                                             | Track 2: **`v1.6.0 Next Release`** (`SNP-160-01..07`)                                                       |
| :-------------------- | :-------------------------------------------------------------------------------------------- | :---------------------------------------------------------------------------------------------------------- |
| **Fokus Utama**       | Patch keamanan `P0`, perbaikan data-loss & OOM `P1`, serta paritas FreeBSD pada kode existing | Fitur produktivitas baru, modernisasi kripto/async, pemangkasan dependency mati & CI FreeBSD                |
| **Vendor / Deps**     | Zero library vendor baru & zero perubahan `thirdparty/CMakeLists.txt` / daftar paket OS       | Hapus `QSimpleUpdater` mati, opsional minimal `simdutf`, opsional runtime `hunspell` & `ripgrep`            |
| **UI & Fitur Baru**   | Zero tab UI/fitur baru (menghindari regresi menu/i18n/DMG pada `1.5.5`)                       | Tambah `Find in Files` (tab ke-4), Hybrid Spell Check, Preferences opt-in `LocalMcpServer`, promosi `1.6.0` |
| **Versi & Packaging** | Tetap `VERSION = 1.5.5`, DMG lokal via `scripts/package-dmg.sh` (`30–40 MB`)                  | Naik ke `VERSION = 1.6.0`, rebuild lengkap `SBOM`/`updates.json`/Wiki/CS matrix `.deb`/`.rpm`/`DMG`         |

---

## 2. Daftar Perbaikan Addendum `v1.5.5` (`F1` – `F9` / Zero Feature Bloat)

1. **`ADD-155-01` — Penutupan Bypass Sandbox Lua 5.5.1 & Hapus `qFatal`**:
   - Hapus `package.loaded.{debug,os,io,package}`, `package.preload`, & `package.searchers` di `src/LuaState.cpp:214-248` (`require("debug")` harus gagal); hapus panggilan ganda `luaL_openlibs()` di `src/LuaExtension.cpp:678` (`SparkNotePadApplication.cpp:221`).
   - Pakai signature Lua `5.5.1` 3-argumen `lua_newstate(allocator, ud, luaL_makeseed(nullptr))` dengan batas memori (`32 MiB`) + `lua_sethook` anti-hang, ganti `qFatal` (`LuaState.cpp:84,183,202`) ke error non-fatal, dan perbaiki `LuaConsoleDock.cpp:335-362` (`new char[]` -> `QByteArray`, `toLatin1()` -> `toUtf8()`).
   - Ubah `tests/test_lua_security.h` dari assertion konseptual `QVERIFY(true)` menjadi tes VM nyata pasca-`LuaExtension::Initialise()`.
2. **`ADD-155-02` — Tutup Kebocoran Jaringan `MarkdownBrowser`**:
   - Cek `NetworkSecurityPolicy::isOfflineModeEnabled()`, terapkan `applySecureTlsConfiguration()`, dan batasi ukuran download gambar (`<= 10 MiB`) di `src/widgets/MarkdownBrowser.cpp:184-235`.
3. **`ADD-155-03` — Fix `/bin/bash` Hilang di FreeBSD & Proteksi `CWE-78` External Tools**:
   - Ganti hardcode `/bin/bash` di `src/utils/ExternalToolManager.cpp:132, 209` dengan `QStandardPaths::findExecutable("bash")` fallback ke `/bin/sh`.
   - Escape POSIX aman pada variabel substitusi `expandVariables()` (`$(FULL_CURRENT_PATH)`, `$(CURRENT_WORD)`, dll.) serta perkuat filter `ConfigIntegrityGuard::isExternalCommandSafe()` terhadap `$(...)`/backtick/`/bin/sh -c`.
4. **`ADD-155-04` — Containment `LocalMcpServer` & Kejujuran Dokumentasi**:
   - Tambahkan validasi token konstan di `LocalMcpServer.cpp`, clamping `max_bytes`, dan framing aman tanpa mengekspos UI/Settings di `1.5.5`, sekaligus selaraskan catatan dokumentasi agar tidak mengklaim fitur yang belum aktif (`LocalMcpServer` & `Find in Files` diaktifkan penuh pada `v1.6.0`).
5. **`ADD-155-05` — Perbaikan Seam `4 MiB` Decoding & Proteksi Data Loss `writeToDisk()`**:
   - Tambah carry-over `1–4` byte karakter UTF-8/UTF-16 terpotong lintas chunk `4 MiB` di `src/ScintillaNext.cpp:725-744` & `EncodingDetector`.
   - Perbaiki `writeToDisk()` (`src/ScintillaNext.cpp:77, 96-103`): verifikasi `bytesWritten == size()` dan cegah penghapusan `path` sebelum fallback `rename()` sukses.
6. **`ADD-155-06` — Atomic Recovery pada `AutosaveRecoveryManager`**:
   - Ganti `QFile::Truncate` + post-close `chmod` di `src/features/AutosaveRecoveryManager.cpp:59-80` menjadi `QSaveFile`, dir `0700` / file `0600`, serta key unik per-tab agar tab untitled `"new 1"` tidak saling menimpa.
7. **`ADD-155-07` — Diff `O(ND)` Bounded (`MyersDiffEngine`) & ReDoS Abort Flow**:
   - Ubah `MyersDiffEngine.cpp:43-58` dari matriks DP 2D `O(N*M)` tanpa batas (risiko OOM ~10 GiB) menjadi diff linear-space `O(ND)` dengan `MAX_CELLS` + banner peringatan di `FileDiffDialog`.
   - Ubah `FindReplaceDialog::prepareToPerformSearch()` menjadi `bool` agar `performFind()` batal saat `isSafeRegex()` menolak, plus timeout/cleanup di `RegexSafetyEngine.cpp:61-73`.
8. **`ADD-155-08` — Paritas 6 File `Q_OS_FREEBSD` & `QPointer` di `ReleaseManager`**:
   - Tambah dukungan eksplisit `Q_OS_FREEBSD` (`__FreeBSD__`) di `main.cpp:134`, `MainWindow.cpp:4479`, `ReleaseManager.cpp:138`, `UpdateDialog.cpp:507,590`, & `PerformanceProfiler.cpp:55` (`sysctlbyname("hw.model")`), plus ubah `ReleaseManager.h:61` `m_parentWidget` menjadi `QPointer<QWidget>` dan batasi read JSON `<= 10 MiB`.
9. **`ADD-155-09` — `kqueue`/`inotify` Tail Watcher & Kontras `SearchResultsDock`**:
   - Refcounted bounded parent-directory watch (`kqueue` FD-safe macOS/FreeBSD + atomic-save re-arm `inotify` Linux) di `TailMonitoringManager.{h,cpp}`, serta null-check `qApp` + palette warna gelap-aman pada `SearchResultsDock.cpp:71, 99-100`.
10. **`ADD-155-10` — Unit Tests Regresi, Dokumentasi Addendum & Verifikasi `30–40 MB` DMG**:
    - Eksekusi tes CTest baru (`LuaSandbox`, `MyersDiff`, `EncodingSeam`, `ExternalTool`, `TailMonitoring`), rebuild catatan Addendum `1.5.5` tanpa menaikkan versi, lulus `-DSNP_WERROR=ON`, `ASan+UBSan`, `trunk check --no-fix`, dan `scripts/package-dmg.sh` (`30–40 MB`).

---

## 3. Ringkasan Roadmap Lanjutan ke `v1.6.0` (Di Track Terpisah)

Seluruh perubahan besar dipindahkan bersih ke [tasks/v1.6.0_tasklist.md](../tasks/v1.6.0_tasklist.md):

- **`SNP-160-01`:** `Find in Files` (Tab ke-4 + worker paralel + opsional `rg` tanpa bundling)
- **`SNP-160-02`:** Hybrid Native Spell Checking (`NSSpellChecker` macOS + runtime `QLibrary libhunspell` Linux/FreeBSD)
- **`SNP-160-03`:** Pemangkasan `QSimpleUpdater` mati + integrasi opsional minimal `simdutf` (`--with-utf8 --with-utf16`)
- **`SNP-160-04`:** Akselerasi `CryptoManager` OpenSSL `PKCS5_PBKDF2_HMAC` & streaming HMAC + async `PythonScriptEngine` + bounded `Macro`
- **`SNP-160-05`:** Integrasi Preferences opt-in `LocalMcpServer` (OFF default, token copy/rotate UI) atau penghapusan bersih
- **`SNP-160-06`:** Per-target visibility (`lua`, `uchardet`) diuji 3 compiler + CI FreeBSD (`vmactions/freebsd-vm`) + perluasan CTest coverage
- **`SNP-160-07`:** Promosi versi `1.5.5 -> 1.6.0` (`VERSION`, `updates.json`, `SBOM`, `i18n`, `DOCNOTE`, `CHANGELOG`, `README`, `Wiki`, 30-Pillar & 3-OS packaging gate)
