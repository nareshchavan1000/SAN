# 🎯 NVMe-oF Storage Simulation - Web Dashboard

A modern, interactive web-based dashboard for visualizing NVMe-oF storage simulation metrics, performance graphs, and real-time analytics.

## 📋 Features

### 📊 Interactive Visualizations
- **6 Key Metric Cards** - Real-time display of cache hit rate, token validations, Bloom filter performance, server operations, network traffic, and latency
- **4 Trend Charts** - Line graphs showing cache hit rate and latency trends, bar charts for traffic and operations
- **4 Distribution Charts** - Pie/Doughnut charts for cache distribution, operations, Bloom filter performance, and system health radar
- **ASCII Performance Graphs** - Historical data visualization with min/max/avg statistics

### 🎛️ Controls & Features
- **Real-time Monitoring** - Toggle live data simulation with automatic updates
- **Dark Mode** - Professional dark theme toggle
- **Data Export** - Export metrics as JSON or CSV
- **Sample Data** - Load pre-populated demo data for testing
- **Responsive Design** - Works on desktop, tablet, and mobile devices

### 📈 Metrics Tracked
- **Cache Metrics** - Hit rate, hits, misses, total size
- **Token Metrics** - Validations, mismatches
- **Bloom Filter** - Queries, false positives, FP rate
- **Server Operations** - Writes, deletes, WORM violations
- **Performance** - Validation latency, network latency
- **Network** - Traffic in bytes/KB/MB
- **Metadata** - Files, directories, metadata size
- **Operations** - File reads, directory reads

## 🚀 Quick Start

### Option 1: Simple HTML Dashboard (No Backend)

1. Open `index.html` directly in your browser
```bash
cd nvmeof_sim/dashboard
# On Windows
start index.html
# On macOS
open index.html
# On Linux
xdg-open index.html
```

2. Dashboard will load with sample data
3. Click "Start Monitoring" to see live data simulation

### Option 2: With Python Backend Server

#### Prerequisites
```bash
pip install flask flask-cors
```

#### Run the Server
```powershell
cd nvmeof_sim/dashboard
python app.py
```

Server will start on `http://localhost:5000`

#### Access the Dashboard
- Open browser to `http://localhost:5000`
- Dashboard automatically connects to backend API
- Data updates in real-time

### Option 3: Integrate with C++ Backend

#### Update C++ Dashboard to Send Data to Backend
Modify `dashboard_demo.cpp` to POST metrics to the Python server:

```cpp
#include <curl/curl.h>  // Add this dependency

// After recording metrics, POST to server:
void sendMetricsToServer(const AdminDashboard& dashboard) {
    CURL* curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:5000/api/metrics/update");
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonMetrics.c_str());
        curl_perform(curl);
        curl_cleanup(curl);
    }
}
```

## 📁 File Structure

```
dashboard/
├── index.html           # Main HTML dashboard
├── style.css            # Styling (light/dark modes)
├── dashboard.js         # Frontend logic & charts
├── app.py              # Python Flask backend server
└── README.md           # This file
```

## 🎨 Dashboard Layout

### Header Section
- Title with real-time uptime counter
- Start/Stop monitoring button
- Refresh rate indicator

### Main Metrics Row (6 Cards)
```
📊 Cache Hit Rate  |  🔑 Token Validations  |  🌸 Bloom Filter
📡 Network Traffic |  ⏱️ Avg Latency       |  ⚙️ Server Ops
```

### Chart Section (2 Rows)
```
Row 1: Cache Hit Rate Trend     |  Validation Latency
Row 2: Network Traffic (KB)     |  File Operations/sec
Row 3: Distribution Charts (4)  |  System Health Radar
```

### Bottom Section (3 Cards)
- Metadata Status (files, directories, sizes)
- Performance Summary (operations, violations)
- Data Export (JSON, CSV, Reset buttons)

## 🔌 API Endpoints

