# Admin Dashboard Guide

**Status:** ✅ Complete & Ready to Use
**Last Updated:** December 3, 2025

---

## 📊 Overview

The Admin Dashboard is a comprehensive monitoring and visualization system for the NVMe-oF storage simulation. It provides:

- **Real-time cache hit/miss metrics** with visual progress bars
- **Performance graphs** with ASCII art rendering
- **System summary** showing all key performance indicators
- **Metadata status** tracking files, directories, and storage
- **JSON export** for integration with external analytics tools

---

## 🎯 Core Components

### 1. MetricsAccumulator
Collects and tracks all system metrics:

```cpp
MetricsAccumulator metrics;

// Record metrics
metrics.recordCacheHit();
metrics.recordCacheMiss();
metrics.recordTokenValidation();
metrics.recordBloomFilterQuery();
metrics.recordValidationLatency(100);  // microseconds
metrics.recordTrafficBytes(1024);

// Query metrics
double hit_rate = metrics.getCacheHitRate();
int64_t hits = metrics.getCacheHits();
```

**Available Metrics:**
- Cache: hits, misses, hit rate %
- Tokens: validations, mismatches
- Bloom filters: queries, false positives, FP rate %
- Server: writes, deletes, WORM violations
- Latency: validation, network (avg in µs)
- Traffic: total bytes

### 2. PerformanceGraph
Creates visual graphs with time-series data:

```cpp
PerformanceGraph graph("Cache Hit Rate", 50);  // max 50 points

graph.addDataPoint(95.5, "round_1");
graph.addDataPoint(98.2, "round_2");
graph.addDataPoint(99.1, "round_3");

std::cout << graph.renderASCII();      // ASCII bar chart
std::cout << graph.getStatistics();    // Min/Max/Avg
```

**Graph Methods:**
- `addDataPoint()` - Add data with optional label
- `renderASCII()` - ASCII bar chart (10 rows, 50 cols)
- `renderTable()` - Markdown table
- `getStatistics()` - Min/Max/Avg summary
- `getAverage()` / `getMin()` / `getMax()` - Individual stats

### 3. AdminDashboard
Master dashboard combining everything:

```cpp
AdminDashboard dashboard;
dashboard.setMetricsAccumulator(&metrics);

// Setup graphs
dashboard.addPerformanceGraph("Cache Hit Rate (%)", 20);
dashboard.addPerformanceGraph("Validation Latency (µs)", 20);

// Record data points
dashboard.recordGraphDataPoint("Cache Hit Rate (%)", 95.5);
dashboard.recordGraphDataPoint("Validation Latency (µs)", 125.3);

// Render
std::cout << dashboard.renderDashboard();  // Full dashboard
std::cout << dashboard.renderCacheMetrics();
std::cout << dashboard.renderPerformanceGraphs();
std::cout << dashboard.renderSystemSummary();
std::cout << dashboard.renderMetadataStatus();

// Export
std::cout << dashboard.exportMetricsJSON();
```

---

## 📋 Complete Usage Example

### Basic Setup

```cpp
#include "dashboard.h"
#include "nvmeof_server.h"
#include "client_node.h"

int main() {
    // Create components
    AdminDashboard dashboard;
    MetricsAccumulator metrics;
    NVMeOFServer server;
    ClientNode client("Client-1", &server);
    
    // Connect metrics to dashboard
    dashboard.setMetricsAccumulator(&metrics);
    
    // Setup metadata tracking
    dashboard.setMetadataInfo(1000, 50, 12800);  // 1000 files, 50 dirs
    
    // Add performance graphs
    dashboard.addPerformanceGraph("Cache Hit Rate (%)", 50);
    dashboard.addPerformanceGraph("Latency (µs)", 50);
    dashboard.addPerformanceGraph("Traffic (KB)", 50);
    
    return 0;
}
```

### Recording Metrics During Operations

```cpp
// During file read operation
{
    metrics.recordFileRead();
    metrics.recordTokenValidation();
    
    if (cache_hit) {
        metrics.recordCacheHit();
    } else {
        metrics.recordCacheMiss();
        metrics.recordTrafficBytes(file_size);
    }
    
    metrics.recordValidationLatency(latency_us);
}

// Record graph data point
double current_hit_rate = metrics.getCacheHitRate();
dashboard.recordGraphDataPoint("Cache Hit Rate (%)", current_hit_rate);
```

### Displaying Dashboard

