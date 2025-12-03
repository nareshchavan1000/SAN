#include "dashboard.h"
#include <iostream>
#include <iomanip>
#include <numeric>
#include <ctime>

// ============================================================================
// PerformanceGraph Implementation
// ============================================================================

PerformanceGraph::PerformanceGraph(const std::string& name, int max_points)
    : name_(name), max_points_(max_points) {
    start_time_ = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

void PerformanceGraph::addDataPoint(double value, const std::string& label) {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
    addDataPoint(value, now, label);
}

void PerformanceGraph::addDataPoint(double value, int64_t timestamp, const std::string& label) {
    data_points_.push_back({timestamp, value, label});
    
    // Remove oldest point if exceeded max_points
    if (data_points_.size() > static_cast<size_t>(max_points_)) {
        data_points_.erase(data_points_.begin());
    }
}

char PerformanceGraph::getBarCharacter(double normalized_value) const {
    if (normalized_value < 0.1) return ' ';
    if (normalized_value < 0.2) return '|';
    if (normalized_value < 0.3) return '|';
    if (normalized_value < 0.4) return '|';
    if (normalized_value < 0.5) return ':';
    if (normalized_value < 0.6) return ':';
    if (normalized_value < 0.7) return ':';
    if (normalized_value < 0.8) return '=';
    return '#';
}

std::string PerformanceGraph::renderSparkline() const {
    if (data_points_.empty()) return "";
    
    double min_val = getMin();
    double max_val = getMax();
    double range = max_val - min_val;
    if (range == 0) range = 1;
    
    std::string sparkline;
    for (const auto& point : data_points_) {
        double normalized = (point.value - min_val) / range;
        sparkline += getBarCharacter(normalized);
    }
    return sparkline;
}

std::string PerformanceGraph::renderASCII() const {
    if (data_points_.empty()) {
        return "No data points";
    }
    
    double min_val = getMin();
    double max_val = getMax();
    double range = max_val - min_val;
    if (range == 0) range = 1;
    
    const int height = 10;
    const int width = std::min(50, static_cast<int>(data_points_.size()));
    
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    // Render graph
    for (int h = height - 1; h >= 0; --h) {
        double threshold = min_val + (h / static_cast<double>(height - 1)) * range;
        
        for (size_t i = 0; i < data_points_.size() && i < static_cast<size_t>(width); ++i) {
            if (data_points_[i].value >= threshold) {
                ss << "#";
            } else {
                ss << " ";
            }
        }
        ss << " " << std::setw(8) << (min_val + (h / static_cast<double>(height - 1)) * range) << "\n";
    }
    
    // X-axis
    for (size_t i = 0; i < data_points_.size() && i < static_cast<size_t>(width); ++i) {
        ss << "-";
    }
    ss << "\n";
    
    return ss.str();
}

std::string PerformanceGraph::renderTable() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << "| Index | Value | Label |\n";
    ss << "|-------|-------|-------|\n";
    
    for (size_t i = 0; i < data_points_.size(); ++i) {
        ss << "| " << std::setw(5) << i << " | "
           << std::setw(5) << data_points_[i].value << " | "
           << std::setw(5) << (data_points_[i].label.empty() ? "-" : data_points_[i].label) << " |\n";
    }
    
    return ss.str();
}

std::string PerformanceGraph::getStatistics() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    ss << "Count: " << data_points_.size() << " | "
       << "Min: " << getMin() << " | "
       << "Max: " << getMax() << " | "
       << "Avg: " << getAverage();
    
    return ss.str();
}

double PerformanceGraph::getAverage() const {
    if (data_points_.empty()) return 0.0;
    
    double sum = std::accumulate(data_points_.begin(), data_points_.end(), 0.0,
        [](double a, const DataPoint& p) { return a + p.value; });
    
    return sum / data_points_.size();
}

double PerformanceGraph::getMin() const {
    if (data_points_.empty()) return 0.0;
    
    return std::min_element(data_points_.begin(), data_points_.end(),
        [](const DataPoint& a, const DataPoint& b) { return a.value < b.value; })->value;
}

double PerformanceGraph::getMax() const {
    if (data_points_.empty()) return 0.0;
    
    return std::max_element(data_points_.begin(), data_points_.end(),
        [](const DataPoint& a, const DataPoint& b) { return a.value < b.value; })->value;
}

int64_t PerformanceGraph::getDataPointCount() const {
    return data_points_.size();
}

void PerformanceGraph::clear() {
    data_points_.clear();
}

// ============================================================================
// MetricsAccumulator Implementation
// ============================================================================

