# 📊 How to Start the NVMe-oF Web Dashboard

## 🚀 Three Ways to Start

### Method 1: Open HTML Directly (Fastest - No Setup)

**Windows:**
```powershell
cd C:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\dashboard
start index.html
```

**macOS/Linux:**
```bash
cd ~/Desktop/SAN_PROj/nvmeof_sim/dashboard
open index.html
# or
xdg-open index.html
```

✅ Dashboard opens immediately with sample data
- No installation needed
- No backend server required
- Fully functional visualization
- Perfect for quick preview

---

### Method 2: Run Python Backend Server (Recommended)

**Step 1: Double-click the launcher**
```
Navigate to: C:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\dashboard\

On Windows:
  → Double-click: run_server.bat

On macOS/Linux:
  → Double-click: run_server.ps1 (or run with: chmod +x run_server.ps1 && ./run_server.ps1)
```

**Step 2: Server Starts**
```
🚀 NVMe-oF Dashboard Server starting on http://localhost:5000
📊 Open browser to http://localhost:5000
📡 API endpoints available at http://localhost:5000/api/*
```

**Step 3: Open in Browser**
- Automatically opens OR
- Manual: `http://localhost:5000`

✅ Full-featured backend with API endpoints
- JSON/CSV export
- Real-time data updates
- Integration with C++ backend
- Data persistence

---

### Method 3: Manual Python Launch

**Windows PowerShell:**
```powershell
cd C:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\dashboard

# First time only - install dependencies:
pip install flask flask-cors

# Start server:
python app.py
```

**macOS/Linux Terminal:**
```bash
cd ~/Desktop/SAN_PROj/nvmeof_sim/dashboard

# First time only - install dependencies:
pip3 install flask flask-cors

# Start server:
python3 app.py
```

✅ Full control and visibility
- See all server logs
- Easy to debug
- Customizable port (set PORT environment variable)

---

## 📖 What to Expect

### Dashboard Features

#### 1. **Top Metrics Bar** (6 Cards)
```
📊 Cache Hit Rate       🔑 Token Validations   🌸 Bloom Filter
(0-100% progress bar)   (Total count)          (FP rate %)

📡 Network Traffic      ⏱️ Avg Latency         ⚙️ Server Ops
(MB display)            (microseconds)         (Total count)
```

#### 2. **Trend Charts** (2 Charts)
- Cache Hit Rate over time (line chart)
- Validation Latency over time (line chart)

#### 3. **Operations Charts** (2 Charts)
- Network Traffic (bar chart)
- File/Directory/Bloom Operations (multi-line chart)

#### 4. **Distribution Charts** (4 Charts)
- Cache Hits vs Misses (doughnut)
- Server Operations Distribution (pie)
- Bloom Filter Performance (bar)
- System Health Score (radar)

#### 5. **Bottom Info** (3 Cards)
- Metadata Status (files, directories, sizes)
- Performance Summary (operations, violations)
- Export Controls (JSON, CSV, Reset buttons)

---

## 🎮 Using the Dashboard

### Start Real-Time Monitoring
1. Click **▶ Start Monitoring** button (top right)
2. Data updates every 1 second
3. Charts refresh smoothly
4. Metrics accumulate over time

### Export Your Data
1. Click **📄 Export JSON** to download metrics
2. Click **📊 Export CSV** for spreadsheet format
3. Copy to clipboard from modal dialog

### Reset & Reload
1. Click **🔄 Reset Data** to clear all metrics
2. Click **📊 Load Sample** to repopulate with demo data
3. Click **🌙 Dark Mode** to toggle theme

### View Help
- Click **❓ Help** button for feature guide
- Check README.md for detailed documentation

---

## 🔄 Working with Real Metrics

### Connecting C++ Backend

#### Option A: Automatic via Python Server
The Flask server can automatically integrate with your C++ demo:

1. Ensure C++ demo is in: `build/nvmeof_dashboard.exe`
2. Click API button in dashboard
3. Backend starts C++ process
4. Real metrics stream to dashboard

#### Option B: Manual API Integration
From your C++ code:

```cpp
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// After collecting metrics:
json metrics = {
    {"cache", {{"hits", 24}, {"misses", 6}, {"hit_rate", 80}}},
    {"token", {{"validations", 30}, {"mismatches", 0}}},
    {"traffic_bytes", 7576},
    {"avg_validation_latency_us", 275.73}
};

// POST to server:
CURL* curl = curl_easy_init();
curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:5000/api/metrics/update");
curl_easy_setopt(curl, CURLOPT_POSTFIELDS, metrics.dump().c_str());
curl_perform(curl);
curl_cleanup(curl);
```

---

## 🔌 API Endpoints (When Backend Running)

### Get Current Metrics
```bash
curl http://localhost:5000/api/metrics
```

### Get Historical Data
```bash
curl http://localhost:5000/api/metrics/history
```

### Update Metrics from C++
```bash
curl -X POST http://localhost:5000/api/metrics/update \
  -H "Content-Type: application/json" \
  -d '{"cache":{"hits":24,"misses":6,"hit_rate":80}}'
```

### Export Formats
```bash
# JSON export
curl http://localhost:5000/api/export/json

# CSV export
curl http://localhost:5000/api/export/csv
```

### Health Check
```bash
curl http://localhost:5000/api/health
```

---

## ❌ Troubleshooting

