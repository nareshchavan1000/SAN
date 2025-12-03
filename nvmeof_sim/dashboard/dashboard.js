/* ============================================
   NVME-OF DASHBOARD - JAVASCRIPT LOGIC
   ============================================ */

// Chart instances
let charts = {};
let metricsHistory = {
    cacheHitRate: [],
    latency: [],
    traffic: [],
    fileReads: [],
    directoryReads: [],
    bloomQueries: [],
    timestamp: []
};

let currentMetrics = {
    cache: { hits: 0, misses: 0, hit_rate: 0 },
    token: { validations: 0, mismatches: 0 },
    bloom_filter: { queries: 0, false_positives: 0, fp_rate: 0 },
    server: { writes: 0, deletes: 0, worm_violations: 0 },
    traffic_bytes: 0,
    avg_validation_latency_us: 0,
    avg_network_latency_us: 0,
    metadata: { files: 0, directories: 0, size_bytes: 0, per_file_size: 0 },
    operations: { file_reads: 0, directory_reads: 0 }
};

let isRealtimeMode = false;
let startTime = Date.now();
let updateInterval = null;
const MAX_DATA_POINTS = 50;

// ============================================
// INITIALIZATION
// ============================================

document.addEventListener('DOMContentLoaded', function() {
    initializeCharts();
    setupEventListeners();
    loadSampleData();
});

function setupEventListeners() {
    document.getElementById('toggle-realtime').addEventListener('click', toggleRealtimeMode);
    document.getElementById('export-json').addEventListener('click', exportJSON);
    document.getElementById('export-csv').addEventListener('click', exportCSV);
    document.getElementById('reset-data').addEventListener('click', resetData);

    // Modal close buttons
    document.querySelectorAll('.close').forEach(btn => {
        btn.addEventListener('click', function() {
            this.parentElement.parentElement.style.display = 'none';
        });
    });

    // Modal click outside to close
    window.addEventListener('click', function(event) {
        const jsonModal = document.getElementById('jsonModal');
        const csvModal = document.getElementById('csvModal');
        if (event.target === jsonModal) jsonModal.style.display = 'none';
        if (event.target === csvModal) csvModal.style.display = 'none';
    });
}

// ============================================
// CHART INITIALIZATION
// ============================================

