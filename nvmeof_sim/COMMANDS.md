# 🔧 Complete Command Reference

All commands to build, run, test, and interact with the NVMe-oF Storage Simulation project.

---

## 📋 Table of Contents

1. [Build Commands](#build-commands)
2. [Run Executables](#run-executables)
3. [Test Commands](#test-commands)
4. [Clean Commands](#clean-commands)
5. [Development Commands](#development-commands)
6. [Platform-Specific Guides](#platform-specific-guides)
7. [Advanced Options](#advanced-options)

---

## 🔨 Build Commands

### Windows (PowerShell)

#### Option 1: Using build.bat script
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
.\build.bat
```

#### Option 2: Direct g++ compilation
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
mkdir -Force build | Out-Null
cd build
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\main.cpp -o nvmeof_simulation.exe
```

#### Option 3: Build all three executables separately

**Basic simulation:**
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\main.cpp -o nvmeof_simulation.exe
```

**Advanced scenarios:**
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\advanced_scenarios.cpp -o nvmeof_advanced.exe
```

**Unit tests:**
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\tests\test_main.cpp -o nvmeof_tests.exe
```

#### Option 4: CMake (if CMake installed)
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

### Linux / macOS

#### Option 1: Using build.sh script
```bash
cd ~/path/to/nvmeof_sim
chmod +x build.sh
./build.sh
```

#### Option 2: Direct g++ compilation
```bash
cd ~/path/to/nvmeof_sim
mkdir -p build
cd build
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/main.cpp -o nvmeof_simulation
```

#### Option 3: Build all three executables
```bash
cd ~/path/to/nvmeof_sim/build

# Basic simulation
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/main.cpp -o nvmeof_simulation

# Advanced scenarios
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/advanced_scenarios.cpp -o nvmeof_advanced

# Unit tests
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../tests/test_main.cpp -o nvmeof_tests
```

#### Option 4: CMake
```bash
cd ~/path/to/nvmeof_sim
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

---

## ▶️ Run Executables

### Windows (PowerShell)

#### Run basic simulation
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_simulation.exe
```

#### Run advanced scenarios
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_advanced.exe
```

#### Run unit tests
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_tests.exe
```

#### Run all tests in sequence
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
Write-Host "=== Running Basic Simulation ===" ; .\nvmeof_simulation.exe ; Write-Host "`n=== Running Advanced Scenarios ===" ; .\nvmeof_advanced.exe ; Write-Host "`n=== Running Unit Tests ===" ; .\nvmeof_tests.exe
```

---

### Linux / macOS

#### Run basic simulation
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_simulation
```

#### Run advanced scenarios
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_advanced
```

#### Run unit tests
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_tests
```

#### Run all tests in sequence
```bash
cd ~/path/to/nvmeof_sim/build
echo "=== Running Basic Simulation ===" && ./nvmeof_simulation && echo -e "\n=== Running Advanced Scenarios ===" && ./nvmeof_advanced && echo -e "\n=== Running Unit Tests ===" && ./nvmeof_tests
```

---

## 🧪 Test Commands

### Windows (PowerShell)

#### Run unit tests with output
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_tests.exe 2>&1 | Tee-Object test_results.txt
```

#### Run and filter for errors only
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_tests.exe 2>&1 | Where-Object { $_ -match "FAIL|error|Error" }
```

#### Run and capture full output
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
$output = & .\nvmeof_tests.exe 2>&1
$output | Out-File -FilePath test_output.log -Encoding UTF8
Write-Host "Test results saved to test_output.log"
```

#### Run advanced scenarios with output capture
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_advanced.exe 2>&1 | Tee-Object advanced_results.txt
```

---

### Linux / macOS

#### Run unit tests with output
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_tests | tee test_results.txt
```

#### Run and filter for errors only
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_tests 2>&1 | grep -i "fail\|error"
```

#### Run and capture full output
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_tests > test_output.log 2>&1
echo "Test results saved to test_output.log"
```

#### Run advanced scenarios with output capture
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_advanced | tee advanced_results.txt
```

---

## 🧹 Clean Commands

### Windows (PowerShell)

#### Remove build directory
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
Remove-Item -Path build -Recurse -Force
```

#### Remove only executables
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
Remove-Item -Path *.exe
```

#### Clean and rebuild
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
Remove-Item -Path build -Recurse -Force
mkdir build
cd build
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\main.cpp -o nvmeof_simulation.exe
```

---

### Linux / macOS

#### Remove build directory
```bash
cd ~/path/to/nvmeof_sim
rm -rf build
```

#### Remove only executables
```bash
cd ~/path/to/nvmeof_sim/build
rm -f nvmeof_simulation nvmeof_advanced nvmeof_tests
```

#### Clean and rebuild
```bash
cd ~/path/to/nvmeof_sim
rm -rf build
mkdir -p build
cd build
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/main.cpp -o nvmeof_simulation
```

---

## 👨‍💻 Development Commands

### Windows (PowerShell)

#### Edit a source file
```powershell
code c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\src\main.cpp
# or
notepad c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\src\main.cpp
```

#### View file contents
```powershell
Get-Content c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\src\main.cpp
```

#### List all header files
```powershell
Get-ChildItem c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\include -Filter *.h
```

#### List all source files
```powershell
Get-ChildItem c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\src -Filter *.cpp
```

#### Count lines of code
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
$cpp_lines = (Get-ChildItem -Recurse -Include *.cpp | Measure-Object -Line).Lines
$h_lines = (Get-ChildItem -Recurse -Include *.h | Measure-Object -Line).Lines
Write-Host "C++ files: $cpp_lines lines"
Write-Host "Header files: $h_lines lines"
Write-Host "Total: $($cpp_lines + $h_lines) lines"
```

#### Search for function/class definition
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim
Select-String -Path src/*.cpp -Pattern "class ClientNode"
# or
Select-String -Path include/*.h -Pattern "void validateFileToken"
```

---

### Linux / macOS

#### Edit a source file
```bash
code ~/path/to/nvmeof_sim/src/main.cpp
# or
nano ~/path/to/nvmeof_sim/src/main.cpp
```

#### View file contents
```bash
cat ~/path/to/nvmeof_sim/src/main.cpp
```

#### List all header files
```bash
ls -la ~/path/to/nvmeof_sim/include/*.h
```

#### List all source files
```bash
ls -la ~/path/to/nvmeof_sim/src/*.cpp
```

#### Count lines of code
```bash
cd ~/path/to/nvmeof_sim
echo "C++ files: $(find . -name '*.cpp' -exec wc -l {} + | tail -1 | awk '{print $1}') lines"
echo "Header files: $(find . -name '*.h' -exec wc -l {} + | tail -1 | awk '{print $1}') lines"
```

#### Search for function/class definition
```bash
cd ~/path/to/nvmeof_sim
grep -r "class ClientNode" src/
grep -r "void validateFileToken" include/
```

---

## 📋 Platform-Specific Guides

### Complete Windows Build & Run Sequence

```powershell
# Navigate to project
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim

# Clean (optional)
Remove-Item -Path build -Recurse -Force -ErrorAction SilentlyContinue

# Create build directory
mkdir -Force build | Out-Null

# Navigate to build
cd build

# Build all three executables
Write-Host "Building basic simulation..."
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\main.cpp -o nvmeof_simulation.exe

Write-Host "Building advanced scenarios..."
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\advanced_scenarios.cpp -o nvmeof_advanced.exe

Write-Host "Building unit tests..."
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\tests\test_main.cpp -o nvmeof_tests.exe

Write-Host "Build complete! Running tests..."

# Run all tests
Write-Host "`n===== BASIC SIMULATION =====" -ForegroundColor Green
.\nvmeof_simulation.exe

Write-Host "`n===== ADVANCED SCENARIOS =====" -ForegroundColor Green
.\nvmeof_advanced.exe

Write-Host "`n===== UNIT TESTS =====" -ForegroundColor Green
.\nvmeof_tests.exe

Write-Host "`nAll tests completed!" -ForegroundColor Green
```

### Complete Linux/macOS Build & Run Sequence

```bash
#!/bin/bash

# Navigate to project
cd ~/path/to/nvmeof_sim

# Clean (optional)
rm -rf build

# Create build directory
mkdir -p build
cd build

# Build all three executables
echo "Building basic simulation..."
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/main.cpp -o nvmeof_simulation

echo "Building advanced scenarios..."
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/advanced_scenarios.cpp -o nvmeof_advanced

echo "Building unit tests..."
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../tests/test_main.cpp -o nvmeof_tests

echo -e "\nBuild complete! Running tests...\n"

# Run all tests
echo -e "\033[32m===== BASIC SIMULATION =====\033[0m"
./nvmeof_simulation

echo -e "\n\033[32m===== ADVANCED SCENARIOS =====\033[0m"
./nvmeof_advanced

echo -e "\n\033[32m===== UNIT TESTS =====\033[0m"
./nvmeof_tests

echo -e "\n\033[32mAll tests completed!\033[0m"
```

---

## ⚙️ Advanced Options

### Build with Debug Symbols

#### Windows
```powershell
g++ -std=c++17 -g -O0 -Wall -Wextra -I..\include ..\src\validity_token.cpp ... -o nvmeof_simulation.exe
```

#### Linux/macOS
```bash
g++ -std=c++17 -g -O0 -Wall -Wextra -I../include ../src/validity_token.cpp ... -o nvmeof_simulation
```

### Build with Maximum Optimization

#### Windows
```powershell
g++ -std=c++17 -O3 -march=native -Wall -Wextra -I..\include ... -o nvmeof_simulation.exe
```

#### Linux/macOS
```bash
g++ -std=c++17 -O3 -march=native -Wall -Wextra -I../include ... -o nvmeof_simulation
```

### Build with Threading Support

#### Windows
```powershell
g++ -std=c++17 -O2 -pthread -Wall -Wextra -I..\include ... -o nvmeof_simulation.exe
```

#### Linux/macOS
```bash
g++ -std=c++17 -O2 -pthread -Wall -Wextra -I../include ... -o nvmeof_simulation
```

### Run with Output Redirection

#### Windows - Save to file
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
.\nvmeof_simulation.exe > output.txt 2>&1
```

#### Linux/macOS - Save to file
```bash
cd ~/path/to/nvmeof_sim/build
./nvmeof_simulation > output.txt 2>&1
```

### Compile Single File (for testing changes)

#### Windows - Compile just validity_token.cpp changes
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
g++ -std=c++17 -c -I..\include ..\src\validity_token.cpp -o validity_token.o
```

#### Linux/macOS
```bash
cd ~/path/to/nvmeof_sim/build
g++ -std=c++17 -c -I../include ../src/validity_token.cpp -o validity_token.o
```

### Run with Performance Profiling

#### Linux/macOS - Using gprof
```bash
cd ~/path/to/nvmeof_sim/build
g++ -std=c++17 -O2 -pg -I../include ../src/*.cpp ../tests/test_main.cpp -o nvmeof_tests
./nvmeof_tests
gprof nvmeof_tests gmon.out > profile_report.txt
```

---

## 🎯 Quick Reference

| Task | Command |
|------|---------|
| Build (Windows) | `.\build.bat` or `cd build && g++ ...` |
| Build (Linux/macOS) | `./build.sh` or `cd build && g++ ...` |
| Run basic | `.\nvmeof_simulation.exe` (Windows) or `./nvmeof_simulation` (Linux/macOS) |
| Run advanced | `.\nvmeof_advanced.exe` (Windows) or `./nvmeof_advanced` (Linux/macOS) |
| Run tests | `.\nvmeof_tests.exe` (Windows) or `./nvmeof_tests` (Linux/macOS) |
| Clean build | `Remove-Item build -Recurse` (Windows) or `rm -rf build` (Linux/macOS) |
| Edit code | `code src/main.cpp` or `nano src/main.cpp` |
| View help | See [QUICK_START.md](QUICK_START.md) |

---

## 📖 Related Documentation

- **[QUICK_START.md](QUICK_START.md)** - Build and usage guide
- **[README.md](README.md)** - Project overview
- **[ARCHITECTURE.md](ARCHITECTURE.md)** - System design
- **[API_REFERENCE.md](API_REFERENCE.md)** - Complete API documentation
- **[INDEX.md](INDEX.md)** - Project navigation index

---

**Last Updated:** December 3, 2025
**Status:** Complete & Ready to Use ✅
