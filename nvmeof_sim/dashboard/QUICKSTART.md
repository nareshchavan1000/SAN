# 🚀 Quick Start Guide - NVMe-oF Web Dashboard

## Option A: Fastest (5 seconds) - Open HTML Directly

### Windows
```powershell
cd C:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\dashboard
.\index.html
# Or
start index.html
```

### macOS/Linux
```bash
cd ~/Desktop/SAN_PROj/nvmeof_sim/dashboard
open index.html
# Or
xdg-open index.html
```

**Result:** Dashboard opens in browser with sample data

---

## Option B: Recommended (30 seconds) - With Python Backend

### Step 1: Install Dependencies
```powershell
# Windows
pip install flask flask-cors

# Or from requirements.txt
pip install -r requirements.txt
```

### Step 2: Run Server
```powershell
cd C:\Users\naruc\OneDrive\Desktop\SAN_PROj\nvmeof_sim\dashboard
python app.py
```

**Output:**
```
🚀 NVMe-oF Dashboard Server starting on http://localhost:5000
📊 Open browser to http://localhost:5000
📡 API endpoints available at http://localhost:5000/api/*
```

### Step 3: Access Dashboard
- Open browser: `http://localhost:5000`
- Click "Start Monitoring" for live data
- Enjoy! 🎉

---

## What You'll See

### 6 Metric Cards (Top Row)
- 📊 Cache Hit Rate with progress bar
- 🔑 Token Validations counter
- 🌸 Bloom Filter FP rate
- 📡 Network Traffic display
- ⏱️ Latency indicator
- ⚙️ Server Operations

### 4 Charts
- Line: Cache hit rate trend
- Line: Validation latency
- Bar: Network traffic
- Multi-line: File/Directory/Bloom operations

### 4 Distribution Charts
- Doughnut: Cache hits vs misses
- Pie: Write/Delete/WORM distribution
- Bar: Bloom queries vs false positives
- Radar: System health score

### Info & Export
- Metadata status
- Performance summary
- Export JSON/CSV buttons
- Reset data button

---

## Controls Overview

| Button | Action |
|--------|--------|
| ▶ Start Monitoring | Begin live data simulation |
| ⏸ Stop Monitoring | Pause data updates |
| 📄 Export JSON | Download metrics as JSON |
| 📊 Export CSV | Download metrics as CSV |
| 🔄 Reset Data | Clear all metrics |
| 🌙 Dark Mode | Toggle dark theme |
| 📊 Load Sample | Load demo data |
| ❓ Help | Show feature guide |

---

## API Examples

### Get Current Metrics
```bash
curl http://localhost:5000/api/metrics
```

### Update Metrics (from C++ backend)
```bash
curl -X POST http://localhost:5000/api/metrics/update \
  -H "Content-Type: application/json" \
  -d '{"cache": {"hits": 24, "misses": 6, "hit_rate": 80}}'
```

### Export Data
```bash
# JSON
curl http://localhost:5000/api/export/json > metrics.json

# CSV
curl http://localhost:5000/api/export/csv > metrics.csv
```

### Health Check
```bash
curl http://localhost:5000/api/health
```

---

## Real-Time Monitoring Simulation

### Start Monitoring
1. Click "▶ Start Monitoring" button
2. Metrics update every 1 second
3. Charts refresh smoothly
4. Cache hit rate gradually improves
5. Operations accumulate over time

### Sample Output
```
Cache Hit Rate: 80% [████████████        ]
Hits: 24 | Misses: 6

Token Validations: 30
Bloom Queries: 15 | FP Rate: 0%

Server Operations: 3
Writes: 3 | Deletes: 0

Network Traffic: 7.4 MB
Avg Latency: 275.73 µs
```

---

## Integration with C++ Backend

### Option 1: Manual Data Entry
1. Run dashboard
2. Click "Export JSON" to get format
3. Modify C++ demo to output same format
4. POST to `/api/metrics/update` endpoint

### Option 2: Use Backend API
```python
# In your C++ code, after recording metrics:
import requests
import json

metrics = {
    "cache": {"hits": 24, "misses": 6, "hit_rate": 80},
    "token": {"validations": 30, "mismatches": 0},
    "traffic_bytes": 7576,
    "avg_validation_latency_us": 275.73
}

requests.post(
    'http://localhost:5000/api/metrics/update',
    json=metrics
)
```