MetricsAccumulator::MetricsAccumulator()
    : cache_hits_(0), cache_misses_(0), file_reads_(0), directory_reads_(0),
      token_validations_(0), token_mismatches_(0), bloom_filter_queries_(0),
      bloom_filter_fp_(0), server_writes_(0), server_deletes_(0),
      worm_violations_(0), total_traffic_bytes_(0) {
}

void MetricsAccumulator::recordCacheHit() {
    ++cache_hits_;
}

void MetricsAccumulator::recordCacheMiss() {
    ++cache_misses_;
}

void MetricsAccumulator::recordFileRead() {
    ++file_reads_;
}

void MetricsAccumulator::recordDirectoryRead() {
    ++directory_reads_;
}

void MetricsAccumulator::recordTokenValidation() {
    ++token_validations_;
}

void MetricsAccumulator::recordTokenMismatch() {
    ++token_mismatches_;
}

void MetricsAccumulator::recordBloomFilterQuery() {
    ++bloom_filter_queries_;
}

void MetricsAccumulator::recordBloomFilterFalsePositive() {
    ++bloom_filter_fp_;
}

void MetricsAccumulator::recordServerWrite() {
    ++server_writes_;
}

void MetricsAccumulator::recordServerDelete() {
    ++server_deletes_;
}

void MetricsAccumulator::recordWormViolation() {
    ++worm_violations_;
}

void MetricsAccumulator::recordValidationLatency(int64_t microseconds) {
    validation_latencies_.push_back(microseconds);
}

void MetricsAccumulator::recordNetworkLatency(int64_t microseconds) {
    network_latencies_.push_back(microseconds);
}

void MetricsAccumulator::recordTrafficBytes(int64_t bytes) {
    total_traffic_bytes_ += bytes;
}

double MetricsAccumulator::getAverageValidationLatency() const {
    if (validation_latencies_.empty()) return 0.0;
    
    int64_t sum = std::accumulate(validation_latencies_.begin(), validation_latencies_.end(), 0LL);
    return static_cast<double>(sum) / validation_latencies_.size();
}

double MetricsAccumulator::getAverageNetworkLatency() const {
    if (network_latencies_.empty()) return 0.0;
    
    int64_t sum = std::accumulate(network_latencies_.begin(), network_latencies_.end(), 0LL);
    return static_cast<double>(sum) / network_latencies_.size();
}

double MetricsAccumulator::getCacheHitRate() const {
    int64_t total = cache_hits_ + cache_misses_;
    if (total == 0) return 0.0;
    return (static_cast<double>(cache_hits_) / total) * 100.0;
}

double MetricsAccumulator::getBloomFilterFalsePositiveRate() const {
    if (bloom_filter_queries_ == 0) return 0.0;
    return (static_cast<double>(bloom_filter_fp_) / bloom_filter_queries_) * 100.0;
}

std::string MetricsAccumulator::getMetricsSummary() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    ss << "CACHE METRICS:\n";
    ss << "  Hits: " << cache_hits_ << " | Misses: " << cache_misses_ 
       << " | Hit Rate: " << getCacheHitRate() << "%\n";
    ss << "  File Reads: " << file_reads_ << " | Directory Reads: " << directory_reads_ << "\n\n";
    
    ss << "TOKEN METRICS:\n";
    ss << "  Validations: " << token_validations_ << " | Mismatches: " << token_mismatches_ << "\n\n";
    
    ss << "BLOOM FILTER METRICS:\n";
    ss << "  Queries: " << bloom_filter_queries_ << " | False Positives: " << bloom_filter_fp_
       << " | FP Rate: " << getBloomFilterFalsePositiveRate() << "%\n\n";
    
    ss << "SERVER METRICS:\n";
    ss << "  Writes: " << server_writes_ << " | Deletes: " << server_deletes_
       << " | WORM Violations: " << worm_violations_ << "\n\n";
    
    ss << "LATENCY METRICS:\n";
    ss << "  Avg Validation: " << getAverageValidationLatency() << " µs | "
       << "Avg Network: " << getAverageNetworkLatency() << " µs\n\n";
    
    ss << "TRAFFIC:\n";
    ss << "  Total: " << total_traffic_bytes_ << " bytes";
    
    return ss.str();
}

void MetricsAccumulator::reset() {
    cache_hits_ = 0;
    cache_misses_ = 0;
    file_reads_ = 0;
    directory_reads_ = 0;
    token_validations_ = 0;
    token_mismatches_ = 0;
    bloom_filter_queries_ = 0;
    bloom_filter_fp_ = 0;
    server_writes_ = 0;
    server_deletes_ = 0;
    worm_violations_ = 0;
    validation_latencies_.clear();
    network_latencies_.clear();
    total_traffic_bytes_ = 0;
}

// ============================================================================
// AdminDashboard Implementation
// ============================================================================

