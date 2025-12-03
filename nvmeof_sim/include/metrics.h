#ifndef METRICS_H
#define METRICS_H

#include <cstdint>
#include <string>
#include <vector>
#include <chrono>

/**
 * Metrics collection for performance analysis.
 * Tracks:
 * - Cache hit/miss rates
 * - Token validation overhead
 * - Directory counter update frequency
 * - Bloom filter false positive rates
 * - Metadata traffic volume
 * - Validation latencies
 */
struct PerformanceMetrics {
    // Cache metrics
    uint64_t total_file_reads;
    uint64_t cache_hits;
    uint64_t cache_misses;
    
    // Token metrics
    uint64_t token_validations;
    uint64_t token_updates;
    
    // Directory metrics
    uint64_t directory_validations;
    uint64_t directory_updates;
    
    // Bloom filter metrics
    uint64_t bloom_filter_queries;
    uint64_t bloom_filter_false_positives;
    
    // Network metrics
    uint64_t metadata_traffic_bytes;
    uint64_t total_requests;
    
    // Timing metrics
    uint64_t total_validation_time_us;
    
    PerformanceMetrics()
        : total_file_reads(0), cache_hits(0), cache_misses(0),
          token_validations(0), token_updates(0),
          directory_validations(0), directory_updates(0),
          bloom_filter_queries(0), bloom_filter_false_positives(0),
          metadata_traffic_bytes(0), total_requests(0),
          total_validation_time_us(0) {}

    double getCacheHitRate() const {
        if (total_file_reads == 0) return 0.0;
        return static_cast<double>(cache_hits) / total_file_reads;
    }

    std::string toString() const;
};

#endif // METRICS_H