```cpp
// Show full dashboard
std::cout << dashboard.renderDashboard();

// Or show individual sections
std::cout << dashboard.renderCacheMetrics();
std::cout << dashboard.renderPerformanceGraphs();
std::cout << dashboard.renderSystemSummary();
std::cout << dashboard.renderMetadataStatus();

// Export as JSON
std::cout << dashboard.exportMetricsJSON();
```

---

## 🔨 Build & Run Dashboard Demo

### Windows (PowerShell)

```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build

# Build dashboard demo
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

# Run
.\nvmeof_dashboard.exe
```

### Linux/macOS

```bash
cd ~/path/to/nvmeof_sim/build

# Build dashboard demo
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

# Run
./nvmeof_dashboard
```

---

## 📊 Dashboard Output

The dashboard displays:

### 1. Cache Metrics Box
```
╔════════════════════════════════════════════════════════════════════════════════╗
║ 📊 CACHE METRICS                                                               ║
╠════════════════════════════════════════════════════════════════════════════════╣
║ Cache Hit Rate: [████████████████████░░░░░░░░░░░░░░░░░░░░░] 75.0%            ║
║   Hits: 150K | Misses: 50K                                                    ║
║   File Reads: 200K                                                             ║
║   Directory Reads: 25K                                                         ║
╚════════════════════════════════════════════════════════════════════════════════╝
```

### 2. System Summary Box
```
╔════════════════════════════════════════════════════════════════════════════════╗
║ ⚙️  SYSTEM SUMMARY                                                             ║
╠════════════════════════════════════════════════════════════════════════════════╣
║ Token Validations: 200K                                                        ║
║   Mismatches: 50                                                               ║
║ Bloom Filter Queries: 10K                                                      ║
║   False Positives: 2 (0.02%)                                                  ║
║ Server Operations:                                                             ║
║   Writes: 500 | Deletes: 100 | WORM Violations: 0                            ║
║ Network Traffic: 50 MB                                                         ║
║ Avg Validation Latency: 125.5 µs                                               ║
║ Avg Network Latency: 45.3 µs                                                   ║
╚════════════════════════════════════════════════════════════════════════════════╝
```

### 3. Metadata Status Box
```
╔════════════════════════════════════════════════════════════════════════════════╗
║ 📁 METADATA STATUS                                                             ║
╠════════════════════════════════════════════════════════════════════════════════╣
║ Total Files: 1K                                                                ║
║ Total Directories: 50                                                          ║
║ Metadata Size: 12.5 KB                                                         ║
║ Per-File Metadata: 12.5 bytes                                                  ║
╚════════════════════════════════════════════════════════════════════════════════╝
```

### 4. Performance Graphs
```
╔════════════════════════════════════════════════════════════════════════════════╗
║ 📈 PERFORMANCE GRAPHS                                                          ║
╠════════════════════════════════════════════════════════════════════════════════╣
║ Count: 20 | Min: 50.0 | Max: 99.5 | Avg: 85.3                               ║
║ 
║ 99.5                    ░░░░░██░
║ 87.3                ███████████████░
║ 75.0            ██████████████████░░
║ 62.8        ████████████░░░░░░░░░░░░
║ ─────────────────────────────────────
╚════════════════════════════════════════════════════════════════════════════════╝
```

---

## 🎯 Integration Examples

### Example 1: Monitor Main Simulation

```cpp
// In your simulation loop
AdminDashboard dashboard;
MetricsAccumulator metrics;
dashboard.setMetricsAccumulator(&metrics);

dashboard.addPerformanceGraph("Hit Rate (%)", 100);

for (int round = 0; round < ROUNDS; ++round) {
    // ... perform operations ...
    
    // Record metrics
    metrics.recordCacheHit();
    dashboard.recordGraphDataPoint("Hit Rate (%)", metrics.getCacheHitRate());
    
    // Every 10 rounds, show dashboard
    if (round % 10 == 0) {
        std::cout << dashboard.renderCacheMetrics();
    }
}

// Final dashboard
std::cout << dashboard.renderDashboard();
```

### Example 2: Performance Monitoring

```cpp
AdminDashboard dashboard;
MetricsAccumulator metrics;

// Setup multiple graphs
dashboard.addPerformanceGraph("Cache Hit %", 50);
dashboard.addPerformanceGraph("Latency (µs)", 50);
dashboard.addPerformanceGraph("Throughput (ops/s)", 50);

// Monitor over time
auto start_time = std::chrono::steady_clock::now();

while (true) {
    // ... perform operations ...
    
    // Record metrics
    dashboard.recordGraphDataPoint("Cache Hit %", metrics.getCacheHitRate());
    dashboard.recordGraphDataPoint("Latency (µs)", metrics.getAverageValidationLatency());
    
    auto elapsed = std::chrono::steady_clock::now() - start_time;
    if (std::chrono::duration_cast<std::chrono::seconds>(elapsed).count() >= 5) {
        std::cout << dashboard.renderPerformanceGraphs();
        start_time = std::chrono::steady_clock::now();
    }
}
```

