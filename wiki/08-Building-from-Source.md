# Building from Source

SparkNotePad uses the **CMake** build system (version 3.20 or newer) and modern **C++20** compilers for fast, reliable compilation.

This guide provides step-by-step instructions for building SparkNotePad on **macOS**, **Ubuntu / Debian**, **Fedora / RHEL**, and **FreeBSD**.

---

## 1. Prerequisites & Compiler Support

SparkNotePad requires:

- **C++20 Standard Compiler:** Apple Clang 14+, GCC 12+, or LLVM Clang 15+.
- **CMake:** Version 3.20 or higher.
- **Qt 6 Framework:** Qt 6.2.0 or newer (`qtbase`, `qt5compat`, `qttools`).

Vendored core engines (Scintilla 5.7.0, Lexilla 5.6.0, Lua 5.5.1, uchardet) are embedded in `thirdparty/` and require no manual installation. Secondary Qt helper libraries (Qt-Advanced-Docking-System, SingleApplication, EditorConfig Core) are retrieved automatically via CPM (CMake Package Manager) during initial CMake configuration.

---

## 2. Building on macOS (Apple Silicon & Intel)

### Step 1: Install Build Dependencies via Homebrew

```bash
brew update
brew install cmake pkg-config qt@6
```

### Step 2: Clone the Repository

```bash
git clone https://github.com/alsyundawy/SparkNotePad.git
cd SparkNotePad
```

### Step 3: Configure CMake

Point CMake to the Homebrew Qt 6 installation:

```bash
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6)"
```

### Step 4: Compile the Application Bundle

```bash
cmake --build build
```

Upon completion, the native macOS bundle is located at:

```bash
open ./build/src/SparkNotePad.app
```

---

## 3. Building on Ubuntu & Debian Linux

### Step 1: Install Packages

**Ubuntu 24.04 / 26.04 & Debian 13+:**

```bash
sudo apt update
sudo apt install -y \
    build-essential cmake pkgconf \
    qt6-base-dev qt6-base-private-dev qt6-base-dev-tools \
    qt6-5compat-dev qt6-tools-dev qt6-tools-dev-tools linguist-qt6 \
    libgl1-mesa-dev libxkbcommon-dev libxkbcommon-x11-0 \
    libfontconfig1-dev libfreetype6-dev libxcb1-dev libxcb-cursor-dev \
    dpkg-dev rpm
```

**Ubuntu 22.04 LTS & Debian 12:**

```bash
sudo apt update
sudo apt install -y \
    build-essential g++-12 cmake pkg-config \
    qt6-base-dev qt6-base-dev-tools \
    qt6-5compat-dev qt6-tools-dev qt6-tools-dev-tools linguist-qt6 \
    libgl1-mesa-dev libxkbcommon-dev libxkbcommon-x11-0 \
    libfontconfig1-dev libfreetype6-dev libxcb1-dev libxcb-cursor-dev \
    dpkg-dev rpm
```

### Step 2: Configure & Compile

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Step 3: Execute Binary

```bash
./build/src/SparkNotePad
```

---

## 4. Building on Fedora, RHEL & AlmaLinux

### Step 1: Install Build Dependencies via DNF

```bash
sudo dnf install -y \
    gcc-c++ cmake \
    qt6-qtbase-devel qt6-qt5compat-devel qt6-qttools-devel \
    mesa-libGL-devel libxkbcommon-devel fontconfig-devel freetype-devel \
    rpm-build dpkg-dev
```

### Step 2: Configure & Compile

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

---

## 5. Building on FreeBSD (13.x–15.x)

### Step 1: Install Dependencies via `pkg`

```bash
sudo pkg update
sudo pkg install -y \
    git cmake pkgconf \
    qt6 qt6-base qt6-5compat qt6-tools \
    python3 uchardet libxkbcommon libxcb fontconfig freetype2 desktop-file-utils
```

### Step 2: Configure & Compile

```bash
export CMAKE_PREFIX_PATH=/usr/local
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=/usr/local -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build build -j 4
```

---

## 6. Generating Installable `.deb` and `.rpm` Packages

SparkNotePad includes automated CPack packaging definitions:

```bash
# Build Debian package (.deb)
cmake --build build --target deb

# Build RedHat package (.rpm)
cmake --build build --target rpm
```

The compiled distribution packages will be created inside `build/`:

- `build/sparknotepad_1.6.0_amd64.deb`
- `build/sparknotepad-1.6.0-1.x86_64.rpm`

Install with automatic dependency resolution:

```bash
# Ubuntu / Debian
sudo apt install ./build/sparknotepad_1.6.0_amd64.deb

# Fedora / RHEL
sudo dnf install ./build/sparknotepad-1.6.0-1.x86_64.rpm
```
