# NVMe-oF Dashboard Build Commands

## 🎯 Quick Build - Dashboard Demo

### Windows (PowerShell)
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build

g++ -std=c++17 -O2 -Wall -Wextra -I..\include `
    ..\src\validity_token.cpp `
    ..\src\directory_counter.cpp `
    ..\src\bloom_filter.cpp `
    ..\src\storage_metadata.cpp `
    ..\src\communication.cpp `
    ..\src\nvmeof_server.cpp `
    ..\src\metrics.cpp `
    ..\src\client_node.cpp `
    ..\src\dashboard.cpp `
    ..\src\dashboard_demo.cpp `
    -o nvmeof_dashboard.exe

.\nvmeof_dashboard.exe
```

### Linux/macOS
```bash
cd ~/path/to/nvmeof_sim/build

g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/communication.cpp \
    ../src/nvmeof_server.cpp \
    ../src/metrics.cpp \
    ../src/client_node.cpp \
    ../src/dashboard.cpp \
    ../src/dashboard_demo.cpp \
    -o nvmeof_dashboard

./nvmeof_dashboard
```

---

## 📦 Build All Executables (including Dashboard)

### Windows
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build

# Basic simulation
g++ -std=c++17 -O2 -Wall -Wextra -I..\include `
    ..\src\validity_token.cpp `
    ..\src\directory_counter.cpp `
    ..\src\bloom_filter.cpp `
    ..\src\storage_metadata.cpp `
    ..\src\communication.cpp `
    ..\src\nvmeof_server.cpp `
    ..\src\metrics.cpp `
    ..\src\client_node.cpp `
    ..\src\main.cpp `
    -o nvmeof_simulation.exe

# Advanced scenarios
g++ -std=c++17 -O2 -Wall -Wextra -I..\include `
    ..\src\validity_token.cpp `
    ..\src\directory_counter.cpp `
    ..\src\bloom_filter.cpp `
    ..\src\storage_metadata.cpp `
    ..\src\communication.cpp `
    ..\src\nvmeof_server.cpp `
    ..\src\metrics.cpp `
    ..\src\client_node.cpp `
    ..\src\advanced_scenarios.cpp `
    -o nvmeof_advanced.exe

# Unit tests
g++ -std=c++17 -O2 -Wall -Wextra -I..\include `
    ..\src\validity_token.cpp `
    ..\src\directory_counter.cpp `
    ..\src\bloom_filter.cpp `
    ..\src\storage_metadata.cpp `
    ..\src\communication.cpp `
    ..\src\nvmeof_server.cpp `
    ..\src\metrics.cpp `
    ..\src\client_node.cpp `
    ..\tests\test_main.cpp `
    -o nvmeof_tests.exe

# Dashboard
g++ -std=c++17 -O2 -Wall -Wextra -I..\include `
    ..\src\validity_token.cpp `
    ..\src\directory_counter.cpp `
    ..\src\bloom_filter.cpp `
    ..\src\storage_metadata.cpp `
    ..\src\communication.cpp `
    ..\src\nvmeof_server.cpp `
    ..\src\metrics.cpp `
    ..\src\client_node.cpp `
    ..\src\dashboard.cpp `
    ..\src\dashboard_demo.cpp `
    -o nvmeof_dashboard.exe

Write-Host "All executables built successfully!"
```

### Linux/macOS
```bash
cd ~/path/to/nvmeof_sim/build

# Basic simulation
g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/communication.cpp \
    ../src/nvmeof_server.cpp \
    ../src/metrics.cpp \
    ../src/client_node.cpp \
    ../src/main.cpp \
    -o nvmeof_simulation

# Advanced scenarios
g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/communication.cpp \
    ../src/nvmeof_server.cpp \
    ../src/metrics.cpp \
    ../src/client_node.cpp \
    ../src/advanced_scenarios.cpp \
    -o nvmeof_advanced

# Unit tests
g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/communication.cpp \
    ../src/nvmeof_server.cpp \
    ../src/metrics.cpp \
    ../src/client_node.cpp \
    ../tests/test_main.cpp \
    -o nvmeof_tests

# Dashboard
g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/communication.cpp \
    ../src/nvmeof_server.cpp \
    ../src/metrics.cpp \
    ../src/client_node.cpp \
    ../src/dashboard.cpp \
    ../src/dashboard_demo.cpp \
    -o nvmeof_dashboard

echo "All executables built successfully!"
```

---

## 🚀 Run Commands

### Windows
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build

# Dashboard demo
.\nvmeof_dashboard.exe

# All tests
.\nvmeof_simulation.exe
.\nvmeof_advanced.exe
.\nvmeof_tests.exe
.\nvmeof_dashboard.exe
```

### Linux/macOS
```bash
cd ~/path/to/nvmeof_sim/build

# Dashboard demo
./nvmeof_dashboard

# All tests
./nvmeof_simulation
./nvmeof_advanced
./nvmeof_tests
./nvmeof_dashboard
```

---

## 📊 Expected Dashboard Output

```
╔════════════════════════════════════════════════════════════════════════════════╗
║          🎯 NVMe-oF STORAGE SIMULATION - ADMIN DASHBOARD                      ║
╚════════════════════════════════════════════════════════════════════════════════╝

╔════════════════════════════════════════════════════════════════════════════════╗
║ 📊 CACHE METRICS                                                               ║
╠════════════════════════════════════════════════════════════════════════════════╣
║ Cache Hit Rate: [████████████████████░░░░░░░░░░░░░░░░░░░░░] 75.0%            ║
║   Hits: 75 | Misses: 25                                                       ║
║   File Reads: 100                                                              ║
║   Directory Reads: 15                                                          ║
╚════════════════════════════════════════════════════════════════════════════════╝

[Additional dashboard sections...]
```

---

## 📚 Related Documentation

- [DASHBOARD.md](DASHBOARD.md) - Complete dashboard guide
- [QUICK_START.md](QUICK_START.md) - Quick start guide
- [API_REFERENCE.md](API_REFERENCE.md) - API documentation
- [COMMANDS.md](COMMANDS.md) - All project commands
