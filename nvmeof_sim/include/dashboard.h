#ifndef NVMEOF_DASHBOARD_H
#define NVMEOF_DASHBOARD_H

#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>

class PerformanceGraph {
public:
    struct DataPoint {
        int64_t timestamp;
        double value;
        std::string label;
    };

    PerformanceGraph(const std::string& name, int max_points = 50);
    
    void addDataPoint(double value, const std::string& label = "");
    void addDataPoint(double value, int64_t timestamp, const std::string& label = "");
    
    std::string renderASCII() const;
    std::string renderTable() const;
    std::string getStatistics() const;
    
    double getAverage() const;
    double getMin() const;
    double getMax() const;
    int64_t getDataPointCount() const;
    void clear();

private:
    std::string name_;
    std::vector<DataPoint> data_points_;
    int max_points_;
    int64_t start_time_;
    
    std::string renderSparkline() const;
    char getBarCharacter(double normalized_value) const;
};

class MetricsAccumulator {
public:
    MetricsAccumulator();
    
    // Cache metrics
    void recordCacheHit();
    void recordCacheMiss();
    void recordFileRead();
    void recordDirectoryRead();
    
    // Token metrics
    void recordTokenValidation();
    void recordTokenMismatch();
    
    // Bloom filter metrics
    void recordBloomFilterQuery();
    void recordBloomFilterFalsePositive();
    
    // Server metrics
    void recordServerWrite();
    void recordServerDelete();
    void recordWormViolation();
    
    // Latency metrics
    void recordValidationLatency(int64_t microseconds);
    void recordNetworkLatency(int64_t microseconds);
    
    // Traffic metrics
    void recordTrafficBytes(int64_t bytes);
    
    // Getters
    int64_t getCacheHits() const { return cache_hits_; }
    int64_t getCacheMisses() const { return cache_misses_; }
    int64_t getFileReads() const { return file_reads_; }
    int64_t getDirectoryReads() const { return directory_reads_; }
    int64_t getTokenValidations() const { return token_validations_; }
    int64_t getTokenMismatches() const { return token_mismatches_; }
    int64_t getBloomFilterQueries() const { return bloom_filter_queries_; }
    int64_t getBloomFilterFalsePositives() const { return bloom_filter_fp_; }
    int64_t getServerWrites() const { return server_writes_; }
    int64_t getServerDeletes() const { return server_deletes_; }
    int64_t getWormViolations() const { return worm_violations_; }
    double getAverageValidationLatency() const;
    double getAverageNetworkLatency() const;
    int64_t getTotalTrafficBytes() const { return total_traffic_bytes_; }
    
    double getCacheHitRate() const;
    double getBloomFilterFalsePositiveRate() const;
    
    std::string getMetricsSummary() const;
    void reset();

private:
    int64_t cache_hits_;
    int64_t cache_misses_;
    int64_t file_reads_;
    int64_t directory_reads_;
    int64_t token_validations_;
    int64_t token_mismatches_;
    int64_t bloom_filter_queries_;
    int64_t bloom_filter_fp_;
    int64_t server_writes_;
    int64_t server_deletes_;
    int64_t worm_violations_;
    
    std::vector<int64_t> validation_latencies_;
    std::vector<int64_t> network_latencies_;
    int64_t total_traffic_bytes_;
};

class AdminDashboard {
public:
    AdminDashboard();
    
    // Register metrics
    void setMetricsAccumulator(MetricsAccumulator* metrics);
    
    // Add performance graphs
    void addPerformanceGraph(const std::string& name, int max_points = 50);
    void recordGraphDataPoint(const std::string& graph_name, double value, const std::string& label = "");
    
    // Render dashboard
    std::string renderDashboard() const;
    std::string renderCacheMetrics() const;
    std::string renderPerformanceGraphs() const;
    std::string renderSystemSummary() const;
    std::string renderMetadataStatus() const;
    
    // Metadata tracking
    void setMetadataInfo(int64_t total_files, int64_t total_directories, int64_t total_metadata_bytes);
    void getMetadataInfo(int64_t& total_files, int64_t& total_directories, int64_t& total_metadata_bytes) const;
    
    // Export data
    std::string exportMetricsJSON() const;
    std::string exportPerformanceGraphJSON(const std::string& graph_name) const;

private:
    MetricsAccumulator* metrics_;
    std::map<std::string, PerformanceGraph> performance_graphs_;
    
    int64_t total_files_;
    int64_t total_directories_;
    int64_t total_metadata_bytes_;
    
    std::string renderBox(const std::string& title, const std::string& content) const;
    std::string renderProgressBar(double percentage, int width = 40) const;
    std::string formatBytes(int64_t bytes) const;
    std::string formatNumber(int64_t number) const;
};

#endif // NVMEOF_DASHBOARD_H