### Data Endpoints
```
GET  /api/metrics              # Get current metrics
GET  /api/metrics/history      # Get historical data
POST /api/metrics/update       # Update metrics from C++
POST /api/metrics/reset        # Reset all metrics

GET  /api/export/json          # Export as JSON
GET  /api/export/csv           # Export as CSV
GET  /api/health               # Health check
```

### Demo Control
```
POST /api/demo/start           # Start C++ demo
POST /api/demo/stop            # Stop C++ demo
```

### Example API Usage

**Get Current Metrics:**
```bash
curl http://localhost:5000/api/metrics
```

**Update Metrics (from C++ backend):**
```bash
curl -X POST http://localhost:5000/api/metrics/update \
  -H "Content-Type: application/json" \
  -d '{
    "cache": {"hits": 24, "misses": 6, "hit_rate": 80},
    "token": {"validations": 30, "mismatches": 0},
    "traffic_bytes": 7576
  }'
```

**Export JSON:**
```bash
curl http://localhost:5000/api/export/json > metrics.json
```

## 🎮 Interactive Controls

### Monitoring
- **Start Monitoring**: Simulates real-time data updates
- **Stop Monitoring**: Pauses data updates
- Progress: Toggle between modes with button click

### Data Management
- **Export JSON**: Download metrics as structured JSON
- **Export CSV**: Download metrics as CSV spreadsheet
- **Reset Data**: Clear all metrics (confirms before action)
- **Load Sample**: Pre-populate with demo data

### Display Options
- **Dark Mode**: Toggle with 🌙 button in footer
- **Help**: Click ❓ for feature guide
- **Responsive**: Adapts to screen size

## 📊 Chart Types

| Chart | Type | Data |
|-------|------|------|
| Cache Hit Rate Trend | Line Chart | Cache hit rate over time |
| Validation Latency | Line Chart | Latency trends |
| Network Traffic | Bar Chart | Traffic in KB per time period |
| File Operations | Multi-line | File reads, dir reads, Bloom queries |
| Cache Distribution | Doughnut | Hits vs Misses |
| Operations Distribution | Pie | Writes vs Deletes vs WORM violations |
| Bloom Performance | Bar | Query count vs false positives |
| System Health | Radar | 5-point health score |

## 🎨 Themes & Colors

### Color Scheme
- **Primary**: `#0066cc` (Blue) - Main actions
- **Secondary**: `#00cc99` (Teal) - Success/Progress
- **Danger**: `#ff3333` (Red) - Errors/Warnings
- **Warning**: `#ffaa00` (Orange) - Caution
- **Success**: `#00cc44` (Green) - Operations

### Dark Mode
- Automatically detected from system preference
- Toggleable in footer
- Persisted to localStorage

## 📱 Responsive Breakpoints

| Breakpoint | Width | Layout |
|-----------|-------|--------|
| Desktop | > 1024px | Full grid, all charts visible |
| Tablet | 768-1024px | 2-column grid |
| Mobile | < 768px | Single column stack |

## 🔄 Real-time Updates

### Simulation Mode
When "Start Monitoring" is active:
- Metrics update every 1 second
- Charts refresh smoothly with animation
- History data keeps last 50 data points
- Smooth transitions between values

### Update Frequency
- Frontend: 1000ms (1 second)
- Chart animation: 300ms
- Backend API: Configurable

## 📝 Sample Data Structure

```json
{
  "cache": {
    "hits": 24,
    "misses": 6,
    "hit_rate": 80
  },
  "token": {
    "validations": 30,
    "mismatches": 0
  },
  "bloom_filter": {
    "queries": 15,
    "false_positives": 0,
    "fp_rate": 0
  },
  "server": {
    "writes": 3,
    "deletes": 0,
    "worm_violations": 0
  },
  "traffic_bytes": 7576,
  "avg_validation_latency_us": 275.73,
  "avg_network_latency_us": 0,
  "metadata": {
    "files": 15,
    "directories": 3,
    "size_bytes": 144,
    "per_file_size": 9.6
  },
  "operations": {
    "file_reads": 25,
    "directory_reads": 5
  }
}
```