AdminDashboard::AdminDashboard()
    : metrics_(nullptr), total_files_(0), total_directories_(0), total_metadata_bytes_(0) {
}

void AdminDashboard::setMetricsAccumulator(MetricsAccumulator* metrics) {
    metrics_ = metrics;
}

void AdminDashboard::addPerformanceGraph(const std::string& name, int max_points) {
    performance_graphs_.erase(name);  // Remove if exists
    performance_graphs_.insert({name, PerformanceGraph(name, max_points)});
}

void AdminDashboard::recordGraphDataPoint(const std::string& graph_name, double value, const std::string& label) {
    auto it = performance_graphs_.find(graph_name);
    if (it != performance_graphs_.end()) {
        it->second.addDataPoint(value, label);
    }
}

void AdminDashboard::setMetadataInfo(int64_t total_files, int64_t total_directories, int64_t total_metadata_bytes) {
    total_files_ = total_files;
    total_directories_ = total_directories;
    total_metadata_bytes_ = total_metadata_bytes;
}

void AdminDashboard::getMetadataInfo(int64_t& total_files, int64_t& total_directories, int64_t& total_metadata_bytes) const {
    total_files = total_files_;
    total_directories = total_directories_;
    total_metadata_bytes = total_metadata_bytes_;
}

std::string AdminDashboard::formatBytes(int64_t bytes) const {
    if (bytes < 1024) return std::to_string(bytes) + " B";
    if (bytes < 1024 * 1024) return std::to_string(bytes / 1024) + " KB";
    if (bytes < 1024 * 1024 * 1024) return std::to_string(bytes / (1024 * 1024)) + " MB";
    return std::to_string(bytes / (1024 * 1024 * 1024)) + " GB";
}

std::string AdminDashboard::formatNumber(int64_t number) const {
    if (number < 1000) return std::to_string(number);
    if (number < 1000000) return std::to_string(number / 1000) + "K";
    if (number < 1000000000) return std::to_string(number / 1000000) + "M";
    return std::to_string(number / 1000000000) + "B";
}

std::string AdminDashboard::renderProgressBar(double percentage, int width) const {
    int filled = static_cast<int>(percentage / 100.0 * width);
    std::stringstream ss;
    ss << std::fixed << std::setprecision(1);
    ss << "[";
    for (int i = 0; i < width; ++i) {
        ss << (i < filled ? "#" : " ");
    }
    ss << "] " << percentage << "%";
    return ss.str();
}

std::string AdminDashboard::renderBox(const std::string& title, const std::string& content) const {
    std::stringstream ss;
    
    int width = 80;
    std::string border(width, '-');
    
    ss << "+" << border << "+\n";
    ss << "| " << std::setw(width - 2) << std::left << title << " |\n";
    ss << "+" << border << "+\n";
    
    std::istringstream iss(content);
    std::string line;
    while (std::getline(iss, line)) {
        ss << "| " << std::setw(width - 2) << std::left << line << " |\n";
    }
    
    ss << "+" << border << "+\n";
    
    return ss.str();
}

std::string AdminDashboard::renderCacheMetrics() const {
    if (!metrics_) return "No metrics available\n";
    
    std::stringstream ss;
    ss << std::fixed << std::setprecision(1);
    
    double hit_rate = metrics_->getCacheHitRate();
    int64_t hits = metrics_->getCacheHits();
    int64_t misses = metrics_->getCacheMisses();
    
    ss << "Cache Hit Rate: " << renderProgressBar(hit_rate) << "\n";
    ss << "  Hits: " << formatNumber(hits) << " | Misses: " << formatNumber(misses) << "\n";
    ss << "  File Reads: " << formatNumber(metrics_->getFileReads()) << "\n";
    ss << "  Directory Reads: " << formatNumber(metrics_->getDirectoryReads());
    
    return renderBox("📊 CACHE METRICS", ss.str());
}

std::string AdminDashboard::renderPerformanceGraphs() const {
    std::stringstream ss;
    
    for (const auto& graph_pair : performance_graphs_) {
        ss << "\n" << graph_pair.second.getStatistics() << "\n";
        ss << graph_pair.second.renderASCII() << "\n";
    }
    
    if (performance_graphs_.empty()) {
        ss << "No performance graphs available\n";
    }
    
    return renderBox("📈 PERFORMANCE GRAPHS", ss.str());
}