function initializeCharts() {
    const chartConfig = {
        responsive: true,
        maintainAspectRatio: true,
        animation: { duration: 300 },
        plugins: {
            legend: {
                labels: {
                    font: { size: 12, weight: 500 },
                    usePointStyle: true,
                    padding: 15
                }
            }
        }
    };

    // Cache Hit Rate Chart (Line)
    const cacheHitCtx = document.getElementById('cacheHitChart').getContext('2d');
    charts.cacheHit = new Chart(cacheHitCtx, {
        type: 'line',
        data: {
            labels: metricsHistory.timestamp,
            datasets: [{
                label: 'Cache Hit Rate (%)',
                data: metricsHistory.cacheHitRate,
                borderColor: '#00cc99',
                backgroundColor: 'rgba(0, 204, 153, 0.1)',
                borderWidth: 3,
                tension: 0.4,
                fill: true,
                pointRadius: 5,
                pointBackgroundColor: '#00cc99',
                pointBorderColor: '#fff',
                pointBorderWidth: 2
            }],
        },
        options: {
            ...chartConfig,
            scales: {
                y: {
                    beginAtZero: true,
                    max: 100,
                    ticks: { callback: v => v + '%' }
                }
            }
        }
    });

    // Validation Latency Chart (Line)
    const latencyCtx = document.getElementById('latencyChart').getContext('2d');
    charts.latency = new Chart(latencyCtx, {
        type: 'line',
        data: {
            labels: metricsHistory.timestamp,
            datasets: [{
                label: 'Latency (µs)',
                data: metricsHistory.latency,
                borderColor: '#0066cc',
                backgroundColor: 'rgba(0, 102, 204, 0.1)',
                borderWidth: 3,
                tension: 0.4,
                fill: true,
                pointRadius: 5,
                pointBackgroundColor: '#0066cc',
                pointBorderColor: '#fff',
                pointBorderWidth: 2
            }],
        },
        options: chartConfig
    });

    // Network Traffic Chart (Bar)
    const trafficCtx = document.getElementById('trafficChart').getContext('2d');
    charts.traffic = new Chart(trafficCtx, {
        type: 'bar',
        data: {
            labels: metricsHistory.timestamp,
            datasets: [{
                label: 'Traffic (KB)',
                data: metricsHistory.traffic,
                backgroundColor: '#ffaa00',
                borderRadius: 6,
                borderSkipped: false
            }],
        },
        options: {
            ...chartConfig,
            scales: {
                y: { beginAtZero: true }
            }
        }
    });

    // File Operations Chart (Line with multiple datasets)
    const operationsCtx = document.getElementById('operationsChart').getContext('2d');
    charts.operations = new Chart(operationsCtx, {
        type: 'line',
        data: {
            labels: metricsHistory.timestamp,
            datasets: [
                {
                    label: 'File Reads',
                    data: metricsHistory.fileReads,
                    borderColor: '#0066cc',
                    backgroundColor: 'rgba(0, 102, 204, 0.1)',
                    borderWidth: 2,
                    tension: 0.4,
                    fill: true,
                    pointRadius: 4
                },
                {
                    label: 'Directory Reads',
                    data: metricsHistory.directoryReads,
                    borderColor: '#00cc99',
                    backgroundColor: 'rgba(0, 204, 153, 0.1)',
                    borderWidth: 2,
                    tension: 0.4,
                    fill: true,
                    pointRadius: 4
                },
                {
                    label: 'Bloom Queries',
                    data: metricsHistory.bloomQueries,
                    borderColor: '#ff3333',
                    backgroundColor: 'rgba(255, 51, 51, 0.1)',
                    borderWidth: 2,
                    tension: 0.4,
                    fill: true,
                    pointRadius: 4
                }
            ],
        },
        options: {
            ...chartConfig,
            scales: {
                y: { beginAtZero: true }
            }
        }
    });

    // Cache Hit Distribution (Doughnut)
    const cacheDistCtx = document.getElementById('cacheDistributionChart').getContext('2d');
    charts.cacheDistribution = new Chart(cacheDistCtx, {
        type: 'doughnut',
        data: {
            labels: ['Cache Hits', 'Cache Misses'],
            datasets: [{
                data: [currentMetrics.cache.hits, currentMetrics.cache.misses],
                backgroundColor: ['#00cc99', '#ff3333'],
                borderColor: '#fff',
                borderWidth: 3
            }]
        },
        options: {
            ...chartConfig,
            plugins: {
                legend: { position: 'bottom' }
            }
        }
    });

    // Server Operations Distribution (Pie)
    const opsDistCtx = document.getElementById('operationsDistributionChart').getContext('2d');
    charts.operationsDistribution = new Chart(opsDistCtx, {
        type: 'pie',
        data: {
            labels: ['Writes', 'Deletes', 'WORM Violations'],
            datasets: [{
                data: [currentMetrics.server.writes, currentMetrics.server.deletes, currentMetrics.server.worm_violations],
                backgroundColor: ['#00cc99', '#ffaa00', '#ff3333'],
                borderColor: '#fff',
                borderWidth: 3
            }]
        },
        options: {
            ...chartConfig,
            plugins: {
                legend: { position: 'bottom' }
            }
        }
    });

    // Bloom Filter Performance (Bar)
    const bloomCtx = document.getElementById('bloomPerformanceChart').getContext('2d');
    charts.bloomPerformance = new Chart(bloomCtx, {
        type: 'bar',
        data: {
            labels: ['Queries', 'False Positives'],
            datasets: [{
                label: 'Count',
                data: [currentMetrics.bloom_filter.queries, currentMetrics.bloom_filter.false_positives],
                backgroundColor: ['#0066cc', '#ff3333'],
                borderRadius: 6
            }]
        },
        options: {
            ...chartConfig,
            scales: {
                y: { beginAtZero: true }
            }
        }
    });

    // System Health (Radar)
    const healthCtx = document.getElementById('healthChart').getContext('2d');
    charts.health = new Chart(healthCtx, {
        type: 'radar',
        data: {
            labels: ['Cache Hit %', 'Operation Throughput', 'Bloom Accuracy', 'System Stability', 'Network Health'],
            datasets: [{
                label: 'Health Score',
                data: [80, 85, 95, 90, 88],
                borderColor: '#00cc99',
                backgroundColor: 'rgba(0, 204, 153, 0.2)',
                borderWidth: 2,
                pointBackgroundColor: '#00cc99',
                pointBorderColor: '#fff',
                pointBorderWidth: 2
            }]
        },
        options: {
            ...chartConfig,
            scales: {
                r: {
                    beginAtZero: true,
                    max: 100,
                    ticks: { callback: v => v + '%' }
                }
            }
        }
    });
}

// ============================================
// REALTIME MODE
// ============================================

