# FileExplorer - High-Performance Parallel File Search Application

<div align="center">

[![C++](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=c%2B%2B)](https://cppreference.com/)
[![CMake](https://img.shields.io/badge/CMake-3.16+-064F8C?style=for-the-badge&logo=cmake)](https://cmake.org/)
[![SFML](https://img.shields.io/badge/SFML-2.6-green?style=for-the-badge)](https://www.sfml-dev.org/)
[![License](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey?style=for-the-badge)](.)

A lightning-fast parallel file search engine with real-time SFML GUI, featuring work-stealing thread pool architecture for optimal performance on multi-core systems.

[Features](#-features) • [Quick Start](#-quick-start) • [Installation](#-installation) • [Usage](#-usage) • [Architecture](#-architecture) • [Contributing](#contributing)

</div>

---

## ⚡ Features

### 🔍 **Intelligent Search Engine**
- **Parallel file search** with work-stealing thread pool algorithm
- **Dual search modes**: Filename pattern matching + content-based regex search
- **Smart binary detection**: Automatic skip of binary files via null-byte scanning
- **Large file handling**: Configurable file size limits (default: 10MB skip)
- **Regex support**: Full PCRE-like regex pattern matching
- **UTF-8 & ASCII support**: Multi-encoding file handling

### 🎨 **Real-Time GUI** (SFML 2.6)
- **Interactive file browser**: Directory tree navigation panel
- **Live results display**: Virtualized scrolling with 44px rows for smooth rendering
- **Thread status visualization**: Real-time thread activity indicators
- **Performance metrics**: Animated bars showing speedup and efficiency curves
- **Responsive UI**: Non-blocking search with cancel capability

### 📊 **Professional Benchmark Mode**
- **Performance analysis**: Sequential vs parallel execution comparison
- **Amdahl's Law modeling**: Predict scalability across serial fraction estimates
- **CSV exports**: Raw benchmark data for external analysis
- **Python visualization**: Included matplotlib-based chart generation
- **Statistical summaries**: Efficiency metrics and deviation analysis

### ⚙️ **Production-Ready Architecture**
- **C++20 features**: Modern language constructs for safer, cleaner code
- **Cross-platform**: Windows (MSVC/MinGW), Linux (GCC/Clang), macOS (Clang)
- **Thread safety**: Lock-free synchronization where possible, mutex-protected critical sections
- **Error handling**: Robust filesystem exception handling and graceful degradation

---

## 🚀 Quick Start

### Prerequisites
- **Windows**: Visual Studio, MinGW, or GCC 10+
- **macOS**: Xcode Command Line Tools + Homebrew
- **Linux**: GCC 10+ / Clang 11+
- **CMake**: 3.16 or later

### 5-Minute Setup

```bash
# Clone the repository
git clone https://github.com/abuba-akar0/FileExplorer.git
cd FileExplorer

# Create build directory and configure
mkdir build && cd build
cmake ..

# Build (Release mode recommended for performance)
cmake --build . --config Release

# Run the application
./file_explorer          # Linux/macOS
# or
file_explorer.exe        # Windows
```

---

## 📋 System Requirements

| Component | Minimum | Recommended |
|-----------|---------|-------------|
| **C++ Standard** | C++17 | C++20 |
| **CMake** | 3.16 | 3.25+ |
| **Compiler** | GCC 9, Clang 10, MSVC 2017 | GCC 11+, Clang 14+, MSVC 2019+ |
| **SFML** | 2.5 | 2.6+ |
| **RAM** | 256MB | 2GB+ |
| **CPU Cores** | 2 | 8+ |
| **Python** (optional) | 3.7 | 3.10+ |

---

## 💾 Installation

### Windows

#### Option A: Using vcpkg (Recommended)
```powershell
# Install vcpkg if not already present
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# Install SFML
.\vcpkg install sfml:x64-windows

# Integrate with your environment
.\vcpkg integrate install

# Configure FileExplorer
cd ..\FileExplorer
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:\path\to\vcpkg\scripts\buildsystems\vcpkg.cmake
cmake --build . --config Release
```

#### Option B: Manual SFML Setup
```powershell
# Download SFML 2.6 from https://www.sfml-dev.org/download/sfml/2.6.0/
# Extract to a known location (e.g., C:\Libraries\SFML-2.6)

cd FileExplorer
mkdir build && cd build
cmake .. -DSFML_DIR=C:\Libraries\SFML-2.6\lib\cmake\SFML
cmake --build . --config Release
```

#### Option C: Using Chocolatey
```powershell
choco install cmake mingw
# Then either use vcpkg or manual SFML setup (see above)
```

### macOS

```bash
# Install dependencies via Homebrew
brew install cmake sfml

# Build
cd FileExplorer
mkdir build && cd build
cmake ..
cmake --build . --config Release

# Verify SFML location if CMake fails
cmake .. -DSFML_DIR=$(brew --prefix sfml)/lib/cmake/SFML
```

### Linux (Ubuntu/Debian)

```bash
# Update package manager and install dependencies
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    libsfml-dev \
    git \
    libpthread-stubs0-dev

# Clone and build
git clone https://github.com/abuba-akar0/FileExplorer.git
cd FileExplorer
mkdir build && cd build
cmake ..
cmake --build . --config Release -j$(nproc)
```

### Linux (Fedora/CentOS/RHEL)

```bash
# Install dependencies
sudo dnf install -y \
    gcc-c++ \
    cmake \
    SFML-devel \
    git

# Build
cd FileExplorer
mkdir build && cd build
cmake ..
cmake --build . --config Release -j$(nproc)
```

### Linux (Arch)

```bash
# Install from AUR or official repo
sudo pacman -S sfml cmake base-devel

# Build
cd FileExplorer
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## 📖 Usage

### GUI Mode (Default)

Launch the application:
```bash
./file_explorer          # Linux/macOS
file_explorer.exe        # Windows
```

**User Interface Guide:**

| Element | Function |
|---------|----------|
| **Search Bar (Top)** | Enter search query; select Name or Content mode |
| **Thread Control** | Adjust thread count with ± buttons (1 to system max) |
| **Directory Panel (Left)** | Browse filesystem structure; initiate searches |
| **Results Panel (Center)** | Scrollable list of matching files with previews |
| **Thread Status (Right)** | Real-time worker thread activity indicators |
| **Performance Panel (Bottom)** | Live speedup and efficiency metrics |

**Keyboard Shortcuts:**
- `Enter`: Start search
- `Escape`: Cancel search
- `Ctrl+C`: Quit (with active background threads cleanup)
- `Mouse Wheel`: Scroll results

---

### Benchmark Mode

Run comprehensive performance analysis:

```bash
# Benchmark home directory with all available threads
./file_explorer --benchmark

# Benchmark specific directory
./file_explorer --benchmark /usr/src

# Output locations:
# - Console: Formatted results table
# - File: benchmarks/results.csv
```

**Output Example:**
```
Benchmark Results - Directory: /usr/src
================================================
Threads │  Time (ms)  │ Speedup │ Efficiency
--------|-------------|---------|----------
   1    │   5432      │  1.00x  │  100%
   2    │   2945      │  1.84x  │   92%
   4    │   1587      │  3.42x  │   86%
   8    │   1145      │  4.74x  │   59%
```

---

### Visualization & Analysis (Python)

Generate performance charts and statistical analysis:

```bash
# Install Python dependencies
pip install -r requirements-python.txt

# Generate benchmark visualization
python3 benchmarks/plot.py

# Output:
# - Chart saved to: benchmarks/speedup_chart.png
# - Analysis summary printed to console
```

## 🏗️ Project Structure

```
FileExplorer/
├── CMakeLists.txt                           # Build configuration (C++20, SFML linking)
├── README.md                                # This file
├── REQUIREMENTS.md                          # Dependencies documentation
├── include/
│   ├── FileSearchEngine.hpp                 # Search algorithm implementation
│   ├── TaskDispatcher.hpp                   # Parallel task coordination
│   ├── ThreadPool.hpp                       # Work-stealing thread pool (32+ cores support)
│   ├── WorkQueue.hpp                        # Lock-free task queue template
│   ├── ResultAggregator.hpp                 # Thread-safe result collection with deduplication
│   └── GUIManager.hpp                       # SFML GUI component management
├── src/
│   ├── main.cpp                             # Entry point with CLI argument parsing
│   ├── FileSearchEngine.cpp                 # Recursive traversal + binary detection
│   ├── TaskDispatcher.cpp                   # Task scheduling algorithm
│   ├── ThreadPool.cpp                       # Worker thread management
│   ├── ResultAggregator.cpp                 # Thread-safe result storage
│   └── GUIManager.cpp                       # SFML rendering (370+ lines)
├── lib/
│   ├── sfml-graphics-2.dll
│   ├── sfml-window-2.dll
│   └── sfml-system-2.dll
└── benchmarks/
    ├── plot.py                              # Matplotlib visualization script
    └── results.csv                          # Generated benchmark data (CSV format)
```

---

## 🎯 Architecture

### Work-Stealing Thread Pool

Our implementation uses a **work-stealing scheduler** pattern:

1. **Thread Creation**: Spawns N worker threads (N = std::thread::hardware_concurrency)
2. **Task Queues**: Each thread maintains its own lock-free queue
3. **Work Stealing**: Idle threads steal tasks from busy threads' queues
4. **Scalability**: Efficiently scales from 2 to 32+ cores

```
        ┌─────────────┐
        │ Main Thread │
        └──────┬──────┘
               │
   ┌──────┬────┴────┬────────┐
   │       │        │        │
┌──▼──┐ ┌─▼──┐  ┌──▼──┐  ┌──▼──┐
│ W1  │ │ W2 │  │ W3  │  │ W4  │  (Worker Threads)
│ Q1  │ │ Q2 │  │ Q3  │  │ Q4  │  (Work Queues)
└─────┘ └────┘  └─────┘  └─────┘
   ▲       ▲       ▲       ▲
   └───────┴───────┴───────┘
   Work-Stealing (when idle)
```

### File Search Pipeline

1. **Task Distribution**: Main thread dispatches directory search tasks
2. **Parallel Traversal**: Workers recursively scan directories independently
3. **Binary Detection**: Quick null-byte check (first 512 bytes) to skip binaries
4. **Content Search**: Line-by-line regex matching for matching files
5. **Result Aggregation**: Thread-safe deduplication and collection

### GUI Event Loop

- **Non-blocking Search**: Background thread pool + main SFML render thread
- **Event Handling**: Real-time thread status updates (100ms refresh)
- **Virtualization**: Renders only visible result rows (~44px each)
- **Smooth Animations**: Performance metrics with easing curves

## 📊 Performance Characteristics

### Typical Speedup (4-core system, searching /usr/src)

```
Threads │ Runtime (ms) │ Speedup │ Efficiency
--------|--------------|---------|----------
   1    │   5432       │  1.00x  │  100%
   2    │   2945       │  1.84x  │   92%
   4    │   1587       │  3.42x  │   86%
   8    │   1145       │  4.74x  │   59%
```

### Scalability Factors

**Bottlenecks** (in order of impact):
1. **I/O bound**: Filesystem metadata operations dominate with large directory trees
2. **Regex compilation**: Amortized across threads but still serialized in part
3. **Cache contention**: Lock-free queues reduce but don't eliminate synchronization overhead

**Optimization Opportunities**:
- Use SSD for filesystem operations (3-5x faster than HDD)
- Precompile regex patterns when possible
- Tune thread count to (CPU cores - 1) to reserve one for OS tasks

## 🐛 Troubleshooting

### CMake: "FindSFML.cmake" not found

**Windows:**
```powershell
# Explicitly set SFML path
cmake .. -DSFML_DIR=C:\path\to\SFML\lib\cmake\SFML
```

**macOS/Linux:**
```bash
# Verify SFML is installed
cmake .. -DSFML_DIR=$(pkg-config --variable=libdir sfml)/cmake/SFML
```

### SFML DLLs not found at runtime

**Windows:**
Ensure DLLs are copied to executable directory:
```powershell
copy D:\Libraries\SFML-2.6.1-mingw\lib\*.dll .\build\
```

### Compiler error: "C++20 features not supported"

**Solution**: Verify compiler version supports C++20
```bash
# Check GCC version
g++ --version

# Check Clang version
clang++ --version

# Force compiler selection
cmake .. -DCMAKE_CXX_COMPILER=g++
```

### "No module named 'pandas'" (Python visualization)

```bash
# Install Python dependencies
pip install --upgrade pip
pip install -r requirements-python.txt
```

### Application crashes on startup (GUI issues)

**Possible causes**:
1. OpenGL/video driver issues
2. Display not properly configured
3. Invalid SFML setup

**Debugging**:
```bash
# Build with debug symbols
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .

# Run with verbose output
gdb ./file_explorer
(gdb) run --benchmark /tmp
(gdb) backtrace
```

### Search hangs or takes very long

1. **Too many files**: Try searching in a smaller directory
2. **Slow storage**: Use `-t 1` flag to check single-threaded performance
3. **Large binary files**: Ensure binary detection is working
4. **Regex complexity**: Simplify pattern (complex regex can be CPU-intensive)

## 🔧 Development & Contributing

### Building from Source (Development)

```bash
# Clone with submodules
git clone --recursive https://github.com/abuba-akar0/FileExplorer.git
cd FileExplorer

# Build with debug symbols and verbose output
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_VERBOSE_MAKEFILE=ON
make VERBOSE=1
```

### Adding New Features

**To add search options:**
1. Extend `SearchTask` struct in `FileSearchEngine.hpp`
2. Implement logic in `FileSearchEngine.cpp::run()`
3. Update `GUIManager.cpp` for UI control

**To add GUI elements:**
1. Define rendering code in `GUIManager.cpp`
2. Update event handling in `main.cpp`
3. Test with mock data before integrating search results

**To optimize performance:**
1. Profile with `perf` (Linux) or Instruments (macOS)
2. Check `WorkQueue.hpp` for synchronization bottlenecks
3. Run benchmark mode before/after changes

### Code Style

- **Naming**: `camelCase` for variables/methods, `UPPER_CASE` for constants
- **Formatting**: K&R with 4-space indentation
- **Comments**: Explain *why*, not *what* (code should be self-explanatory)
- **Standards**: C++20 features preferred (std::span, concepts, modules where applicable)

### Testing

```bash
# Run comprehensive benchmark on multiple directories
./file_explorer --benchmark /usr/src
./file_explorer --benchmark /home
./file_explorer --benchmark .

# GUI functional testing (manual)
./file_explorer
# - Test various search patterns
# - Verify thread count adjustment
# - Cancel mid-search
# - Check result scrolling
```

## 📦 Dependencies

See [REQUIREMENTS.md](REQUIREMENTS.md) for complete dependency list with versions and platform-specific installation instructions.

**Quick summary:**
- **Core**: C++20, CMake 3.16+, SFML 2.6
- **Build Tools**: GCC 10+ / Clang 11+ (Linux/macOS) or MSVC 2019+ (Windows)
- **Optional**: Python 3.7+ for benchmark visualization

---

## 📄 License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

**Summary**: Free for personal and commercial use with attribution.

---

## 🔗 References & Resources

### Official Documentation
- [SFML Documentation](https://www.sfml-dev.org/documentation/2.6/)
- [C++20 Standard Library](https://en.cppreference.com/w/cpp/20)
- [CMake Official Docs](https://cmake.org/cmake/help/latest/)

### Academic References
- [Amdahl's Law](https://en.wikipedia.org/wiki/Amdahl%27s_law) - Parallel speedup modeling
- [Work-Stealing Schedulers](https://en.wikipedia.org/wiki/Work_stealing) - Thread pool design pattern
- [Lock-Free Programming](https://www.1024cores.net/) - Advanced synchronization techniques

### Related Tools
- [ripgrep](https://github.com/BurntSushi/ripgrep) - Fast parallel grep
- [The Silver Searcher](https://github.com/ggreer/the_silver_searcher) - Alternative implementation
- [fd](https://github.com/sharkdp/fd) - Fast find alternative

---

## 💬 Support & Community

### Getting Help
1. Check [Troubleshooting](#-troubleshooting) section first
2. Verify dependencies with CMake verbose output: `cmake .. -DCMAKE_VERBOSE_MAKEFILE=ON`
3. Search existing [GitHub Issues](https://github.com/yourusername/FileExplorer/issues)
4. Create new issue with:
   - OS and version
   - Compiler version (`gcc --version`, `clang --version`, or `cl /?`)
   - CMake version (`cmake --version`)
   - Error logs (attach `build/CMakeOutput.log`)

### Contributing
We welcome contributions! Please:
1. Fork the repository
2. Create a feature branch: `git checkout -b feature/your-feature`
3. Commit with clear messages: `git commit -m "Add feature: ..."`
4. Push and create a Pull Request
5. Ensure all tests pass and code follows style guidelines

---

<div align="center">

**[↑ Back to Top](#fileexplorer---high-performance-parallel-file-search-application)**

Built with ❤️ using C++20 | SFML 2.6 | Modern CMake | Work-Stealing Architecture

© 2024-2026 FileExplorer Contributors

</div>
