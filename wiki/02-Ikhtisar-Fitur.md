# Ikhtisar Fitur SparkNotePad

SparkNotePad dirancang untuk memadukan kecepatan eksekusi editor teks native C++ dengan fleksibilitas dan kenyamanan lingkungan pengembangan modern. Berikut adalah fitur-fitur unggulan yang tersemat di dalamnya.

---

## 1. Mesin Penyunting Tingkat Tinggi: Scintilla 5.7.0 & Lexilla 5.6.0

Jantung penyuntingan SparkNotePad ditenagai oleh mesin Scintilla 5.7.0 dan pemroses sintaksis Lexilla 5.6.0:

- **Dukungan Sintaksis Luas:** Pewarnaan sintaksis untuk **139 lexer resmi Lexilla 5.6.0** (**181 profil bahasa Lua**), format konfigurasi, dan markup (C/C++, Rust, Python, Go, TypeScript, JSON, YAML, Markdown, SQL, Shell, HTML/CSS, Lua, Zig, Cangjie, dan lainnya).
- **Deteksi Encoding Cerdas:** Mengintegrasikan pustaka `uchardet` untuk mendeteksi secara instan set karakter UTF-8, UTF-16, ISO-8859, Windows-1252, hingga Shift-JIS tanpa risiko teks rusak (_garbled text_).
- **Indikator Garis & Lipatan Kode (Code Folding):** Visualisasi blok fungsi, struktur percabangan, dan penanda indentasi yang memudahkan penjelajahan berkas kode yang panjang.

---

## 2. Navigasi Cepat Dual-Mode: Omnibar & Command Palette

Navigasi dokumen dan eksekusi perintah dapat dilakukan secara instan lewat keyboard:

### Quick Open (Omnibar Pencarian Berkas)

- **Pintasan:** `Cmd+P` (macOS) / `Ctrl+P` (Linux/Windows)
- **Fungsi:** Menampilkan bilah pencarian mengambang (_floating omnibar_) dengan algoritma pencocokan samar (_fuzzy matching_). Anda dapat langsung membuka berkas dalam struktur proyek hanya dengan mengetikkan beberapa karakter dari nama berkas tersebut.

### Command Palette (Peluncur Perintah)

- **Pintasan:** `Cmd+Shift+P` (macOS) / `Ctrl+Shift+P` (Linux/Windows)
- **Fungsi:** Mengakses lebih dari 100 aksi aplikasi, utilitas konversi, format kode, serta konfigurasi tema tanpa harus menjelajahi bilah menu secara manual.

---

## 3. Perbandingan Berkas Visual (Side-by-Side Visual Diff)

SparkNotePad menyertakan dialog visual perbandingan berkas bawaan (`FileDiffDialog`):

- **Penyelarasan Gulir Otomatis:** Kedua panel teks (kiri dan kanan) terkunci secara tersinkronisasi saat digulirkan.
- **Pewarnaan Selisih Baris:**
  - Hijau: Baris yang ditambahkan.
  - Merah: Baris yang dihapus.
  - Kuning/Oranye: Baris yang dimodifikasi.
- **Navigasi Pintas:** Tekan `F7` untuk melompat ke blok perbedaan berikutnya, atau `Shift+F7` untuk kembali ke blok sebelumnya.
- **Deteksi Otomatis:** Membandingkan dokumen yang sedang aktif dengan berkas lain di disk atau riwayat simpanan sebelumnya.

---

## 4. Panel Proyek (Project Tree Dock) dengan Filter Instan

- **Penyematan Fleksibel (ADS):** Panel struktur berkas proyek dapat digeser, disematkan di sisi kiri/kanan/bawah, atau dilepas sebagai jendela mengambang terpisah.
- **Bilah Penyaring Real-Time:** Dilengkapi bilah input filter pencarian dengan dukungan wildcard (`*.cpp`, `*.h`) dan pencarian teks parsial secara instan.
- **Pengawasan Sistem Berkas (File System Watcher):** Struktur direktori secara otomatis diperbarui saat ada penambahan atau penghapusan berkas di luar aplikasi.

---

## 5. Pemantauan Berkas Log Real-Time (Log Tail Monitoring)

- **Pintasan:** `Cmd+Alt+M` (macOS) / `Ctrl+Alt+M` (Linux/Windows)
- **Fungsi:** Memantau berkas log sistem atau keluaran server secara langsung (_live tailing_) menggunakan antarmuka peristiwa sistem berkas native (`FSEvents` di macOS dan `inotify` di Linux).
- **Fitur Gulir Otomatis:** Otomatis menggulirkan kursor ke baris paling akhir saat data log baru ditulis oleh proses lain, tanpa mengunci atau memblokir penyuntingan berkas.

---

## 6. Rangkaian Menu Tools Gaya Notepad++

SparkNotePad v1.3.9 menyatukan utilitas pengembang tingkat lanjut ke dalam menu utama **Tools**:

- **Submenu Hash Kriptografis**: Dukungan algoritma MD5, CRC32, XXHASH, SHA-1, SHA-256, dan SHA-512 dengan aksi Generate (seluruh berkas), Generate Dari Berkas, Generate Dari Teks Terpilih, serta Verifikasi Checksum.
- **Validator Hash & Otentisitas**: Peluncur langsung verifikasi streaming hash berbasis buffer 64 KB.
- **Submenu MIME Tools**: Encode/Decode Base64, URL Percent Encode/Decode, dan Quoted-Printable Encode.
- **Submenu Konverter Format**: Konversi dua arah ASCII <-> Heksadesimal dan Desimal <-> Heksadesimal.
- **Enkripsi Dokumen AES-256**: Enkripsi dokumen berkekuatan militer dengan PBKDF2 (100.000 putaran) kini terorganisasi rapi di menu Tools.

---

## 7. Tombol Plus (+) pada Tab & Pratinjau dalam Tab (v1.3.9)

- **Tombol Plus Bilah Tab**: Tombol `+` terintegrasi di samping bilah tab untuk membuka dokumen baru secara instan dengan satu klik.
- **Pratinjau Markdown dalam Tab**: Klik kanan tab `.md` menyediakan opsi pratinjau langsung di dalam tab editor dengan gaya resmi GitHub tanpa harus membuka jendela luar. Dilengkapi antrean unduhan asinkron sehingga lencana daring dan gambar remote ditampilkan secara utuh saat terhubung ke internet.
- **Penjelajah Berkas File Commander**: Panel explorer ditingkatkan dengan ergonomi komandan dua panel, rekam jejak breadcrumb, bookmark cepat, dan bilah status metrik.
- **Toggle Tampilan Hex / Binary**: Beralih seketika antara teks biasa dan tampilan dump heksadesimal melalui `Tools > Toggle Hex / Binary View` (diposisikan tepat di bawah Bandingkan / Compare, `Ctrl+Alt+H` / `Cmd+Alt+H`).

---

## 8. Skalabilitas Universal High-DPI, Retina & Multi-Monitor (v1.3.9)

- **Rendering Font Teroptimasi LCD**: Mengaktifkan `SC_EFF_QUALITY_LCD_OPTIMIZED` dan double-buffered drawing (`setBufferedDraw(true)`) demi ketajaman teks maksimal pada layar MacBook Retina (Apple Silicon & Intel), layar 4K/5K/6K eksternal, dan resolusi generik 1366×768 / 1080p.
- **Adaptasi Skala Otomatis**: Menghitung ulang metrik font dan geometri canvas seketika saat terjadi perubahan rasio piksel atau perpindahan layar (`DevicePixelRatioChange` dan `ScreenChangeInternal`).

---

## 9. Koleksi Lengkap 139 Lexer Lexilla 5.6.0 (181 Profil Lua)

SparkNotePad mengadopsi seluruh **139 lexer resmi Lexilla 5.6.0** ke dalam **181 profil bahasa Lua teraudit**, mencakup bahasa modern dan klasik seperti AsciiDoc, BibTeX, Bicep, Cangjie, Clojure, Crystal, Elixir, GDScript, GLSL, HLSL, JSON5, LLVM IR, Mojo, Nix, OCaml, Raku, Solidity, SystemVerilog, Typst, WebAssembly, WGSL, dan Zig.

---

## 10. Tab Khusus Preferensi & Ergonomi Menu Desktop

- **Tab Themes & Toolbar (Tab 3)**: Menggabungkan konfigurasi tema visual, penggeser transparansi jendela, interval `tail -f`, proteksi penempatan multi-layar, serta manajer 28 paket ikon toolbar dengan kartu deskripsi elegan, ukuran dinamis 16x16 hingga 64x64, pratinjau langsung, dan pemuat paket eksternal.
- **Tab Custom Toolbar Config (Tab 4)**: Editor visual bilah alat terintegrasi langsung dalam Preferensi (`CustomizeToolbarWidget`) lengkap dengan filter pencarian, tambah/hapus aksi, pengurutan tombol, pemisah kustom, dan hot-reload instan.
- **Hierarki Menu Standar Desktop**: Tampilan Hex/Biner di bawah Bandingkan, Mulai Ulang Aplikasi di menu aplikasi macOS tepat di atas Keluar (`QAction::ApplicationSpecificRole`), deduplikasi palet emoji, dan pembersihan menu Tampilan (View).

---

## 11. Peningkatan Mesin Inti v1.3.9 & Pengemasan Handal

- **Inti Resmi Scintilla 5.6.9 & Lexilla 5.5.5**: Akselerasi kueri posisi baris awal, peningkatan kapasitas buffer lexeme 40-byte, pemetaan kategori Unicode 17, dan pengerasan keamanan memori pada seluruh lexer.
- **Pewarnaan Sintaksis Markdown Front-Matter**: Dukungan pewarnaan bawaan untuk pembatas metadata (`---`, `+++`, `{}`), kunci atribut, dan nilai payload pada `src/languages/markdown.lua`.
- **Preferensi Bahasa Default Dokumen**: Pengaturan `DefaultLanguage` pada `Preferences > Editor` yang diterapkan otomatis pada setiap dokumen baru tanpa judul.
- **Invarian Pencarian & Penggantian Regex**: Perbaikan infinite loop pada pencocokan regex panjang 0 di Replace All dan pencegahan otomatis arah pencarian mundur pada mode Regular Expression.
- **Paket DMG macOS Bebas Bloatware & Berlatar Belakang Visual**: Pemangkasan framework Qt yang tidak diperlukan menghasilkan ukuran installer ramping ~31–33 MB, didukung file template master `.DS_Store` yang menjamin tampilan gambar background dan posisi ikon selalu presisi di build local maupun GitHub Actions.

