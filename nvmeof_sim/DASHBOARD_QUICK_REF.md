# 🎯 Admin Dashboard - Quick Reference

**Last Updated:** December 3, 2025

---

## ⚡ TL;DR - 30 Seconds

### Build Dashboard
```powershell
# Windows
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\*.cpp ..\src\dashboard.cpp ..\src\dashboard_demo.cpp -o nvmeof_dashboard.exe
.\nvmeof_dashboard.exe
```

### What You Get
- ✅ Real-time cache metrics with progress bars
- ✅ 4 performance graphs showing trends
- ✅ System summary (tokens, Bloom filters, server ops)
- ✅ Metadata status (files, directories, size)
- ✅ JSON export for analysis

---

## 📊 Three Main Classes

### MetricsAccumulator
**Records everything:**
```cpp
MetricsAccumulator m;
m.recordCacheHit();
m.recordTokenValidation();
m.recordBloomFilterQuery();
m.recordValidationLatency(100);
m.recordTrafficBytes(1024);
```

**Query anything:**
```cpp
double hit_rate = m.getCacheHitRate();
int64_t hits = m.getCacheHits();
double latency = m.getAverageValidationLatency();
std::cout << m.getMetricsSummary();
```

### PerformanceGraph
**Track over time:**
```cpp
PerformanceGraph g("Cache Hit Rate", 50);
g.addDataPoint(95.5, "round_1");
g.addDataPoint(98.2, "round_2");
std::cout << g.renderASCII();
```

### AdminDashboard
**Master coordinator:**
```cpp
AdminDashboard dashboard;
dashboard.setMetricsAccumulator(&metrics);
dashboard.addPerformanceGraph("Hit Rate (%)", 50);
dashboard.recordGraphDataPoint("Hit Rate (%)", 95.5);
std::cout << dashboard.renderDashboard();
```

---

## 🔧 Integration in 3 Steps

### Step 1: Create Objects
```cpp
AdminDashboard dashboard;
MetricsAccumulator metrics;
dashboard.setMetricsAccumulator(&metrics);
```

### Step 2: Setup Graphs
```cpp
dashboard.addPerformanceGraph("Cache Hit Rate (%)", 50);
dashboard.addPerformanceGraph("Validation Latency (µs)", 50);
```

### Step 3: Record & Display
```cpp
// During operations
metrics.recordCacheHit();
dashboard.recordGraphDataPoint("Cache Hit Rate (%)", metrics.getCacheHitRate());

// Display
std::cout << dashboard.renderDashboard();
```

---

## 📋 Available Metrics (Complete List)

| Category | Metric | Method |
|----------|--------|--------|
| **Cache** | Hits | `getCacheHits()` |
| | Misses | `getCacheMisses()` |
| | Hit Rate % | `getCacheHitRate()` |
| | File Reads | `getFileReads()` |
| | Directory Reads | `getDirectoryReads()` |
| **Tokens** | Validations | `getTokenValidations()` |
| | Mismatches | `getTokenMismatches()` |
| **Bloom** | Queries | `getBloomFilterQueries()` |
| | False Positives | `getBloomFilterFalsePositives()` |
| | FP Rate % | `getBloomFilterFalsePositiveRate()` |
| **Server** | Writes | `getServerWrites()` |
| | Deletes | `getServerDeletes()` |
| | WORM Violations | `getWormViolations()` |
| **Latency** | Validation (µs) | `getAverageValidationLatency()` |
| | Network (µs) | `getAverageNetworkLatency()` |
| **Traffic** | Total Bytes | `getTotalTrafficBytes()` |

---

## 🎨 Render Methods

```cpp
// Full dashboard with all sections
std::cout << dashboard.renderDashboard();

// Individual sections
std::cout << dashboard.renderCacheMetrics();       // Progress bar + stats
std::cout << dashboard.renderPerformanceGraphs(); // All graphs
std::cout << dashboard.renderSystemSummary();     // Key indicators
std::cout << dashboard.renderMetadataStatus();    // File/dir stats

// Export
std::cout << dashboard.exportMetricsJSON();
std::string graph_json = dashboard.exportPerformanceGraphJSON("Hit Rate");
```