function toggleRealtimeMode() {
    const btn = document.getElementById('toggle-realtime');

    if (!isRealtimeMode) {
        isRealtimeMode = true;
        btn.textContent = '⏸ Stop Monitoring';
        btn.style.backgroundColor = '#ff3333';

        // Simulate data updates every 1 second
        updateInterval = setInterval(() => {
            updateMetricsSimulation();
            updateDashboard();
        }, 1000);

        updateDashboard(); // Initial update
    } else {
        isRealtimeMode = false;
        btn.textContent = '▶ Start Monitoring';
        btn.style.backgroundColor = '#0066cc';
        clearInterval(updateInterval);
    }
}

function updateMetricsSimulation() {
    // Simulate metrics changing over time
    const variance = () => (Math.random() - 0.5) * 20;

    currentMetrics.cache.hits += Math.floor(Math.random() * 3);
    currentMetrics.cache.misses += Math.floor(Math.random() * 1);
    currentMetrics.cache.hit_rate = (currentMetrics.cache.hits / (currentMetrics.cache.hits + currentMetrics.cache.misses) * 100).toFixed(2);

    currentMetrics.token.validations += Math.floor(Math.random() * 5);
    currentMetrics.token.mismatches += Math.floor(Math.random() * 1);

    currentMetrics.bloom_filter.queries += Math.floor(Math.random() * 3);
    currentMetrics.bloom_filter.fp_rate = (Math.random() * 5).toFixed(2);

    currentMetrics.server.writes += Math.floor(Math.random() * 2);
    currentMetrics.server.deletes += Math.floor(Math.random() * 1);

    currentMetrics.traffic_bytes += Math.floor(Math.random() * 5000);

    currentMetrics.avg_validation_latency_us = (200 + variance()).toFixed(2);

    currentMetrics.operations.file_reads += Math.floor(Math.random() * 3);
    currentMetrics.operations.directory_reads += Math.floor(Math.random() * 1);

    addHistoryEntry();
}

function addHistoryEntry() {
    const now = new Date().toLocaleTimeString();

    metricsHistory.cacheHitRate.push(parseFloat(currentMetrics.cache.hit_rate));
    metricsHistory.latency.push(parseFloat(currentMetrics.avg_validation_latency_us));
    metricsHistory.traffic.push((currentMetrics.traffic_bytes / 1024).toFixed(2));
    metricsHistory.fileReads.push(currentMetrics.operations.file_reads);
    metricsHistory.directoryReads.push(currentMetrics.operations.directory_reads);
    metricsHistory.bloomQueries.push(currentMetrics.bloom_filter.queries);
    metricsHistory.timestamp.push(now);

    // Keep only last MAX_DATA_POINTS
    if (metricsHistory.cacheHitRate.length > MAX_DATA_POINTS) {
        metricsHistory.cacheHitRate.shift();
        metricsHistory.latency.shift();
        metricsHistory.traffic.shift();
        metricsHistory.fileReads.shift();
        metricsHistory.directoryReads.shift();
        metricsHistory.bloomQueries.shift();
        metricsHistory.timestamp.shift();
    }
}

// ============================================
// UPDATE DASHBOARD UI
// ============================================

function updateDashboard() {
    // Update uptime
    const uptime = Math.floor((Date.now() - startTime) / 1000);
    document.getElementById('uptime').textContent = `Uptime: ${uptime}s`;

    // Cache metrics
    document.getElementById('cache-hit-rate').textContent = currentMetrics.cache.hit_rate + '%';
    document.getElementById('cache-hit-bar').style.width = currentMetrics.cache.hit_rate + '%';
    document.getElementById('cache-hits').textContent = currentMetrics.cache.hits;
    document.getElementById('cache-misses').textContent = currentMetrics.cache.misses;

    // Token metrics
    document.getElementById('token-validations').textContent = currentMetrics.token.validations;
    document.getElementById('token-mismatches').textContent = currentMetrics.token.mismatches;

    // Bloom filter metrics
    document.getElementById('bloom-fp-rate').textContent = currentMetrics.bloom_filter.fp_rate + '%';
    document.getElementById('bloom-queries').textContent = currentMetrics.bloom_filter.queries;
    document.getElementById('bloom-fp').textContent = currentMetrics.bloom_filter.false_positives;

    // Server operations
    document.getElementById('server-ops').textContent = (currentMetrics.server.writes + currentMetrics.server.deletes);
    document.getElementById('server-writes').textContent = currentMetrics.server.writes;
    document.getElementById('server-deletes').textContent = currentMetrics.server.deletes;

    // Network traffic
    const trafficMB = (currentMetrics.traffic_bytes / 1024 / 1024).toFixed(3);
    document.getElementById('traffic-mb').textContent = trafficMB + ' MB';
    document.getElementById('traffic-bytes').textContent = formatBytes(currentMetrics.traffic_bytes);

    // Latency
    document.getElementById('avg-latency').textContent = currentMetrics.avg_validation_latency_us + ' µs';
    document.getElementById('validation-latency').textContent = currentMetrics.avg_validation_latency_us;

    // Metadata
    document.getElementById('total-files').textContent = currentMetrics.metadata.files;
    document.getElementById('total-dirs').textContent = currentMetrics.metadata.directories;
    document.getElementById('metadata-size').textContent = formatBytes(currentMetrics.metadata.size_bytes);
    document.getElementById('per-file-metadata').textContent = formatBytes(currentMetrics.metadata.per_file_size);

    // Operations
    document.getElementById('file-reads').textContent = currentMetrics.operations.file_reads;
    document.getElementById('directory-reads').textContent = currentMetrics.operations.directory_reads;
    document.getElementById('worm-violations').textContent = currentMetrics.server.worm_violations;
    document.getElementById('network-latency').textContent = currentMetrics.avg_network_latency_us + ' µs';

    // Update charts
    updateCharts();
}