---

## 12. Peningkatan Fitur Mayor Rilis v1.4.5 & Suite Produktivitas

SparkNotePad v1.4.5 menghadirkan 12 fitur pilar utama:

- **Tumpukan Tab Ditutup & Buka Kembali Tab (`Ctrl+Shift+T` / `Cmd+Shift+T`)**: Mengembalikan hingga 50 tab terakhir lengkap dengan kursor, rasio scroll, encoding, bahasa, dan tag warna tab.
- **Penandaan Warna & Pengelompokan Tab**: 8 preset warna kontras tinggi dengan garis visual tepi atas dan penyimpanan persisten via QSettings.
- **Manajer Autosave & Pemulihan Crash (Interval 10 Detik, Izin Strict 0600)**: Snapshot latar belakang berkas yang dimodifikasi dengan checksum integritas SHA-256 dan dialog pemulihan interaktif saat startup.
- **Mesin Escape Karakter Pencarian Diperluas**: Dukungan `\xHH` (heksadesimal), `\dDDD` (desimal), `\0` (NUL), `\b`, `\f`, dan `\v` pada Cari/Ganti dan Quick Find.
- **Audit 100+ Lexer & Dukungan Bahasa Modern (Total 129 Bahasa)**: Lexer baru untuk Crystal (`.cr`), Cangjie (`.cj`), LLVM IR (`.ll`), dan JSON5 (`.json5`); pembaruan standar C23, Rust 2024, Swift 6, dan TypeScript 5.8.
- **Pipeline Ekspor Asli Markdown / HTML / PDF**: Integrasi modul murni `Qt6::PrintSupport` dan fallback Pandoc untuk konversi berkas siap cetak dengan ukuran kertas kustom.
- **Peningkatan Pratinjau Markdown (Diagram Mermaid & Rumus Matematika LaTeX)**: Rendering diagram alur, sekuens, state, dan rumus matematika LaTeX (`$$...$$` dan `$...$`) serta Two-Way SyncScroll sinkronisasi scroll dua arah editor dan pratinjau.
- **Suite Alat Pengembang (Developer Tools Suite)**: Format & Minifikasi JSON, Enkoding/Dekoding URL, Escape/Unescape Unicode, Generator UUID v4, dan Dialog Konverter Unix Epoch Timestamp.
- **Penanda Navigasi Scrollbar & Pengalih Header/Source Berpasangan (`F4` / `Alt+O`)**: Navigasi instan dua arah antara header (`.h`/`.hpp`) dan implementasi (`.cpp`/`.c`), serta berkas kode dan tes TypeScript/JavaScript (`.test.ts`).
- **Parser & Penegakan Otomatis `.editorconfig` Asli**: Penegakan gaya indentasi (Tab/Spasi), lebar tab, dan format EOL dengan penelusuran hierarki direktori hingga `root = true`.
- **Panel Riwayat Clipboard & Inspektur Karakter Unicode**: Panel dock riwayat clipboard FIFO 20 entri dengan filter pencarian dan panel inspektur Unicode real-time dengan rincian code point U+XXXX, UTF-8/16/32, dan entitas HTML.
- **Fuzzy Quick Switcher (`Cmd+P` / `Ctrl+P`) & Panel Minimap Dokumen**: Dialog frameless spotlight dengan skor subsekuens fuzzy untuk tab terbuka dan berkas terbaru, serta panel minimap Scintilla dengan batas pengaman dokumen besar (> 50 MB) dan integrasi macOS Dock recent documents.

---

## 13. Ikonografi Modern, Ergonomi Menu Konteks, Pewarnaan Sintaks & Standar Rilis v1.4.6