### Example 3: Export for Analysis

```cpp
AdminDashboard dashboard;
MetricsAccumulator metrics;

// ... run simulation ...

// Export metrics
std::ofstream metrics_file("metrics.json");
metrics_file << dashboard.exportMetricsJSON();
metrics_file.close();

// Export individual graphs
std::ofstream graph_file("cache_hit_rate.json");
graph_file << dashboard.exportPerformanceGraphJSON("Cache Hit Rate (%)");
graph_file.close();
```

---

## 📈 Metrics Reference

### Cache Metrics
| Metric | Type | Description |
|--------|------|-------------|
| `getCacheHits()` | int64_t | Number of cache hits |
| `getCacheMisses()` | int64_t | Number of cache misses |
| `getCacheHitRate()` | double | Hit rate as percentage (0-100) |
| `getFileReads()` | int64_t | Total file read operations |
| `getDirectoryReads()` | int64_t | Total directory read operations |

### Token Metrics
| Metric | Type | Description |
|--------|------|-------------|
| `getTokenValidations()` | int64_t | Token validation checks performed |
| `getTokenMismatches()` | int64_t | Number of token mismatches detected |

### Bloom Filter Metrics
| Metric | Type | Description |
|--------|------|-------------|
| `getBloomFilterQueries()` | int64_t | Membership test queries |
| `getBloomFilterFalsePositives()` | int64_t | False positive results |
| `getBloomFilterFalsePositiveRate()` | double | FP rate as percentage |

### Server Metrics
| Metric | Type | Description |
|--------|------|-------------|
| `getServerWrites()` | int64_t | Write operations performed |
| `getServerDeletes()` | int64_t | Delete operations performed |
| `getWormViolations()` | int64_t | WORM protection violations |

### Latency Metrics
| Metric | Type | Description |
|--------|------|-------------|
| `getAverageValidationLatency()` | double | Average validation latency (µs) |
| `getAverageNetworkLatency()` | double | Average network latency (µs) |

### Traffic Metrics
| Metric | Type | Description |
|--------|------|-------------|
| `getTotalTrafficBytes()` | int64_t | Total network traffic in bytes |

---

## 🔧 Advanced Features

### Custom Rendering

```cpp
// Create custom dashboard rendering
std::string custom_dashboard = dashboard.renderCacheMetrics() + 
                               dashboard.renderSystemSummary();
std::cout << custom_dashboard;
```

### Progress Monitoring

```cpp
// Monitor individual components
std::cout << dashboard.renderMetadataStatus();
std::cout << "\n";
std::cout << dashboard.renderPerformanceGraphs();
```

### Real-time Updates

```cpp
// Update dashboard in real-time
while (simulation_running) {
    // Clear screen (platform-specific)
    system("clear");  // Linux/macOS
    // system("cls");  // Windows
    
    // Show updated dashboard
    std::cout << dashboard.renderDashboard();
    
    std::this_thread::sleep_for(std::chrono::seconds(1));
}
```

---

## 📄 File Locations

| File | Location | Purpose |
|------|----------|---------|
| `dashboard.h` | `include/` | Dashboard header |
| `dashboard.cpp` | `src/` | Dashboard implementation |
| `dashboard_demo.cpp` | `src/` | Complete example |

---

## 🚀 Next Steps

1. **Build the dashboard demo** - See build commands above
2. **Run nvmeof_dashboard.exe** - See full dashboard output
3. **Integrate into your simulation** - Use AdminDashboard in your code
4. **Monitor metrics** - Record operations and view results
5. **Export data** - Use JSON export for analysis

---

## 📝 Notes

- All graphs limited to max 50 data points (configurable)
- ASCII rendering uses Unicode box characters
- JSON export format is standard and tool-compatible
- Metrics accumulate during session (use `reset()` to clear)
- Progress bars update with each new metric

---

**For more information, see:**
- [README.md](README.md) - Project overview
- [QUICK_START.md](QUICK_START.md) - Getting started
- [API_REFERENCE.md](API_REFERENCE.md) - Complete API docs
- [COMMANDS.md](COMMANDS.md) - All build commands