function updateCharts() {
    // Cache Hit Rate
    charts.cacheHit.data.labels = metricsHistory.timestamp;
    charts.cacheHit.data.datasets[0].data = metricsHistory.cacheHitRate;
    charts.cacheHit.update('none');

    // Latency
    charts.latency.data.labels = metricsHistory.timestamp;
    charts.latency.data.datasets[0].data = metricsHistory.latency;
    charts.latency.update('none');

    // Traffic
    charts.traffic.data.labels = metricsHistory.timestamp;
    charts.traffic.data.datasets[0].data = metricsHistory.traffic;
    charts.traffic.update('none');

    // Operations
    charts.operations.data.labels = metricsHistory.timestamp;
    charts.operations.data.datasets[0].data = metricsHistory.fileReads;
    charts.operations.data.datasets[1].data = metricsHistory.directoryReads;
    charts.operations.data.datasets[2].data = metricsHistory.bloomQueries;
    charts.operations.update('none');

    // Cache Distribution
    charts.cacheDistribution.data.datasets[0].data = [currentMetrics.cache.hits, currentMetrics.cache.misses];
    charts.cacheDistribution.update('none');

    // Operations Distribution
    charts.operationsDistribution.data.datasets[0].data = [
        currentMetrics.server.writes,
        currentMetrics.server.deletes,
        currentMetrics.server.worm_violations
    ];
    charts.operationsDistribution.update('none');

    // Bloom Performance
    charts.bloomPerformance.data.datasets[0].data = [
        currentMetrics.bloom_filter.queries,
        currentMetrics.bloom_filter.false_positives
    ];
    charts.bloomPerformance.update('none');
}

// ============================================
// LOAD SAMPLE DATA
// ============================================

function loadSampleData() {
    // Initialize with sample data
    currentMetrics = {
        cache: { hits: 24, misses: 6, hit_rate: 80 },
        token: { validations: 30, mismatches: 0 },
        bloom_filter: { queries: 15, false_positives: 0, fp_rate: 0 },
        server: { writes: 3, deletes: 0, worm_violations: 0 },
        traffic_bytes: 7576,
        avg_validation_latency_us: 275.73,
        avg_network_latency_us: 0,
        metadata: { files: 15, directories: 3, size_bytes: 144, per_file_size: 9.6 },
        operations: { file_reads: 25, directory_reads: 5 }
    };

    // Add historical data points
    for (let i = 0; i < 20; i++) {
        metricsHistory.cacheHitRate.push(66.7 + (i * 0.7));
        metricsHistory.latency.push(200 + (Math.random() * 100));
        metricsHistory.traffic.push(i * 0.5);
        metricsHistory.fileReads.push(i * 1.25);
        metricsHistory.directoryReads.push(i * 0.25);
        metricsHistory.bloomQueries.push(i * 0.75);
        metricsHistory.timestamp.push(i + ':00');
    }

    updateDashboard();
}

// ============================================
// DATA EXPORT
// ============================================

function exportJSON() {
    const data = {
        timestamp: new Date().toISOString(),
        metrics: currentMetrics,
        history: metricsHistory
    };

    document.getElementById('jsonOutput').value = JSON.stringify(data, null, 2);
    document.getElementById('jsonModal').style.display = 'block';
}