## 🛠️ Customization

### Change Update Interval
In `dashboard.js`:
```javascript
const updateInterval = setInterval(() => {
    updateMetricsSimulation();
    updateDashboard();
}, 1000);  // Change this value (milliseconds)
```

### Modify Chart Colors
In `dashboard.js`, update the dataset colors:
```javascript
datasets: [{
    label: 'Cache Hit Rate (%)',
    borderColor: '#00cc99',  // Change this color
    backgroundColor: 'rgba(0, 204, 153, 0.1)',
}]
```

### Customize Metrics
Edit `currentMetrics` object in `dashboard.js` to add/remove metrics

### Add New Charts
1. Add canvas element in `index.html`:
   ```html
   <canvas id="myChart"></canvas>
   ```
2. Initialize in `initializeCharts()` function
3. Update in `updateCharts()` function

## 🐛 Troubleshooting

### Dashboard Shows No Data
- Click "Load Sample" button to populate with demo data
- Check browser console for JavaScript errors (F12)
- Ensure chart.js is loaded from CDN

### Backend Server Won't Start
```bash
# Check Python version
python --version  # Should be 3.7+

# Check if Flask is installed
pip list | grep flask

# Install if missing
pip install flask flask-cors
```

### CORS Errors
- Flask backend has CORS enabled
- Ensure backend server is running
- Check that frontend is accessing correct URL

### Charts Not Updating
- Click "Start Monitoring" to enable data simulation
- Check browser developer tools (F12) for errors
- Verify JavaScript console shows no errors

## 📦 Dependencies

### Frontend
- **Chart.js** 3.x - Chart library (CDN)
- **Axios** - HTTP client (CDN)
- **HTML5** - Modern web standards

### Backend (Optional)
- **Flask** - Web framework
- **Flask-CORS** - Cross-origin support
- **Python** 3.7+

### C++ Integration (Optional)
- **libcurl** - HTTP client for C++
- **nlohmann/json** - JSON library for C++

## 🚀 Deployment

### Local Development
```bash
# Option 1: Just open HTML file
open index.html

# Option 2: Run Python server
python app.py
```

### Production Deployment

#### Docker (Optional)
```dockerfile
FROM python:3.9-slim
WORKDIR /app
COPY dashboard/ .
RUN pip install flask flask-cors
EXPOSE 5000
CMD ["python", "app.py"]
```

#### Build & Run
```bash
docker build -t nvmeof-dashboard .
docker run -p 5000:5000 nvmeof-dashboard
```

#### Cloud Deployment
- **Heroku**: `git push heroku main`
- **AWS**: Deploy to EC2 or ECS
- **Azure**: Deploy to App Service
- **Google Cloud**: Deploy to Cloud Run

## 📊 Performance Tips

1. **Reduce Chart Update Frequency** - Change interval in `dashboard.js`
2. **Limit History Points** - Adjust `MAX_DATA_POINTS` constant
3. **Disable Dark Mode** - Reduces CSS processing
4. **Use Server-Side Pagination** - For large datasets
5. **Cache Data** - Use localStorage for offline access

## 🔐 Security Considerations

1. **Input Validation** - Backend validates all API inputs
2. **CORS Policy** - Configured for cross-origin requests
3. **Error Handling** - Graceful error messages
4. **No Authentication** - Add if deploying to production
5. **HTTPS** - Use in production deployment

## 📞 Support

For issues or questions:
1. Check the Troubleshooting section above
2. Review browser console (F12) for errors
3. Check server logs if running backend
4. Verify all dependencies are installed

## 📄 License

This dashboard is part of the NVMe-oF Storage Simulation project.

## 🎓 Learning Resources

- **Chart.js Documentation**: https://www.chartjs.org/docs
- **Flask Documentation**: https://flask.palletsprojects.com/
- **REST API Design**: https://restfulapi.net/
- **Web Performance**: https://web.dev/performance/

---

**Status**: ✅ **PRODUCTION READY**

Last Updated: December 2024