- **30 Paket Ikon Toolbar Modern Baru (Total 69 Koleksi Bawaan)**: Menambahkan 30 koleksi ikon modern (16x16 hingga 64x64): `01-macos-big-sur`, `02-windows-11-fluent`, `03-arc-browser-glow`, `04-nordic-frost-minimal`, `05-dracula-cyber-neon`, `06-catppuccin-macchiato`, `07-tokyo-night-storm`, `08-synthwave-80s`, `09-monokai-pro-vivid`, `10-solarized-accent`, `11-retro-commodore-64`, `12-retro-win95-classic`, `13-matrix-phosphor-green`, `14-gameboy-nostalgia`, `15-pixel-dungeon-rpg`, `16-claymorphism-3d`, `17-skeuomorphic-leather-brass`, `18-neu-brutalism-bold`, `19-isometric-voxel-3d`, `20-origami-paper-fold`, `21-cyberpunk-2077-yellow`, `22-lofi-aesthetic-grain`, `23-vaporwave-pastel-sunset`, `24-astronomy-deep-space`, `25-botanical-nature-green`, `26-blueprint-schematic`, `27-chalkboard-handdrawn`, `28-gouache-art-paint`, `29-stained-glass-mosaic`, `30-swiss-minimal-3d`.
- **Ergonomi Menu Konteks Editor**: Menambahkan **Paste & Cocokkan Format** (`pasteAndMatchStyle`) dan **Cari di Google** (`searchOnGoogle`). Konversi huruf disederhanakan langsung menjadi **HURUF BESAR** dan **huruf kecil**.
- **Opsi Baru Preferensi Umum**: Sakelar untuk Deteksi Otomatis Enkoding Karakter (`enableEncodingAutoDetection`) dan Dialog Konfirmasi Simpan Semua (`enableSaveAllConfirmation`).
- **Peningkatan Pewarnaan Sintaks & Keselamatan Kontras WCAG 2.1**: Perhitungan luminansi matematis memastikan kontras teks minimal 4,0:1 di seluruh 70+ tema. Lencana Emas Visibilitas Tinggi (`#FFD700`) untuk penanda TODO/FIXME, urutan escape kuning amber hangat, dan indikator kotak batas melengkung tersinkronisasi tema.
- **Standar DMG Ringan macOS Kanonikal (30MB–40MB)**: Pengemasan rilis DMG dikalibrasi presisi pada 38MB–39MB dengan mempertahankan pustaka universal Qt dan plugin format gambar standar.
- **Standar Bersih Notepad++ Classic**: Menghapus seluruh bayangan jatuh, halo sekitar, ubin abu-abu, dan artefak tepian pada seluruh paket baru.
- **Bilah Alat Gelap Permanen**: Latar belakang `#21252b` dipertahankan di seluruh mode dan tema untuk memastikan kontras ikon yang tajam.
- **Penguatan Linter & Peninjauan Kode Bebas Defek (14 Pilar)**: 100% lulus bersih pada pengujian `cppcheck`, `clangd`, `clang-tidy`, `trunk check`, `lint-check.sh`, dan `ctest`.
- **Arsitektur Pewarnaan Tab Mode Split Modern & Harmonisasi Tema**: Menghilangkan warna gradien gelap metalik dan garis oranye/peach bawaan ADS pada mode split dengan menetapkan `ads::CDockManager::DisableStylesheet, true` serta menyatukan seluruh tata gaya tab dan dock manager secara eksklusif melalui `ThemeManager`. Mengimplementasikan hierarki visual ganda (dual-state) adaptif tema pada panel editor split:
  - **Tab Aktif pada Panel Split Terfokus**: Latar belakang kartu editor (`%5`), garis aksen tema atas (`2px solid %6`), teks primer tebal (`%2`, weight 600), dan menyatu mulus ke kanvas editor.
  - **Tab Aktif pada Panel Split Tidak Terfokus**: Latar belakang kartu editor (`%5`), garis indikator halus (`2px solid %12`), dan teks primer terbaca (`%2`, weight 500), menjamin 100% bebas bentrok tema pada seluruh palet terang, gelap, dan kustom.
  - **Tab Tidak Aktif**: Latar belakang wadah harmonis (`%1`), teks sekunder (`%4`), serta efek hover halus (`%3`, teks `%2`).
  - **Bilah Pemisah Splitter (`ads--CDockSplitter::handle`)**: Garis batas tema 1px (`%3`) dengan iluminasi aksen interaktif (`%6`) saat disentuh kursor.
  - **Tombol Tutup Tab & Tombol Tambah Tab**: Ikonografi SVG adaptif tema dengan efek sentuh koral lembut (`rgba(235, 87, 87, 0.25)`).