std::string AdminDashboard::renderSystemSummary() const {
    if (!metrics_) return "No metrics available\n";
    
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    ss << "Token Validations: " << formatNumber(metrics_->getTokenValidations()) << "\n";
    ss << "  Mismatches: " << formatNumber(metrics_->getTokenMismatches()) << "\n";
    ss << "Bloom Filter Queries: " << formatNumber(metrics_->getBloomFilterQueries()) << "\n";
    ss << "  False Positives: " << formatNumber(metrics_->getBloomFilterFalsePositives())
       << " (" << metrics_->getBloomFilterFalsePositiveRate() << "%)\n";
    ss << "Server Operations:\n";
    ss << "  Writes: " << formatNumber(metrics_->getServerWrites())
       << " | Deletes: " << formatNumber(metrics_->getServerDeletes())
       << " | WORM Violations: " << formatNumber(metrics_->getWormViolations()) << "\n";
    ss << "Network Traffic: " << formatBytes(metrics_->getTotalTrafficBytes()) << "\n";
    ss << "Avg Validation Latency: " << metrics_->getAverageValidationLatency() << " µs\n";
    ss << "Avg Network Latency: " << metrics_->getAverageNetworkLatency() << " µs";
    
    return renderBox("⚙️  SYSTEM SUMMARY", ss.str());
}

std::string AdminDashboard::renderMetadataStatus() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(1);
    
    ss << "Total Files: " << formatNumber(total_files_) << "\n";
    ss << "Total Directories: " << formatNumber(total_directories_) << "\n";
    ss << "Metadata Size: " << formatBytes(total_metadata_bytes_) << "\n";
    
    if (total_files_ > 0) {
        double bytes_per_file = static_cast<double>(total_metadata_bytes_) / total_files_;
        ss << "Per-File Metadata: " << bytes_per_file << " bytes";
    }
    
    return renderBox("📁 METADATA STATUS", ss.str());
}

std::string AdminDashboard::renderDashboard() const {
    std::stringstream ss;
    
    ss << "\n";
    ss << "╔════════════════════════════════════════════════════════════════════════════════╗\n";
    ss << "║          🎯 NVMe-oF STORAGE SIMULATION - ADMIN DASHBOARD                      ║\n";
    ss << "╚════════════════════════════════════════════════════════════════════════════════╝\n\n";
    
    ss << renderCacheMetrics() << "\n";
    ss << renderSystemSummary() << "\n";
    ss << renderMetadataStatus() << "\n";
    ss << renderPerformanceGraphs() << "\n";
    
    return ss.str();
}

std::string AdminDashboard::exportMetricsJSON() const {
    if (!metrics_) return "{}";
    
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    ss << "{\n";
    ss << "  \"cache\": {\n";
    ss << "    \"hits\": " << metrics_->getCacheHits() << ",\n";
    ss << "    \"misses\": " << metrics_->getCacheMisses() << ",\n";
    ss << "    \"hit_rate\": " << metrics_->getCacheHitRate() << "\n";
    ss << "  },\n";
    ss << "  \"token\": {\n";
    ss << "    \"validations\": " << metrics_->getTokenValidations() << ",\n";
    ss << "    \"mismatches\": " << metrics_->getTokenMismatches() << "\n";
    ss << "  },\n";
    ss << "  \"bloom_filter\": {\n";
    ss << "    \"queries\": " << metrics_->getBloomFilterQueries() << ",\n";
    ss << "    \"false_positives\": " << metrics_->getBloomFilterFalsePositives() << ",\n";
    ss << "    \"fp_rate\": " << metrics_->getBloomFilterFalsePositiveRate() << "\n";
    ss << "  },\n";
    ss << "  \"server\": {\n";
    ss << "    \"writes\": " << metrics_->getServerWrites() << ",\n";
    ss << "    \"deletes\": " << metrics_->getServerDeletes() << ",\n";
    ss << "    \"worm_violations\": " << metrics_->getWormViolations() << "\n";
    ss << "  },\n";
    ss << "  \"traffic_bytes\": " << metrics_->getTotalTrafficBytes() << ",\n";
    ss << "  \"avg_validation_latency_us\": " << metrics_->getAverageValidationLatency() << ",\n";
    ss << "  \"avg_network_latency_us\": " << metrics_->getAverageNetworkLatency() << "\n";
    ss << "}\n";
    
    return ss.str();
}

std::string AdminDashboard::exportPerformanceGraphJSON(const std::string& graph_name) const {
    auto it = performance_graphs_.find(graph_name);
    if (it == performance_graphs_.end()) {
        return "{}";
    }
    
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    
    ss << "{\n";
    ss << "  \"name\": \"" << graph_name << "\",\n";
    ss << "  \"data_points\": " << it->second.getDataPointCount() << ",\n";
    ss << "  \"min\": " << it->second.getMin() << ",\n";
    ss << "  \"max\": " << it->second.getMax() << ",\n";
    ss << "  \"avg\": " << it->second.getAverage() << "\n";
    ss << "}\n";
    
    return ss.str();
}