### Dashboard Opens But Shows No Data
**Solution:**
1. Click "Load Sample" button
2. Click "Start Monitoring" button
3. Wait 2 seconds for first chart update

### "Address already in use" Error
**Solution:**
```powershell
# Option 1: Use different port
$env:PORT=5001; python app.py

# Option 2: Kill existing process
Get-Process python | Stop-Process -Force
```

### "Module not found: flask"
**Solution:**
```powershell
pip install flask flask-cors
```

### Port Already in Use
**Find and kill the process:**
```powershell
netstat -ano | findstr :5000
taskkill /PID <PID> /F
```

### Server Won't Start
**Check requirements:**
```powershell
python --version          # Should be 3.7+
pip list | grep flask     # Should show flask
pip install -r requirements.txt
```

---

## 📁 File Locations

```
Dashboard Directory:
C:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\dashboard\

Key Files:
├── index.html           ← Open this directly in browser
├── dashboard.js         ← Frontend logic (don't edit unless customizing)
├── style.css            ← Styling (light/dark themes)
├── app.py              ← Python backend (run with python app.py)
├── run_server.bat      ← Double-click to start (Windows)
├── run_server.ps1      ← Run with PowerShell (macOS/Linux)
├── requirements.txt    ← Python dependencies (pip install -r)
├── QUICKSTART.md       ← Quick reference guide
└── README.md           ← Full documentation
```

---

## 🎯 Quick Reference

| Task | Command |
|------|---------|
| Open directly | `start index.html` |
| Start backend | `python app.py` |
| Install deps | `pip install -r requirements.txt` |
| Check status | `curl http://localhost:5000/api/health` |
| Export JSON | Dashboard button or `curl .../export/json` |
| Export CSV | Dashboard button or `curl .../export/csv` |

---

## 📊 Dashboard Layout Breakdown

```
┌─────────────────────────────────────────────────────────┐
│  NVMe-oF Storage Simulation Dashboard                   │
│  ▶ Start Monitoring | Uptime: 0s | Refresh: 1000ms     │
└─────────────────────────────────────────────────────────┘

┌──────────────────┬──────────────────┬──────────────────┐
│ 📊 Cache Hit     │ 🔑 Token Vals    │ 🌸 Bloom Filter  │
│ 80% [████████]   │ 30 validations   │ 0% FP rate       │
├──────────────────┼──────────────────┼──────────────────┤
│ 📡 Network       │ ⏱️  Latency       │ ⚙️  Server Ops    │
│ 7.4 MB           │ 275.73 µs        │ 3 operations     │
└──────────────────┴──────────────────┴──────────────────┘

┌────────────────────────────────────────────────────────┐
│ Cache Hit Rate Trend       │  Validation Latency      │
│ [Line Chart]               │  [Line Chart]            │
└────────────────────────────────────────────────────────┘

┌────────────────────────────────────────────────────────┐
│ Network Traffic (KB)       │  File Operations/sec     │
│ [Bar Chart]                │  [Multi-line Chart]      │
└────────────────────────────────────────────────────────┘

┌──────────────────┬──────────────────┬──────────────────┐
│ Cache Hits/Miss  │ Server Ops Dist  │ Bloom Perf       │
│ [Doughnut]       │ [Pie Chart]      │ [Bar Chart]      │
├──────────────────┼──────────────────┼──────────────────┤
│ System Health    │                                    │
│ [Radar Chart]    │                                    │
└──────────────────┴────────────────────────────────────┘

┌──────────────────┬──────────────────┬──────────────────┐
│ Metadata Status  │ Performance Sum  │ Data Export      │
│ 15 files         │ 25 file reads    │ JSON/CSV/Reset   │
│ 3 directories    │ 5 dir reads      │ buttons          │
└──────────────────┴──────────────────┴──────────────────┘
```

---

## 🌐 Accessing Dashboard

### Local Access
- **Direct HTML**: File path or `file:///` URL
- **With Backend**: `http://localhost:5000`
- **Production**: `https://yourdomain.com`

### Network Access
```
If running on another machine:
http://[SERVER_IP]:5000

Example:
http://192.168.1.100:5000
```

---

## 🔐 Security Notes

- Default configuration is NOT secure
- For production, add:
  - HTTPS/SSL certificates
  - Authentication (login)
  - Rate limiting
  - Input validation
  - CORS restrictions

See README.md for security section

---

## 📞 Getting Help

1. **First Time?** → Read QUICKSTART.md
2. **Usage Questions?** → Check README.md
3. **Errors?** → See Troubleshooting section above
4. **API Help?** → Check API Endpoints section
5. **Browser Issues?** → Press F12 to open console

---

## ✅ Verification Checklist

- [ ] Dashboard files downloaded (7 files)
- [ ] Python installed (check with `python --version`)
- [ ] Flask installed (or will auto-install)
- [ ] Port 5000 available (or change PORT)
- [ ] HTML opens in browser
- [ ] Click "Start Monitoring" works
- [ ] Charts animate smoothly
- [ ] Export buttons work
- [ ] Dark mode toggles
- [ ] Ready to integrate with C++!

---

## 🎉 You're All Set!

```
OPTION 1: Fastest
  → Double-click index.html

OPTION 2: Recommended (with backend)
  → Double-click run_server.bat (Windows)
  → Then open http://localhost:5000 in browser

OPTION 3: Manual control
  → python app.py in terminal/PowerShell
  → Then open http://localhost:5000 in browser
```

Enjoy your beautiful dashboard! 📊✨
