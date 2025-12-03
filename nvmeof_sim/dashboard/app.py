#!/usr/bin/env python3
"""
NVMe-oF Dashboard Backend Server
Provides REST API endpoints for the frontend dashboard
"""

from flask import Flask, jsonify, send_from_directory, request
from flask_cors import CORS
import json
import os
import sys
from datetime import datetime
import subprocess
import platform

app = Flask(__name__, static_folder='dashboard', static_url_path='/')
CORS(app)

# Store metrics in memory
metrics_store = {
    'cache': {'hits': 0, 'misses': 0, 'hit_rate': 0},
    'token': {'validations': 0, 'mismatches': 0},
    'bloom_filter': {'queries': 0, 'false_positives': 0, 'fp_rate': 0},
    'server': {'writes': 0, 'deletes': 0, 'worm_violations': 0},
    'traffic_bytes': 0,
    'avg_validation_latency_us': 0,
    'avg_network_latency_us': 0,
    'metadata': {'files': 0, 'directories': 0, 'size_bytes': 0, 'per_file_size': 0},
    'operations': {'file_reads': 0, 'directory_reads': 0},
    'timestamp': datetime.now().isoformat()
}

history = {
    'cache_hit_rate': [],
    'latency': [],
    'traffic': [],
    'file_reads': [],
    'directory_reads': [],
    'bloom_queries': [],
    'timestamps': []
}

MAX_HISTORY = 100
demo_process = None

# ============================================
# ROUTES
# ============================================

@app.route('/')
def index():
    """Serve the main dashboard HTML"""
    return send_from_directory(app.static_folder, 'index.html')

@app.route('/api/metrics', methods=['GET'])
def get_metrics():
    """Get current metrics"""
    return jsonify({
        'success': True,
        'data': metrics_store,
        'timestamp': datetime.now().isoformat()
    })

@app.route('/api/metrics/history', methods=['GET'])
def get_metrics_history():
    """Get historical metrics data"""
    return jsonify({
        'success': True,
        'data': history,
        'timestamp': datetime.now().isoformat()
    })

@app.route('/api/metrics/update', methods=['POST'])
def update_metrics():
    """Update metrics from C++ backend"""
    global metrics_store
    data = request.get_json()

    if not data:
        return jsonify({'success': False, 'error': 'No data provided'}), 400

    # Update metrics
    if 'cache' in data:
        metrics_store['cache'].update(data['cache'])
    if 'token' in data:
        metrics_store['token'].update(data['token'])
    if 'bloom_filter' in data:
        metrics_store['bloom_filter'].update(data['bloom_filter'])
    if 'server' in data:
        metrics_store['server'].update(data['server'])
    if 'traffic_bytes' in data:
        metrics_store['traffic_bytes'] = data['traffic_bytes']
    if 'avg_validation_latency_us' in data:
        metrics_store['avg_validation_latency_us'] = data['avg_validation_latency_us']
    if 'avg_network_latency_us' in data:
        metrics_store['avg_network_latency_us'] = data['avg_network_latency_us']
    if 'metadata' in data:
        metrics_store['metadata'].update(data['metadata'])
    if 'operations' in data:
        metrics_store['operations'].update(data['operations'])

    metrics_store['timestamp'] = datetime.now().isoformat()

    # Add to history
    add_history_entry()

    return jsonify({
        'success': True,
        'message': 'Metrics updated successfully'
    })

@app.route('/api/metrics/reset', methods=['POST'])
def reset_metrics():
    """Reset all metrics"""
    global metrics_store, history

    metrics_store = {
        'cache': {'hits': 0, 'misses': 0, 'hit_rate': 0},
        'token': {'validations': 0, 'mismatches': 0},
        'bloom_filter': {'queries': 0, 'false_positives': 0, 'fp_rate': 0},
        'server': {'writes': 0, 'deletes': 0, 'worm_violations': 0},
        'traffic_bytes': 0,
        'avg_validation_latency_us': 0,
        'avg_network_latency_us': 0,
        'metadata': {'files': 0, 'directories': 0, 'size_bytes': 0, 'per_file_size': 0},
        'operations': {'file_reads': 0, 'directory_reads': 0},
        'timestamp': datetime.now().isoformat()
    }

    history = {
        'cache_hit_rate': [],
        'latency': [],
        'traffic': [],
        'file_reads': [],
        'directory_reads': [],
        'bloom_queries': [],
        'timestamps': []
    }

    return jsonify({'success': True, 'message': 'Metrics reset successfully'})

