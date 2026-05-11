# FileExplorer - Dependencies & Requirements

This document details all dependencies, system requirements, and installation instructions for the FileExplorer project.

---

## 📋 Table of Contents

1. [System Requirements](#system-requirements)
2. [C++ Dependencies](#c-dependencies)
3. [Python Dependencies](#python-dependencies)
4. [Platform-Specific Setup](#platform-specific-setup)
5. [Verification Steps](#verification-steps)
6. [Troubleshooting](#troubleshooting)

---

## 💻 System Requirements

### Minimum Requirements

| Component | Version | Notes |
|-----------|---------|-------|
| **OS** | Windows 7+ / macOS 10.13+ / Linux (any recent distro) | 64-bit preferred |
| **RAM** | 256 MB | For moderate directory searches |
| **Disk Space** | 500 MB | Build artifacts + dependencies |
| **CPU Cores** | 2 | Performance improves with more cores |
| **CMake** | 3.16 | Build configuration tool |
| **C++ Compiler** | C++17 | GCC 9+, Clang 10+, MSVC 2017+ |

### Recommended Specifications

| Component | Version | Benefits |
|-----------|---------|----------|
| **RAM** | 2 GB+ | Smooth GUI and large directory searches |
| **Disk Space** | 2 GB SSD | 3-5x faster I/O than HDD |
| **CPU Cores** | 8+ | Better parallelization and scalability |
| **CMake** | 3.25+ | Latest features and optimizations |
| **C++ Compiler** | C++20 | Modern features, GCC 11+, Clang 14+, MSVC 2019+ |
| **GPU** | Any with OpenGL 2.0+ | SFML GUI acceleration |

---

## 🔧 C++ Dependencies

### Core Dependencies

#### 1. **CMake** (Build System)
- **Minimum Version**: 3.16
- **Recommended Version**: 3.25+
- **Purpose**: Cross-platform build configuration
- **Download**: https://cmake.org/download/

**Verify Installation:**
```bash
cmake --version
```

---

#### 2. **C++ Compiler with C++20 Support**

##### GCC (Linux/MinGW on Windows)
- **Minimum**: GCC 9 (C++17 support)
- **Recommended**: GCC 11+ (C++20 support)
- **Download**: https://gcc.gnu.org/

**Installation by Platform:**

**Ubuntu/Debian:**
```bash
sudo apt-get install build-essential
sudo apt-get install g++ # Latest version
```

**Fedora/CentOS:**
```bash
sudo dnf groupinstall "Development Tools"
sudo dnf install gcc-c++
```

**Windows (MinGW):**
```powershell
# Via Chocolatey
choco install mingw

# Or download from: https://www.mingw-w64.org/
```

**Verify Installation:**
```bash
g++ --version
gcc --version
```

---

##### Clang (macOS/Linux)
- **Minimum**: Clang 10 (C++17 support)
- **Recommended**: Clang 14+ (C++20 support)
- **Download**: https://clang.llvm.org/

**Installation by Platform:**

**macOS (Xcode Command Line Tools):**
```bash
xcode-select --install
```

**Ubuntu/Debian:**
```bash
sudo apt-get install clang
```

**Fedora/CentOS:**
```bash
sudo dnf install clang
```

**Verify Installation:**
```bash
clang++ --version
```

---

##### MSVC (Windows)
- **Minimum**: Visual Studio 2017 (MSVC 14.1)
- **Recommended**: Visual Studio 2019+ (MSVC 14.2+)
- **Download**: https://visualstudio.microsoft.com/

**Installation:**
```powershell
# Install Visual Studio Build Tools or Community Edition
# Select "Desktop development with C++" workload during installation
```

**Verify Installation:**
```powershell
cl /?
```

---

#### 3. **SFML** (Graphics & Window Library)
- **Version**: 2.6 (or 2.5+)
- **Components Required**:
  - sfml-graphics
  - sfml-window
  - sfml-system
- **Purpose**: GUI rendering and window management
- **Download**: https://www.sfml-dev.org/download/sfml/2.6.0/

**Features Used:**
- `sf::RenderWindow` for main GUI window
- `sf::Text`, `sf::RectangleShape` for UI components
- `sf::Event` for input handling
- `sf::View` for camera/viewport management

**Installation Methods:**

**Windows (vcpkg - Recommended):**
```powershell
# Install vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# Install SFML
.\vcpkg install sfml:x64-windows

# Integrate with CMake
.\vcpkg integrate install
```

**Windows (Manual):**
1. Download SFML 2.6 binary from https://www.sfml-dev.org/download/sfml/2.6.0/
2. Extract to `C:\Libraries\SFML-2.6` (or preferred location)
3. Set `SFML_DIR` environment variable or use CMake flag:
   ```powershell
   cmake .. -DSFML_DIR=C:\Libraries\SFML-2.6\lib\cmake\SFML
   ```

**macOS (Homebrew):**
```bash
brew install sfml
```

**Ubuntu/Debian:**
```bash
sudo apt-get install libsfml-dev
```

**Fedora/CentOS:**
```bash
sudo dnf install SFML-devel
```

**Arch Linux:**
```bash
sudo pacman -S sfml
```

**Verify Installation:**
```bash
# Check CMake can find SFML
cmake .. && echo "SFML found"

# Or check manually
pkg-config --cflags --libs sfml-all
```

---

#### 4. **pthread/Threading Library**
- **Platform**: Automatic (built-in on all major platforms)
- **Purpose**: Multi-threading support
- **Windows**: Native Windows threading (via `Threads::Threads`)
- **Linux/macOS**: POSIX threads (`-lpthread`)

**Linux Prerequisites (if not installed):**
```bash
sudo apt-get install libpthread-stubs0-dev  # Ubuntu/Debian
sudo dnf install glibc-headers               # Fedora/CentOS
```

---

### Optional C++ Dependencies

#### Development Tools

**GDB (Debugging - Optional)**
```bash
# Ubuntu/Debian
sudo apt-get install gdb

# Windows (MinGW)
pacman -S mingw-w64-x86_64-gdb

# macOS
# Included with Xcode Command Line Tools
```

**Valgrind (Memory Profiling - Linux only)**
```bash
sudo apt-get install valgrind
```

**Perf (Performance Profiling - Linux only)**
```bash
sudo apt-get install linux-tools-generic
```

---

## 🐍 Python Dependencies

Python is **optional** and only required for benchmark visualization.

### Minimum Python Version
- **Python 3.7** (minimum for all dependencies)
- **Python 3.10+** (recommended)

### Installation

**Windows:**
```powershell
# Download from https://www.python.org/downloads/
# Or use Chocolatey
choco install python
```

**macOS:**
```bash
# Via Homebrew
brew install python@3.11

# Or download from https://www.python.org/downloads/
```

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install python3 python3-pip
```

**Linux (Fedora/CentOS):**
```bash
sudo dnf install python3 python3-pip
```

**Verify Installation:**
```bash
python3 --version
pip3 --version
```

---

### Python Package Dependencies

Create a `requirements-python.txt` file or install directly:

```
pandas>=1.0.0
matplotlib>=3.1.0
numpy>=1.18.0
```

#### Individual Packages

**pandas** (Data Analysis)
- **Version**: 1.0.0+
- **Purpose**: CSV file reading and manipulation
- **Installation**:
  ```bash
  pip install --upgrade pandas
  ```

**matplotlib** (Plotting & Visualization)
- **Version**: 3.1.0+
- **Purpose**: Generate benchmark charts (speedup vs efficiency plots)
- **Installation**:
  ```bash
  pip install --upgrade matplotlib
  ```
- **Optional Backend**: For headless systems, use non-interactive backends
  ```bash
  # In plot.py or before running
  import matplotlib
  matplotlib.use('Agg')  # Non-GUI backend
  ```

**NumPy** (Numerical Computing)
- **Version**: 1.18.0+
- **Purpose**: Array operations for analysis calculations
- **Installation**:
  ```bash
  pip install --upgrade numpy
  ```

### Install All Python Dependencies

**Method 1: Using requirements file**
```bash
pip install -r requirements-python.txt
```

**Method 2: Direct installation**
```bash
pip install pandas matplotlib numpy
```

**Verify Installation:**
```bash
python3 -c "import pandas; import matplotlib; import numpy; print('All packages installed!')"
```

---

## 🖥️ Platform-Specific Setup

### Windows (MSVC or MinGW)

#### Prerequisites Check
```powershell
# CMake
cmake --version

# MSVC (if installed)
cl /?

# Or MinGW (if installed)
g++ --version
```

#### Setup Steps

**Option A: Using vcpkg (Recommended for MSVC)**
```powershell
# 1. Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# 2. Bootstrap
.\bootstrap-vcpkg.bat

# 3. Install SFML
.\vcpkg install sfml:x64-windows

# 4. Integrate
.\vcpkg integrate install

# 5. Configure FileExplorer
cd ..\FileExplorer
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build . --config Release
```

**Option B: Manual Setup (MinGW)**
```powershell
# 1. Install MinGW via Chocolatey
choco install mingw cmake

# 2. Download SFML 2.6 from https://www.sfml-dev.org/download/sfml/2.6.0/
# 3. Extract to C:\Libraries\SFML-2.6

# 4. Configure and build
cd FileExplorer
mkdir build && cd build
cmake .. -DSFML_DIR="C:\Libraries\SFML-2.6\lib\cmake\SFML" -G "MinGW Makefiles"
cmake --build . --config Release
```

---

### macOS (Homebrew + Clang)

#### Prerequisites Check
```bash
# Xcode Command Line Tools
xcode-select -p

# Homebrew
brew --version

# CMake
cmake --version

# Clang
clang++ --version
```

#### Setup Steps
```bash
# 1. Install/Update Homebrew
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# 2. Install dependencies
brew install cmake sfml

# 3. Clone and build
git clone https://github.com/yourusername/FileExplorer.git
cd FileExplorer
mkdir build && cd build

# 4. Configure (CMake will auto-detect Clang and SFML)
cmake ..

# 5. Build
cmake --build . --config Release

# 6. Run
./file_explorer
```

---

### Linux (GCC + apt/dnf)

#### Ubuntu/Debian Setup
```bash
# 1. Update package manager
sudo apt-get update

# 2. Install build tools
sudo apt-get install -y \
    build-essential \
    cmake \
    g++ \
    git \
    libpthread-stubs0-dev

# 3. Install SFML
sudo apt-get install -y libsfml-dev

# 4. Clone and build
git clone https://github.com/yourusername/FileExplorer.git
cd FileExplorer
mkdir build && cd build
cmake ..
cmake --build . --config Release -j$(nproc)

# 5. Run
./file_explorer
```

#### Fedora/CentOS/RHEL Setup
```bash
# 1. Install build tools
sudo dnf groupinstall -y "Development Tools"
sudo dnf install -y cmake gcc-c+

# 2. Install SFML
sudo dnf install -y SFML-devel

# 3. Clone and build
git clone https://github.com/yourusername/FileExplorer.git
cd FileExplorer
mkdir build && cd build
cmake ..
cmake --build . --config Release -j$(nproc)

# 4. Run
./file_explorer
```

#### Arch Linux Setup
```bash
# 1. Install dependencies
sudo pacman -S base-devel cmake sfml

# 2. Clone and build
git clone https://github.com/yourusername/FileExplorer.git
cd FileExplorer
mkdir build && cd build
cmake ..
make -j$(nproc)

# 3. Run
./file_explorer
```

---

## ✅ Verification Steps

### 1. Check All Dependencies Are Installed

**CMake:**
```bash
cmake --version
# Expected output: cmake version 3.16 or higher
```

**C++ Compiler:**
```bash
g++ --version        # For GCC
# or
clang++ --version    # For Clang
# or
cl /?                # For MSVC (Windows)
```

**SFML:**
```bash
# Method 1: CMake
cd FileExplorer/build
cmake ..
# Look for "SFML version X.Y.Z found"

# Method 2: pkg-config (Linux/macOS)
pkg-config --cflags --libs sfml-all

# Method 3: Manual check
ls -la /usr/local/include/SFML  # Linux/macOS
ls -la "C:\Libraries\SFML-2.6"   # Windows
```

### 2. Build Test

```bash
cd FileExplorer
mkdir build && cd build
cmake ..
cmake --build . --config Release

# Verify executable created
ls -la file_explorer            # Linux/macOS
dir file_explorer.exe           # Windows
```

### 3. Runtime Test

```bash
# GUI Mode
./file_explorer

# Benchmark Mode
./file_explorer --benchmark .

# Python Visualization (if Python installed)
pip install -r requirements-python.txt
python3 benchmarks/plot.py
```

---

## 🔍 Compiler Version Verification

### Minimum Versions with C++20 Support

```bash
# Check GCC version (need 10+)
g++ --version

# Check Clang version (need 11+)
clang++ --version

# Windows - Check Visual Studio version
# Visual Studio 2019 (MSVC 14.2) is minimum for C++20
```

### Upgrading Compilers

**GCC (Linux):**
```bash
# Ubuntu/Debian
sudo apt-get install g++-11  # Install specific version
sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-11 100

# Fedora/CentOS
sudo dnf install gcc-toolset-11-gcc-c++
```

**Clang (Linux/macOS):**
```bash
# macOS
brew install llvm

# Ubuntu/Debian
sudo apt-get install clang-14

# Set as default
sudo update-alternatives --install /usr/bin/clang clang /usr/bin/clang-14 100
```

---

## 🐛 Troubleshooting

### "CMake not found"
**Solution:**
```bash
# Windows
choco install cmake

# macOS
brew install cmake

# Linux
sudo apt-get install cmake
```

### "SFML libraries not found"
**Solution:**
```bash
# Reinstall SFML
brew reinstall sfml          # macOS
sudo apt-get install libsfml-dev  # Linux

# Or manually set path
cmake .. -DSFML_DIR=/path/to/sfml/lib/cmake/SFML
```

### "C++20 not supported"
**Solution:**
- Upgrade compiler to: GCC 11+, Clang 13+, or MSVC 2019+
- Or explicitly specify C++17 in CMakeLists.txt: `set(CMAKE_CXX_STANDARD 17)`

### "Python import errors"
**Solution:**
```bash
pip install --upgrade pip
pip install pandas matplotlib numpy

# Or specific version
pip install pandas==1.2.0 matplotlib==3.3.0 numpy==1.19.0
```

### "DLL not found" (Windows)
**Solution:**
```powershell
# Copy SFML DLLs to executable directory
Copy-Item D:\Libraries\SFML-2.6\lib\*.dll C:\Users\user\CLionProjects\FileExplorer\build\
```

---

## 📜 License & Legal

All dependencies are used under their respective licenses:
- **SFML**: zlib/libpng license
- **CMake**: BSD 3-Clause license
- **Python**: PSF License
- **pandas**: BSD 3-Clause license
- **matplotlib**: PSF-compatible Matplotlib License
- **NumPy**: BSD License

See respective project repositories for full license text.

---

## 💡 Quick Reference

### Building

```bash
# Common build sequence
mkdir build && cd build
cmake ..
cmake --build . --config Release
./file_explorer
```

### Common CMake Flags

```bash
# Specify compiler
cmake .. -DCMAKE_CXX_COMPILER=/usr/bin/g++-11

# Enable debug
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Verbose make
cmake .. -DCMAKE_VERBOSE_MAKEFILE=ON

# Custom SFML path
cmake .. -DSFML_DIR=/custom/sfml/path

# Windows with vcpkg
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake
```

### Environment Setup

```bash
# Set C++ standard (GCC/Clang)
export CXXFLAGS=-std=c++20

# Add to PATH (if needed)
export PATH=/usr/local/bin:$PATH

# SFML library path (Linux)
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
```

---

**Last Updated**: 2026-05-11  
**Status**: Complete and verified  
**Maintained by**: FileExplorer Contributors