---

## 📁 New Files Added

| File | Lines | Purpose |
|------|-------|---------|
| `include/dashboard.h` | 750 | Header definitions |
| `src/dashboard.cpp` | 650 | Implementation |
| `src/dashboard_demo.cpp` | 250 | Working example |
| `DASHBOARD.md` | 400 | Full documentation |
| `BUILD_DASHBOARD.md` | 150 | Build instructions |
| `DASHBOARD_IMPLEMENTATION.md` | 350 | Implementation summary |

---

## 🚀 Complete Build Commands

### Windows (One-liner)
```powershell
cd c:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\build ; g++ -std=c++17 -O2 -Wall -Wextra -I..\include ..\src\validity_token.cpp ..\src\directory_counter.cpp ..\src\bloom_filter.cpp ..\src\storage_metadata.cpp ..\src\communication.cpp ..\src\nvmeof_server.cpp ..\src\metrics.cpp ..\src\client_node.cpp ..\src\dashboard.cpp ..\src\dashboard_demo.cpp -o nvmeof_dashboard.exe ; .\nvmeof_dashboard.exe
```

### Linux/macOS
```bash
cd ~/path/to/nvmeof_sim/build
g++ -std=c++17 -O2 -Wall -Wextra -I../include ../src/validity_token.cpp ../src/directory_counter.cpp ../src/bloom_filter.cpp ../src/storage_metadata.cpp ../src/communication.cpp ../src/nvmeof_server.cpp ../src/metrics.cpp ../src/client_node.cpp ../src/dashboard.cpp ../src/dashboard_demo.cpp -o nvmeof_dashboard
./nvmeof_dashboard
```

---

## 📊 Example Output

```
+--------------------------------------------------------------------------------+
| 📊 CACHE METRICS                                                               |
+--------------------------------------------------------------------------------+
| Cache Hit Rate: [################################        ] 80.0%               |
|   Hits: 24 | Misses: 6                                                        |
|   File Reads: 25                                                               |
|   Directory Reads: 5                                                           |
+--------------------------------------------------------------------------------+

[4 performance graphs with min/max/avg stats...]

{
  "cache": {
    "hits": 24,
    "misses": 6,
    "hit_rate": 80.00
  },
  "token": {
    "validations": 30,
    "mismatches": 0
  },
  ...
}
```

---

## 💡 Common Use Cases

### Monitor Single Operation
```cpp
if (cache_hit) {
    metrics.recordCacheHit();
} else {
    metrics.recordCacheMiss();
}
```

### Track Over Multiple Rounds
```cpp
for (int round = 0; round < 10; ++round) {
    // ... perform operations ...
    dashboard.recordGraphDataPoint("Hit Rate", 
                                  metrics.getCacheHitRate());
}
```

### Export Results
```cpp
std::ofstream file("results.json");
file << dashboard.exportMetricsJSON();
```

### Display Specific Section
```cpp
std::cout << dashboard.renderCacheMetrics();
std::cout << dashboard.renderSystemSummary();
```

---

## ✅ Checklist

- [ ] Build dashboard executable
- [ ] Run `nvmeof_dashboard.exe`
- [ ] See 5 rounds of simulation
- [ ] View cache metrics progress (66% → 80%)
- [ ] Review performance graphs
- [ ] Check JSON export
- [ ] Review final summary

---

## 📚 Full Documentation

- **[DASHBOARD.md](DASHBOARD.md)** - Complete usage guide (400 lines)
- **[DASHBOARD_IMPLEMENTATION.md](DASHBOARD_IMPLEMENTATION.md)** - Implementation details (350 lines)
- **[BUILD_DASHBOARD.md](BUILD_DASHBOARD.md)** - Build commands (150 lines)

---

## 🎯 Next Actions

1. **Quick Test:** Build and run the demo
2. **Understand:** Read DASHBOARD.md
3. **Integrate:** Add to your simulations
4. **Customize:** Adjust graphs and metrics as needed

---

**Ready to go!** 🚀