### Option 3: WebSocket Real-Time
(Coming soon - for truly real-time updates)

---

## Troubleshooting

### "Address already in use" Error
```powershell
# Port 5000 is busy, use different port:
$env:PORT=5001; python app.py

# Or kill existing process:
netstat -ano | findstr :5000
taskkill /PID <PID> /F
```

### "Module 'flask' not found"
```powershell
pip install flask flask-cors
```

### Dashboard shows no data
1. Check browser console (F12)
2. Click "Load Sample" button
3. Click "Start Monitoring"
4. Wait 2-3 seconds for first chart update

### Backend not responding
1. Check if server is running
2. Verify URL is `http://localhost:5000`
3. Check firewall settings
4. Try `curl http://localhost:5000/api/health`

---

## Performance Tips

### For Large Datasets
- Use `export csv` for spreadsheet analysis
- Limit monitoring duration
- Clear history periodically with "Reset Data"

### For Slower Computers
- Disable dark mode
- Reduce update frequency
- Close other browser tabs
- Use Firefox instead of Chrome

### For Mobile
- Use tablet view (iPad/large Android tablet)
- Disable some charts if slow
- Use refresh rate of 2000ms instead of 1000ms

---

## Sample Data Structure

The dashboard stores and tracks:

```
├── Cache Metrics
│   ├── Hits: 24
│   ├── Misses: 6
│   └── Hit Rate: 80%
├── Token Metrics
│   ├── Validations: 30
│   └── Mismatches: 0
├── Bloom Filter
│   ├── Queries: 15
│   ├── False Positives: 0
│   └── FP Rate: 0%
├── Server Operations
│   ├── Writes: 3
│   ├── Deletes: 0
│   └── WORM Violations: 0
├── Network
│   ├── Traffic: 7.4 MB
│   └── Latency: 275.73 µs
├── Metadata
│   ├── Files: 15
│   ├── Directories: 3
│   └── Size: 144 B
└── Operations
    ├── File Reads: 25
    └── Directory Reads: 5
```

---

## Next Steps

1. **Explore the Dashboard**
   - Try all buttons and controls
   - Hover over metrics for details
   - Toggle dark mode

2. **Export Data**
   - Export as JSON
   - Export as CSV
   - Analyze in Excel/Python

3. **Integrate with C++**
   - Modify dashboard.cpp to POST metrics
   - Use Python API endpoints
   - See integration examples in README.md

4. **Deploy to Production**
   - Docker deployment steps in README.md
   - Cloud deployment options
   - HTTPS configuration

---

## File Structure

```
dashboard/
├── 📄 index.html           ← Open this in browser
├── 🎨 style.css            ← Modern styling
├── 📊 dashboard.js         ← Chart & logic
├── 🔧 app.py              ← Backend server
├── 📋 requirements.txt     ← Python deps
├── 📖 README.md           ← Full documentation
└── 🚀 QUICKSTART.md       ← This file
```

---

## Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `F12` | Open developer console |
| `Ctrl+Shift+I` | Inspect element |
| `Ctrl+S` | Save exported JSON |

---

## Common Questions

**Q: Can I run this without Python?**
A: Yes! Just open `index.html` directly. Python backend is optional.

**Q: How do I export data?**
A: Click "Export JSON" or "Export CSV" buttons, then copy/download.

**Q: Can I customize the charts?**
A: Yes, edit colors in `dashboard.js` or add new chart types.

**Q: Does it work on mobile?**
A: Yes, responsive design works on tablets and phones.

**Q: How do I integrate with my C++ code?**
A: POST metrics to `http://localhost:5000/api/metrics/update` endpoint.

**Q: Is authentication required?**
A: No, but you should add it for production deployment.

---

## Getting Help

1. **Check README.md** - Full documentation
2. **Review Troubleshooting** - Common issues & solutions
3. **Check Browser Console** - F12 → Console tab
4. **Check Server Logs** - Terminal output if running backend

---

## 🎉 You're Ready!

```powershell
# Quick recap:
cd nvmeof_sim/dashboard
python app.py
# Then open: http://localhost:5000
```

Enjoy your beautiful dashboard! 📊✨
