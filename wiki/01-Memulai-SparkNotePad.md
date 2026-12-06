# Panduan Memulai SparkNotePad

Selamat datang di dokumentasi resmi **SparkNotePad**! Panduan ini dirancang untuk membantu Anda mengunduh, memasang, dan mengonfigurasi SparkNotePad pada sistem operasi **macOS**, **Linux**, dan **FreeBSD** secara cepat dan efisien.

---

## 1. Persyaratan Sistem Minimum

Sebelum melakukan instalasi, pastikan sistem komputer Anda memenuhi spesifikasi berikut:

- **Sistem Operasi:**
  - macOS 12 (Monterey) hingga macOS 26+ (kanonikal Qt 6.8–6.12; dukungan Intel 10.15/11 via Qt 6.2/6.5)
  - Distribusi Linux modern 64-bit dengan glibc 2.31+ (Ubuntu 20.04+, Debian 11+, Fedora 40+, Arch Linux)
  - FreeBSD 13.x, 14.x, atau 15-CURRENT (arsitektur `amd64` / `aarch64`)
- **Memori (RAM):** Minimal 256 MB (Direkomendasikan 1 GB+ untuk pengolahan file log berukuran besar)
- **Ruang Disk:** 80 MB untuk file aplikasi biner

---

## 2. Instalasi di macOS

### Menggunakan Paket Biner Resmi (.dmg)

1. Unduh berkas disk image terbaru: `SparkNotePad-v1.5.5-x64.dmg` atau `SparkNotePad-v1.5.5-arm64.dmg` dari halaman [GitHub Releases](https://github.com/alsyundawy/SparkNotePad/releases).
2. Klik dua kali pada berkas `.dmg` untuk membukanya.
3. Seret ikon **SparkNotePad** ke dalam folder **Applications** Anda.
4. Buka SparkNotePad melalui Spotlight (`Cmd + Spasi`) atau Launchpad.

> [!NOTE]
> SparkNotePad dikompilasi menggunakan Apple Hardened Runtime. Jika sistem macOS memunculkan pemberitahuan verifikasi pengembang pada build prarilis (prerelease), klik kanan `SparkNotePad.app`, pilih **Buka (Open)**, lalu konfirmasi **Buka**.

---

## 3. Instalasi di Linux

### Ubuntu & Debian (.deb)

SparkNotePad menyediakan paket native `.deb` yang kompatibel dengan Ubuntu 22.04 LTS, Ubuntu 24.04 LTS, Debian 12 (Bookworm), dan Debian 13 (Trixie):

```bash
# Unduh berkas .deb terbaru dari rilis resmi
wget https://github.com/alsyundawy/SparkNotePad/releases/download/v1.5.5/sparknotepad_1.5.5_amd64.deb

# Pasang dengan resolusi dependensi otomatis menggunakan APT
sudo apt update
sudo apt install ./sparknotepad_1.5.5_amd64.deb
```

> [!TIP]
> Perintah `sudo apt install ./file.deb` lebih direkomendasikan dibandingkan `dpkg -i`, karena APT secara otomatis mengunduh pustaka runtime Qt6 dan dependensi terkait dari repositori resmi.

### Fedora, RHEL & AlmaLinux (.rpm)

Untuk distribusi berbasis RPM (Fedora 40+, AlmaLinux 9+, Rocky Linux 9+):

```bash
# Unduh paket .rpm resmi
wget https://github.com/alsyundawy/SparkNotePad/releases/download/v1.5.5/sparknotepad-1.5.5-1.x86_64.rpm

# Pasang menggunakan manajer paket DNF
sudo dnf install ./sparknotepad-1.5.5-1.x86_64.rpm
```

### Eksekusi Portabel: AppImage

Bagi pengguna distribusi Linux lain (seperti openSUSE, Solus, Void) atau sistem tanpa akses root administrator:

```bash
# Berikan izin eksekusi pada berkas AppImage
chmod +x SparkNotePad-1.5.5-x86_64.AppImage

# Jalankan langsung
./SparkNotePad-1.5.5-x86_64.AppImage
```

---

## 4. Instalasi di FreeBSD

Pada FreeBSD 13.x–15.x (KDE Plasma 6 & XFCE), SparkNotePad dikompilasi dan dijalankan secara native sebagai biner ELF murni tanpa lapisan kompatibilitas Linuxulator maupun Wine:

```bash
# 1. Pasang dependensi build via pkg
sudo pkg install -y git cmake pkgconf qt6 qt6-base qt6-5compat qt6-tools python3 uchardet libxkbcommon libxcb desktop-file-utils

# 2. Klon repositori & kompilasi (Unix Makefiles, -j 4)
git clone https://github.com/alsyundawy/SparkNotePad.git
cd SparkNotePad
export CMAKE_PREFIX_PATH=/usr/local
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/usr/local -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build build -j 4

# 3. Pasang ke sistem lokal
sudo cmake --install build
```

---

## 5. Menjadikan SparkNotePad Editor Bawaan Sistem (Default Editor)

SparkNotePad menyertakan utilitas konfigurasi otomatis yang mendukung macOS, GNOME, KDE Plasma 5/6, XFCE, dan FreeDesktop MIME:

- **Melalui Menu Aplikasi:** Buka SparkNotePad, pilih menu **Alat (Tools)** -> **Jadikan Editor Bawaan (Set as Default Editor)**.
- **Melalui Terminal (Linux):** Jalankan skrip integrasi:

  ```bash
  /usr/share/sparknotepad/scripts/SparkNotePad-Default-Editor-Linux.sh
  ```

Skrip ini akan mendaftarkan asosiasi jenis berkas teks (`text/plain`, `text/x-csrc`, `application/json`, `text/markdown`, dll.) secara otomatis ke dalam konfigurasi `mimeapps.list` serta cache sistem KDE Plasma.

---

## 6. Lokasi Berkas Konfigurasi

Semua pengaturan preferensi disimpan dalam berkas format standar `.ini`:

- **macOS:** `~/Library/Preferences/SparkNotePad/SparkNotePad.ini`
- **Linux & FreeBSD:** `~/.config/SparkNotePad/SparkNotePad.ini`

Lanjutkan ke bab berikutnya: [[Ikhtisar Fitur (Feature Overview)|02-Ikhtisar-Fitur]].