function exportCSV() {
    let csv = 'Metric,Value\n';

    csv += `Cache Hit Rate (%),${currentMetrics.cache.hit_rate}\n`;
    csv += `Cache Hits,${currentMetrics.cache.hits}\n`;
    csv += `Cache Misses,${currentMetrics.cache.misses}\n`;
    csv += `Token Validations,${currentMetrics.token.validations}\n`;
    csv += `Token Mismatches,${currentMetrics.token.mismatches}\n`;
    csv += `Bloom Queries,${currentMetrics.bloom_filter.queries}\n`;
    csv += `Bloom False Positives,${currentMetrics.bloom_filter.false_positives}\n`;
    csv += `Bloom FP Rate (%),${currentMetrics.bloom_filter.fp_rate}\n`;
    csv += `Server Writes,${currentMetrics.server.writes}\n`;
    csv += `Server Deletes,${currentMetrics.server.deletes}\n`;
    csv += `WORM Violations,${currentMetrics.server.worm_violations}\n`;
    csv += `Traffic (Bytes),${currentMetrics.traffic_bytes}\n`;
    csv += `Avg Validation Latency (µs),${currentMetrics.avg_validation_latency_us}\n`;
    csv += `Avg Network Latency (µs),${currentMetrics.avg_network_latency_us}\n`;
    csv += `Total Files,${currentMetrics.metadata.files}\n`;
    csv += `Total Directories,${currentMetrics.metadata.directories}\n`;
    csv += `Metadata Size (Bytes),${currentMetrics.metadata.size_bytes}\n`;
    csv += `File Reads,${currentMetrics.operations.file_reads}\n`;
    csv += `Directory Reads,${currentMetrics.operations.directory_reads}\n`;

    document.getElementById('csvOutput').value = csv;
    document.getElementById('csvModal').style.display = 'block';
}

function copyToClipboard() {
    const jsonOutput = document.getElementById('jsonOutput');
    const csvOutput = document.getElementById('csvOutput');

    if (jsonOutput.style.display !== 'none') {
        jsonOutput.select();
        document.execCommand('copy');
        alert('JSON copied to clipboard!');
    } else {
        csvOutput.select();
        document.execCommand('copy');
        alert('CSV copied to clipboard!');
    }
}

// ============================================
// UTILITY FUNCTIONS
// ============================================

function formatBytes(bytes) {
    if (bytes === 0) return '0 B';
    const k = 1024;
    const sizes = ['B', 'KB', 'MB', 'GB'];
    const i = Math.floor(Math.log(bytes) / Math.log(k));
    return (bytes / Math.pow(k, i)).toFixed(2) + ' ' + sizes[i];
}

function toggleDarkMode() {
    document.body.classList.toggle('dark-mode');
    localStorage.setItem('darkMode', document.body.classList.contains('dark-mode'));
}

function resetData() {
    if (confirm('Are you sure you want to reset all data?')) {
        currentMetrics = {
            cache: { hits: 0, misses: 0, hit_rate: 0 },
            token: { validations: 0, mismatches: 0 },
            bloom_filter: { queries: 0, false_positives: 0, fp_rate: 0 },
            server: { writes: 0, deletes: 0, worm_violations: 0 },
            traffic_bytes: 0,
            avg_validation_latency_us: 0,
            avg_network_latency_us: 0,
            metadata: { files: 0, directories: 0, size_bytes: 0, per_file_size: 0 },
            operations: { file_reads: 0, directory_reads: 0 }
        };

        metricsHistory = {
            cacheHitRate: [],
            latency: [],
            traffic: [],
            fileReads: [],
            directoryReads: [],
            bloomQueries: [],
            timestamp: []
        };

        startTime = Date.now();
        updateDashboard();
        alert('Data reset successfully!');
    }
}

function openHelp() {
    alert(`NVMe-oF Dashboard Help:

📊 Metrics Cards: Real-time values for key performance indicators
📈 Line Charts: Trends over time for cache hit rate and latency
📊 Bar Charts: Traffic and operations data
🔄 Pie/Doughnut: Data distribution across categories
🎯 Radar Chart: Overall system health score

🎛️ Controls:
- Start Monitoring: Simulate live data updates
- Export JSON/CSV: Download metrics data
- Reset Data: Clear all metrics
- Dark Mode: Toggle theme

💡 Tip: Click "Start Monitoring" to see real-time data simulation!`);
}

// Load dark mode preference
if (localStorage.getItem('darkMode') === 'true') {
    document.body.classList.add('dark-mode');
}
