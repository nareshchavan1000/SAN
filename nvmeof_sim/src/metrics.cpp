#include "metrics.h"
#include <sstream>
#include <iomanip>

std::string PerformanceMetrics::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    oss << "Performance Metrics:\n";
    oss << "  Cache Hit Rate: " << (getCacheHitRate() * 100) << "%\n";
    oss << "  Total File Reads: " << total_file_reads << "\n";
    oss << "  Cache Hits: " << cache_hits << ", Misses: " << cache_misses << "\n";
    oss << "  Token Validations: " << token_validations << "\n";
    oss << "  Directory Validations: " << directory_validations << "\n";
    oss << "  Bloom Filter Queries: " << bloom_filter_queries << "\n";
    oss << "  Metadata Traffic (bytes): " << metadata_traffic_bytes << "\n";
    oss << "  Total Requests: " << total_requests << "\n";
    return oss.str();
}