- **Penyempurnaan Auto-Completion & Default Non-Intrusif**: Auto-completion dinonaktifkan secara default (`autoCompletion = false`) di setelan aplikasi untuk mencegah gangguan popup saat mengetik. Menghapus pemicu auto-fill agresif (`autoCSetFillUps("")`), mencegah penyisipan kandidat saat menekan spasi atau kurung buka. Menetapkan batas trigger minimal 3 karakter dengan perlindungan dokumen besar (>5MB).
- **Harmonisasi Nama Tema & Brand SparkNotepad**: Mengubah nama palet default terang menjadi `sparkNotepad` ("SparkNotepad Default") dengan pemetaan kompatibilitas mundur untuk setelan `notepadNext`.
- **Perbaikan Siklus Hidup Live Preview & Engine Markdown**: Menyelaraskan visibilitas dock preview dengan editor aktif di `MainWindow`. Mengintegrasikan Admonition / Callout resmi GitHub (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`), generator Daftar Isi otomatis (`[TOC]` / `{:toc}`), penanda slug heading (`<h1 id="...">`), emoji shortcode (`:rocket:`, `:sparkles:`, dll.), chip pintasan keyboard (`[[Key]]`), dan penyatuan pipeline ekspor HTML/PDF.
- **Optimasi Kinerja & Eliminasi Beban Berat**: Mengoptimalkan `HighlightedScrollBar` dengan pra-kalkulasi geometri track di luar loop render dan mengganti pemecah kata regex di `MarkdownSafePreviewDock` dengan pencacah linier nol alokasi heap.
- **Engine Pembaruan Multi-Build updates.json & Force-Update Komprehensif**: Memperbarui `updates.json` ke v1.4.6 mencakup seluruh matriks rilis (macOS Apple Silicon & Intel lintas Qt 6.2–6.12, paket Linux deb & rpm untuk x86_64 dan aarch64, serta skrip helper POSIX). Menerapkan pembaruan wajib (force-update) untuk seluruh versi sebelumnya, dengan pipeline 3-tier unmetered di `ReleaseManager` dan routing paket unduhan langsung di `UpdateDialog`.

---

## 14. Peningkatan Engine Inti, Transfer Sistem, Inspektur POSIX & Penguatan Keamanan CVE 2026 v1.4.7

- **Peningkatan Engine Inti ke Scintilla 5.6.9 & Lexilla 5.5.5**:
  - Scintilla 5.6.9 menghadirkan kategori karakter Unicode 17, tembolok leksem 40 bita, bypass kalkulasi tata letak awal baris untuk akselerasi rendering, perbaikan crash undo riwayat perubahan, dan pemulihan warna penanda/pelengkapan otomatis XPM.
  - Lexilla 5.5.5 menambahkan pewarnaan front-matter Markdown, templat literal bersarang HTML/JS, garis miring regex di kelas karakter, penataan `$variable` ganda PHP, akselerasi `q-string` SQL, serta perbaikan 12 celah keamanan memori (#388).
  - Penerapan 4 patch resmi Lua 5.5.1 untuk stabilitas runtime.
- **Transfer Sistem & Bundel Ruang Kerja Portabel (`SparkTransferManager`)**:
  - Ekspor dan impor preferensi, tema visual kustom (QSS), makro, sesi, dan skrip pengguna ke dalam berkas portabel `.sparkbundle` lintas macOS, FreeBSD, dan Linux.
  - Dilengkapi proteksi sanitasi Zip-Slip (`CVE-2026-57233`), penolakan traversal jalur (`CVE-2026-52886`), verifikasi integritas HMAC-SHA256 dalam memori (`CVE-2026-52885`), dan enkripsi opsional AES-256-CBC.
- **Inspektur Skrip Berkas POSIX & Utilitas Touch (`PosixFileInspector`)**:
  - Deteksi real-time dialek shebang untuk Bash, Zsh, Dash, Ksh, POSIX sh, Python, Lua, dan skrip `rc.d` FreeBSD.
  - Lencana izin `FieldPosixPerms` interaktif pada bilah status dengan peralihan satu-klik izin eksekusi (`chmod +x`).
  - Submenu izin berkas di menu utama untuk beralih izin eksekusi dan menerapkan mode privat khusus pemilik (`chmod 0600`).
  - Utilitas penyesuaian waktu berkas (touch) presisi menggunakan panggilan POSIX `utimes`.
- **Deteksi Enkoding 3-Titik & Proteksi Simpan Berkas Besar Atomik**:
  - Pengambilan sampel 3-titik (kepala 16KB, tengah 16KB, ekor 16KB) untuk keandalan deteksi set karakter berkas besar via `uchardet`.
  - Dukungan eksplisit tanda BOM UTF-32 LE dan BE.
  - Pengamanan penyimpanan berkas di `ScintillaNext::writeToDisk` menggunakan berkas sementara privat berdampingan (`.filename.sparktmp`), izin `0600`, `fsync()`, preservasi mode izin asli, dan operasi POSIX `rename()` atomik.
- **Dialog Go To Multi-Mode & Pratinjau Ganti Nama Aman Pohon Proyek**:
  - Dialog navigasi multi-mode baru yang mendukung Baris:Kolom Visual, Ofset Karakter (`Baris:-Kolom`), dan Ofset Bita Dokumen dengan kalkulasi posisi target langsung.
  - Dialog ganti nama aman di `FolderAsWorkspaceDock` dengan validasi penelusuran jalur, deteksi konflik nama, dan pratinjau uji coba (dry-run).
- **Penguatan Keamanan Komprehensif CVE 2025–2026**:
  - Kekebalan 100% dan pengujian otomatis terhadap `CVE-2026-42214`, `CVE-2026-48778`, `CVE-2026-52885`, `CVE-2026-52886`, `CVE-2026-57233`, `CVE-2026-54758`, dan `CVE-2026-77605`.
  - Penambahan berkas uji `tests/test_v147_features.h` dengan 9 uji coba unit otomatis.
- **Sinkronisasi Katalog Terjemahan**:
  - Pembaruan katalog bahasa Inggris (`i18n/SparkNotePad_en.ts`) dan bahasa Indonesia (`i18n/SparkNotePad_id.ts`) mencapai 2.247 entri, cakupan 100%, 0 entri tertunda, dengan standar ketat EYD V / PASTI.

## 15. Rangkaian Fitur Lengkap Developer Tools, Pratinjau Markdown Aman GitHub Primer & Restrukturisasi Menu v1.5.0

- **Rangkaian Lengkap Developer Tools (`DeveloperToolsEngine` & `DeveloperToolsDialog`)**:
  - Dialog interaktif multi-tab Developer Tools Hub (`Ctrl+Alt+T` / `Ctrl+Cmd+T`) dengan 5 tab fungsional:
    - **Hash Tools**: 11 algoritma hash kriptografis (MD5, SHA-1, SHA-224, SHA-256, SHA-384, SHA-512, SHA3-224, SHA3-256, SHA3-384, SHA3-512, Keccak-256), hashing berkas, dan perbandingan checksum berdampingan.
    - **MIME Tools**: Enkode/dekode Base64 baris demi baris, Quoted-Printable (RFC 2045), URL encode/decode, dan HTML entities encode/decode.
    - **Converter Tools**: Konverter basis Radiks (Biner, Oktal, Desimal, Heksadesimal), ASCII <-> Heksadesimal, dan konversi huruf (Title Case, Invert Case, Sentence Case).
    - **Encryption Tools**: Proteksi Enkripsi Dokumen HTML dengan 3 mode (Injeksi JS escape, Base64 `atob()`, dan Password AES-256-GCM dengan harness runtime dekripsi CryptoJS tertanam) plus pengukur kekuatan kata sandi real-time.
    - **Developer Tools**: Pemformat dan pemadat untuk JSON, XML, HTML, CSS, JS; Inspektur Token JWT RFC 7519; pembuat UUID v4; dan konverter Unix Epoch / ISO-8601.
- **Pratinjau Langsung Markdown Aman GitHub Primer Sempurna (`mjbvz/vscode-github-markdown-preview-style`)**:
  - Rekayasa ulang engine perender pratinjau yang sepenuhnya selaras dengan token visual GitHub Markdown Preview.
  - Pembersihan seluruh artefak internal Qt rich text demi menjaga tipografi GitHub native, garis batas, zebra striping tabel, dan kotak kode.
  - Kontainer blok kode modern GitHub Primer dengan background gelap `#0d1117`, pill header berkas (`#161b22`, border `#30363d`), lencana pill rounded (`#21262d`), tombol salin bersih (`[ ❐ ]` / `[ ⎘ Copy ]`), dan tipografi monospace murni.
  - Jaminan eksekusi skrip bash 100% valid saat disalin: normalisasi sintaks strict mode multiline `IFS=$'[\r\n\t ]*'` menjadi `IFS=$'\n\t'`, konversi tanda kutip cerdas ke ASCII, pemaksaan Unix LF murni, pembersihan spasi di akhir baris, dan eliminasi label salin redundan (`[📋 Salin Perintah / Copy Code Block]`, dll.), menjamin perintah bash yang disalin dapat langsung dijalankan di terminal tanpa kesalahan sintaks.
  - Integrasi penormal SVG otomatis untuk Shields.io (mengganti `font-size="100"` menjadi `10`, menghapus `transform="scale(.1)"`, menskalakan ulang textLength, dan menerapkan batas klip kanvas), melenyapkan masalah lencana bertumpuk dan meluap.
  - Pembersihan atribut `width="100%"` yang tidak didukung Qt (mencegah gambar menciut ke -2px), pembatasan lebar gambar ke batas viewport (maksimal 850px), serta relayout asynchronous ter-debounce (`performDeferredRelayout()`) setelah gambar remote selesai diunduh untuk menjaga ketinggian dokumen yang presisi.
  - Sinkronisasi Scroll Presisi Sub-Pixel Anchor-Bracketed: menggantikan rasio baris linear dengan interpolasi sub-pixel berbasis kurung anchor (`findAnchorBracket`), melenyapkan drift scroll dan lagging pratinjau sehingga editor dan preview sejajar sempurna secara real-time.
  - Ketahanan dokumen masif: divalidasi pada dokumen teknis raksasa (seperti panduan Zimbra 10.1.21 dengan 6.000+ baris) tanpa lonjakan memori, jeda, atau batasan perenderan.
  - Melenyapkan jeda 3,1 detik pembangunan database font macOS pada setiap perenderan dengan mengganti font tidak terdaftar `-apple-system` menjadi `'Helvetica Neue', Helvetica, Arial, sans-serif` di 30 tema Markdown.
  - Dukungan native GitHub Alert Callouts (`[!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`) dengan garis tepi dan lencana resmi.
  - Penghapusan total tombol dan fungsi "Open in Default Browser" di seluruh dock dan widget pratinjau demi keamanan maksimal dan operasi mandiri tanpa bloatware.
- **Restrukturisasi Menu Tingkat Atas**:
  - Menu tingkat atas **Format** untuk Enkoding Karakter dan Konversi Pemisah Baris.
  - Relokasi **Run & External Execution** ke menu `Tools -> Run & External Execution` (`Ctrl+Alt+R` / `F5`).
  - Submenu khusus **Developer Tools** di dalam `Tools`.
- **Peningkatan Sakelar Tampilan & Manajemen Window**:
  - Kontrol menu Window lengkap (Zoom, Tile Left/Right, Bring All to Front, Tab Navigasi).
  - Sakelar tampilan untuk Nomor Baris, Pelipatan Kode, Garis Panduan Indentasi, Sorotan Baris Kursor, dan Mode Hanya-Baca.
- **Perbaikan & Modernisasi Sistem Pewarnaan Tab (`TabColorManager` & `DockedEditor`)**:
  - Rekayasa ulang menyeluruh gaya tab: mengganti styling border lokal yang rapuh dengan stylesheet ADS lengkap yang mempertahankan sudut melengkung (`6px`), gradien latar tema, serta status tab aktif/tidak aktif dan efek tombol tutup.
  - Garis aksen atas 3px (`border-top: 3px solid <warna>`) dengan tint latar belakang lembut (28% tab aktif, 14% tab tidak aktif).
  - Dukungan warna untuk berkas baru tanpa judul (`new 1`, `new 2`) dengan migrasi persistensi otomatis saat berkas disimpan atau diubah namanya.
  - Penambahan pemilih warna interaktif `Warna Kustom...` (`QColorDialog`) dan aksi `Hapus Warna Tab` berikon visual.
  - Sinkronisasi dinamis terhadap pergantian tema Terang/Gelap tanpa kehilangan konfigurasi warna tab aktif.
- **Pemisah Visual Menu Konteks Editor**:
  - Penambahan pemisah visual khusus antara `Select All` dan `UPPER CASE` / `lowercase` pada menu klik kanan editor Scintilla, memisahkan perintah seleksi global secara ergonomis dari operasi transformasi teks.
- **Tata Letak & Tooltip Menyeluruh Dialog Alat Pengembang (Developer Tools Hub)**:
  - Standardisasi ukuran tombol yang kompak (`font-size: 10px`, `padding: 2px 6px`, `min-height: 24px`, font dasar dialog `9.5pt`) melenyapkan pemotongan teks tombol di seluruh bahasa dan resolusi layar.
  - Penghapusan pembatasan lebar kaku dan pemecahan baris kontrol utilitas menjadi dua baris berimbang (`rowJwt` dan `rowUuid`).
  - Penambahan tooltip interaktif informatif (`setToolTip(...)`) pada 100% kontrol dialog tanpa terkecuali (tombol, tab, kolom teks, checkbox, spinbox, dan combobox).
- **Penataan Jarak Vertikal & Line-Height Baris Lencana Shields.io**:
  - Penegakan `line-height: 34px` dan margin proporsional pada paragraf yang memuat lencana/badge Shields.io (seperti pada README SparkleSFTP), melenyapkan tuntas pemotongan vertikal dan tumpang tindih lencana.
- **Lokalisasi Penuh Bahasa Indonesia & Inggris (i18n)**:
  - Cakupan terjemahan 100% tuntas untuk Bahasa Indonesia (`SparkNotePad_id.ts`, 2.347 entri) dan Bahasa Inggris (`SparkNotePad_en.ts`, 2.376 entri) dengan 0 entri unfinished, terkompilasi langsung ke pustaka biner `.qm`.

## 16. Pembaruan Engine Inti v1.5.5 (`Scintilla 5.7.0` / `Lexilla 5.6.0`), 139 Lexer & Addendum Keamanan Lintas-OS

- **Pembaruan Engine Terpin**: Sinkronisasi `Scintilla 5.7.0` dan `Lexilla 5.6.0` (terverifikasi SHA-256 melalui `cmake/pins.cmake`), mempertahankan Lua `5.5.1` ter-patch (#1–#4) serta perbaikan UB `strncpy-param-overlap` pada `LexDMIS.cxx` (`thirdparty/PATCHES.md`).
- **139 Lexer & 181 Profil Teraudit**: Perbaikan 16 ketidaksesuaian `L.lexer` lama dan penambahan 52 profil bahasa yang hilang (`tools/gate_profiles.py --min 125`), lengkap dengan batas keyword aman (`0..8`) dan dukungan substyle opt-in.
- **Stabilitas Gaya Simbolik (`SCE_*`)**: Penambahan `src/StyleNames.h` (`2.211` konstanta), `migrations/style-id-map-1.5.5.json` (`0` regresi ID numerik dibanding `v1.5.0`), dan helper `LexerStyleHelper`.
- **Addendum v1.5.5 — Penguatan Keamanan, Stabilitas & Paritas Lintas-OS (`ADD-155-01`..`ADD-155-10`)**:
  - **Sandbox Lua `5.5.1` Ketat & Panic Non-Fatal**: Membatasi `package.searchers` ke resource QRC, memblokir `require("debug")` / `os.*` / `io.*` bahkan sesudah reinisialisasi `LuaExtension`, menegakkan alokator terbatas `32 MiB` + hook batas instruksi, dan menghapus `qFatal`.
  - **Strict Offline `MarkdownBrowser` & Paritas FreeBSD**: Memblokir request `http`/`https` saat mode offline aktif, menegakkan TLS 1.2+ serta batas gambar/SVG `10 MiB`, mengganti hardcode `/bin/bash` ke fallback POSIX `/bin/sh` + quoting aman, serta menghadirkan paritas `Q_OS_FREEBSD` di 6 berkas sumber.
  - **Keamanan Seam `4 MiB`, Pemulihan Atomik & Komputasi Terbatas**: Menambahkan carry-over UTF-8/UTF-16/UTF-32 lintas batas pembacaan `4 MiB`, memperkuat `writeToDisk()` terhadap symlink & short write, memigrasikan `AutosaveRecoveryManager` ke `QSaveFile` (`0600` + UUID unik), mengganti matriks diff `O(N*M)` dengan Hirschberg LCS iteratif berbatas, membatalkan pencarian/ganti berisiko ReDoS di `FindReplaceDialog`, menambah watcher `TailMonitoringManager` refcounted, dan menyelaraskan kontras warna `SearchResultsDock`.
- **Sumber Tunggal Versi & Gerbang Kualitas**: Konsolidasi versi di berkas `VERSION` (`1.5.5`), cakupan terjemahan `en`/`id` `2.536` entri (`0` unfinished), kelulusan penuh `32` suite `SparkNotePadTests` (`224` kasus uji pada Release & `ASan+UBSan` + libFuzzer smoke), serta `0` isu pada `clang-tidy`, `cppcheck`, `flawfinder`, dan `trunk check`.

## 18. Pengerasan Keamanan, Pintasan Makro Persisten & Pembersihan Kode Mati v1.6.5

- **CryptoManager (`CWE-327`, `CWE-316`)**: Mengganti tabel lookup `PortableAes` non-macOS dengan OpenSSL `EVP_aes_256_cbc()` dan membersihkan buffer `passBytes` / `padded` di seluruh jalur keluar.
- **Pengerasan MCP, Pratinjau, Sandbox JS & Pembaruan**: `LocalMcpServer` (`APP_VERSION`, `CWE-190`, batas `16` klien, HTTP `405`/`501`, notifikasi MCP `202 Accepted`), `MarkdownBrowser` (guard SVG `<!ENTITY`/kedalaman XML, batas raster `<= 8192px`, blok SSRF link-local), `JsEvaluator` (`node:vm`), `NetworkSecurityPolicy` (`.app` & symlink), `ExternalToolManager`, `SparkTransferManager`, `UpdateDialog`/`ReleaseManager`, dan `MacServicesHandler.mm`.
- **Handler, Kinerja & Pembersihan**: Pintasan makro persisten (`QSettings` `"MacroShortcuts"`), guard duplikasi nama, perbaikan leak destruktor `MacroManager`, indeks multiline `O(N)` di `FindInFilesEngine`, edit multi-caret terurut balik di `ColumnEditorDialog`, penyegaran cache terverifikasi byte di `DocumentationManager`, serta penghapusan modul mati (`InlineMathEvaluator`, `ScrollbarNavigationMarkers`, `EditorSelectionIterator`).

## 17. Pencarian Lintas File, Pemeriksa Ejaan Hibrida, UI MCP Opt-In, Akselerasi OpenSSL/Python Asinkron & CI FreeBSD v1.6.0

- **Find in Files Multi-Thread + `rg` Opsional (`SNP-160-01`)**: Menghadirkan tab ke-4 (**Find in Files**) pada `FindReplaceDialog`, mengaktifkan `actionFindInFiles` (`Cmd+Shift+F`/`Ctrl+Shift+F`), mengimplementasikan `FindInFilesEngine` (filter glob, proteksi siklus symlink, lewati biner, batas baris raksasa `1 MiB`, batal `< 100 ms`, serta akselerasi opsional `rg --json --` dari `$PATH`), dan entri lompat ke berkas di `SearchResultsDock`.
- **Pemeriksa Ejaan Native Hibrida Tanpa Bloat (`SNP-160-02`)**: Pemeriksa garis gelombang berbasis viewport (`±150` baris, debounce `180 ms`) pada indikator `"spell_checker"` memakai AppKit `NSSpellChecker` di macOS dan probing runtime `QLibrary` (`hunspell-1.7`/`1.6`/`hunspell`) di Linux/FreeBSD dengan fallback `NullSpellChecker`, kamus pribadi (`spell_personal.dic`), saran menu konteks, dan tombol Preferences.
- **Pemangkasan Bloat & `simdutf` Minimal Opt-In (`SNP-160-03`)**: Menghapus dependensi mati `QSimpleUpdater` (`ReleaseManager` menangani pembaruan secara mandiri) dan menambah jalur opsional `simdutf` `v8.2.0` (`-DSNP_USE_SIMDUTF=ON`, default `OFF`, terpin SHA-256, tanpa `-march=native`).
- **Kripto OpenSSL, CSP HTML, Python Asinkron & Batas Makro (`SNP-160-04`)**: Memperbarui KDF `CryptoManager` Linux/FreeBSD ke OpenSSL `PKCS5_PBKDF2_HMAC`, HMAC streaming, dan `std::memcpy`; memperketat pengecekan `.sparkbundle`; menambah CSP `<meta>` + `addEventListener` pada HTML terproteksi `DeveloperToolsEngine`; memindahkan `PythonScriptEngine` ke eksekusi asinkron `PythonScriptTask`; serta membatasi `Macro::replayTillEndOfFile()` (`100.000` iterasi maks).
- **`LocalMcpServer` Opt-In & Tab `&Integrations` (`SNP-160-05`)**: Pemisahan via sinyal/slot dari `EditorManager` beserta tombol loopback (`127.0.0.1`/`::1`, non-aktif default) dan kontrol salin/rotasi token Bearer di `PreferencesDialog`.
- **Kebersihan Visibilitas, CI FreeBSD 14.4 & Perluasan Uji (`SNP-160-06`, `SNP-160-07`)**: Membatasi `-fvisibility=hidden` pada `lua`/`uchardet`, menambah alur CI FreeBSD 14.4 otomatis (`vmactions/freebsd-vm`), memperbaiki double-free `CWE-415` pada `EncodingDetector::detectUchardet()`, `UBSan` `vptr` di `TailMonitoringManager`, hang `CWE-835` di `LexModula.cxx`, false-positive HTTP `401` di `LocalMcpServer`, pembersihan kunci RAII di `DeveloperToolsEngine`, keamanan offset UTF-8 `SpellCheckDecorator`, serta propagasi error Python asinkron; meluluskan `36` suite `SparkNotePadTests` (`257` uji pada Release & `ASan+UBSan`), dan menyinkronkan `2.589` entri terjemahan EN/ID (`0` unfinished) + `artifacts/sbom-1.6.0.cdx.json`.

---

Lanjutkan ke bab berikutnya: [[Antarmuka dan Koleksi Tema|03-Antarmuka-dan-Tema]].