@app.route('/api/export/json', methods=['GET'])
def export_json():
    """Export metrics as JSON"""
    return jsonify({
        'success': True,
        'data': {
            'metrics': metrics_store,
            'history': history,
            'export_time': datetime.now().isoformat()
        }
    })

@app.route('/api/export/csv', methods=['GET'])
def export_csv():
    """Export metrics as CSV"""
    csv_data = "Metric,Value\n"

    for key, value in metrics_store.items():
        if isinstance(value, dict):
            for sub_key, sub_value in value.items():
                csv_data += f"{key}_{sub_key},{sub_value}\n"
        else:
            csv_data += f"{key},{value}\n"

    return csv_data, 200, {
        'Content-Type': 'text/csv',
        'Content-Disposition': 'attachment; filename="nvmeof_metrics.csv"'
    }

@app.route('/api/demo/start', methods=['POST'])
def start_demo():
    """Start the C++ demo executable"""
    global demo_process

    build_dir = os.path.dirname(os.path.abspath(__file__))
    if platform.system() == 'Windows':
        exe_path = os.path.join(build_dir, 'build', 'nvmeof_dashboard.exe')
    else:
        exe_path = os.path.join(build_dir, 'build', 'nvmeof_dashboard')

    if not os.path.exists(exe_path):
        return jsonify({
            'success': False,
            'error': f'Demo executable not found at {exe_path}'
        }), 404

    try:
        # Start demo process
        demo_process = subprocess.Popen(
            [exe_path],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            universal_newlines=True
        )

        return jsonify({
            'success': True,
            'message': 'Demo started successfully',
            'pid': demo_process.pid
        })
    except Exception as e:
        return jsonify({
            'success': False,
            'error': str(e)
        }), 500

@app.route('/api/demo/stop', methods=['POST'])
def stop_demo():
    """Stop the running demo executable"""
    global demo_process

    if demo_process is None:
        return jsonify({
            'success': False,
            'error': 'No demo process running'
        }), 400

    try:
        demo_process.terminate()
        demo_process.wait(timeout=5)
        demo_process = None

        return jsonify({
            'success': True,
            'message': 'Demo stopped successfully'
        })
    except subprocess.TimeoutExpired:
        demo_process.kill()
        demo_process = None
        return jsonify({
            'success': True,
            'message': 'Demo killed successfully'
        })
    except Exception as e:
        return jsonify({
            'success': False,
            'error': str(e)
        }), 500

@app.route('/api/health', methods=['GET'])
def health_check():
    """Health check endpoint"""
    return jsonify({
        'success': True,
        'status': 'running',
        'timestamp': datetime.now().isoformat(),
        'demo_running': demo_process is not None and demo_process.poll() is None
    })

# ============================================
# HELPER FUNCTIONS
# ============================================

def add_history_entry():
    """Add current metrics to history"""
    history['cache_hit_rate'].append(metrics_store['cache'].get('hit_rate', 0))
    history['latency'].append(metrics_store.get('avg_validation_latency_us', 0))
    history['traffic'].append(metrics_store.get('traffic_bytes', 0) / 1024)  # Convert to KB
    history['file_reads'].append(metrics_store['operations'].get('file_reads', 0))
    history['directory_reads'].append(metrics_store['operations'].get('directory_reads', 0))
    history['bloom_queries'].append(metrics_store['bloom_filter'].get('queries', 0))
    history['timestamps'].append(datetime.now().isoformat())

    # Keep only last MAX_HISTORY entries
    if len(history['cache_hit_rate']) > MAX_HISTORY:
        for key in history:
            history[key] = history[key][-MAX_HISTORY:]

# ============================================
# ERROR HANDLERS
# ============================================

@app.errorhandler(404)
def not_found(error):
    """Handle 404 errors"""
    return jsonify({
        'success': False,
        'error': 'Endpoint not found'
    }), 404

@app.errorhandler(500)
def internal_error(error):
    """Handle 500 errors"""
    return jsonify({
        'success': False,
        'error': 'Internal server error'
    }), 500

# ============================================
# MAIN
# ============================================

if __name__ == '__main__':
    # Check if Flask is installed
    try:
        from flask_cors import CORS
    except ImportError:
        print("ERROR: Required packages not installed!")
        print("Install with: pip install flask flask-cors")
        sys.exit(1)

    port = int(os.environ.get('PORT', 5000))
    print(f"🚀 NVMe-oF Dashboard Server starting on http://localhost:{port}")
    print(f"📊 Open browser to http://localhost:{port}")
    print(f"📡 API endpoints available at http://localhost:{port}/api/*")

    app.run(
        host='0.0.0.0',
        port=port,
        debug=True,
        use_reloader=False
    )
