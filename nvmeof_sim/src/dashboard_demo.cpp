#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <cmath>
#include "dashboard.h"
#include "nvmeof_server.h"
#include "client_node.h"

void printHeader(const std::string& title) {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ " << std::setw(78) << std::left << title << " ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════════════════════╝\n";
}

void runDashboardDemo() {
    printHeader("🎯 NVMe-oF ADMIN DASHBOARD - DEMO");
    
    // ========== Initialize Components ==========
    std::cout << "\n[SETUP] Initializing dashboard and metrics...\n";
    
    AdminDashboard dashboard;
    MetricsAccumulator metrics;
    
    // Initialize server and clients
    NVMeOFServer server;
    ClientNode client1("Client-1", &server);
    ClientNode client2("Client-2", &server);
    ClientNode client3("Client-3", &server);
    
    // ========== Setup Server Data ==========
    std::cout << "[SETUP] Creating test data on server...\n";
    
    server.createDirectory("/data", "/data");
    server.createDirectory("/backup", "/backup");
    
    for (int i = 0; i < 10; ++i) {
        std::string filename = "file_" + std::to_string(i);
        server.createFile("/data", filename, "/data/" + filename, 1024 * (i + 1));
    }
    
    for (int i = 0; i < 5; ++i) {
        std::string filename = "backup_" + std::to_string(i);
        server.createFile("/backup", filename, "/backup/" + filename, 512 * (i + 1));
    }
    
    // ========== Get Metadata Info ==========
    int64_t total_files = 15;
    int64_t total_directories = 3;
    int64_t total_metadata_bytes = 15 * 8 + 3 * 8;  // Tokens + counters
    
    dashboard.setMetricsAccumulator(&metrics);
    dashboard.setMetadataInfo(total_files, total_directories, total_metadata_bytes);
    
    // ========== Setup Performance Graphs ==========
    std::cout << "[SETUP] Creating performance graphs...\n";
    
    dashboard.addPerformanceGraph("Cache Hit Rate (%)", 20);
    dashboard.addPerformanceGraph("Validation Latency (µs)", 20);
    dashboard.addPerformanceGraph("Network Traffic (KB)", 20);
    dashboard.addPerformanceGraph("File Operations/sec", 20);
    
    // ========== Simulation: Multi-Client Workload ==========
    std::cout << "\n[SIMULATION] Running multi-client workload...\n";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> file_dist(0, 9);
    std::uniform_int_distribution<> op_dist(1, 100);
    std::uniform_int_distribution<> latency_dist(50, 500);
    
    int round_num = 0;
    const int TOTAL_ROUNDS = 5;
    
    for (int round = 0; round < TOTAL_ROUNDS; ++round) {
        round_num++;
        std::cout << "\n--- Round " << round_num << " of " << TOTAL_ROUNDS << " ---\n";
        
        // Client 1 reads
        for (int i = 0; i < 5; ++i) {
            std::string filename = "file_" + std::to_string(file_dist(gen));
            auto result = client1.readFile("/data", filename);
            
            if (result != nullptr) {
                metrics.recordFileRead();
                metrics.recordTokenValidation();
                metrics.recordValidationLatency(latency_dist(gen));
                metrics.recordTrafficBytes(8);  // Token validation
                
                if (i > 0) {
                    metrics.recordCacheHit();
                } else {
                    metrics.recordCacheMiss();
                    metrics.recordTrafficBytes(1024);  // File fetch
                }
            }
        }
        
        // Client 2 directory listing
        auto dir_result = client2.listDirectory("/data");
        if (dir_result != nullptr && dir_result->files.size() > 0) {
            metrics.recordDirectoryRead();
            metrics.recordTokenValidation();
            metrics.recordValidationLatency(latency_dist(gen));
            metrics.recordTrafficBytes(16);  // Directory counter validation
            
            if (round > 0) {
                metrics.recordCacheHit();
            } else {
                metrics.recordCacheMiss();
                metrics.recordTrafficBytes(256);  // Directory listing fetch
            }
        }
        
        // Client 3 file operations
        for (int i = 0; i < 3; ++i) {
            metrics.recordBloomFilterQuery();
            metrics.recordValidationLatency(latency_dist(gen));
            metrics.recordTrafficBytes(128);  // Bloom filter transmission
            
            if (op_dist(gen) < 5) {
                metrics.recordBloomFilterFalsePositive();
            }
        }
        
        // Simulate server writes
        if (round < 3) {
            metrics.recordServerWrite();
            metrics.recordValidationLatency(latency_dist(gen));
        }
        
        // Record metrics for graphs
        double hit_rate = metrics.getCacheHitRate();
        double validation_latency = metrics.getAverageValidationLatency();
        double traffic_kb = metrics.getTotalTrafficBytes() / 1024.0;
        double ops_per_sec = metrics.getFileReads() + metrics.getDirectoryReads();
        
        dashboard.recordGraphDataPoint("Cache Hit Rate (%)", hit_rate);
        dashboard.recordGraphDataPoint("Validation Latency (µs)", validation_latency);
        dashboard.recordGraphDataPoint("Network Traffic (KB)", traffic_kb);
        dashboard.recordGraphDataPoint("File Operations/sec", ops_per_sec);
        
        // Simulate work
        std::cout << "  ✓ Cache Hit Rate: " << std::fixed << std::setprecision(1) << hit_rate << "%\n";
        std::cout << "  ✓ File Reads: " << metrics.getFileReads() << "\n";
        std::cout << "  ✓ Directory Reads: " << metrics.getDirectoryReads() << "\n";
        std::cout << "  ✓ Bloom Filter Queries: " << metrics.getBloomFilterQueries() << "\n";
        
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    
    // ========== Display Dashboard ==========
    std::cout << "\n";
    std::cout << dashboard.renderDashboard();
    
    // ========== Export Metrics ==========
    std::cout << "\n";
    printHeader("📊 EXPORTED METRICS (JSON)");
    std::cout << dashboard.exportMetricsJSON();
    
    // ========== Performance Summary ==========
    std::cout << "\n";
    printHeader("📈 PERFORMANCE SUMMARY");
    
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n✓ Total File Reads: " << metrics.getFileReads() << "\n";
    std::cout << "✓ Total Directory Reads: " << metrics.getDirectoryReads() << "\n";
    std::cout << "✓ Cache Hit Rate: " << metrics.getCacheHitRate() << "%\n";
    std::cout << "✓ Cache Hits: " << metrics.getCacheHits() << "\n";
    std::cout << "✓ Cache Misses: " << metrics.getCacheMisses() << "\n";
    
    std::cout << "\n✓ Token Validations: " << metrics.getTokenValidations() << "\n";
    std::cout << "✓ Token Mismatches: " << metrics.getTokenMismatches() << "\n";
    
    std::cout << "\n✓ Bloom Filter Queries: " << metrics.getBloomFilterQueries() << "\n";
    std::cout << "✓ Bloom Filter False Positives: " << metrics.getBloomFilterFalsePositives() << "\n";
    std::cout << "✓ Bloom Filter FP Rate: " << metrics.getBloomFilterFalsePositiveRate() << "%\n";
    
    std::cout << "\n✓ Server Writes: " << metrics.getServerWrites() << "\n";
    std::cout << "✓ Server Deletes: " << metrics.getServerDeletes() << "\n";
    std::cout << "✓ WORM Violations: " << metrics.getWormViolations() << "\n";
    
    std::cout << "\n✓ Average Validation Latency: " << metrics.getAverageValidationLatency() << " µs\n";
    std::cout << "✓ Average Network Latency: " << metrics.getAverageNetworkLatency() << " µs\n";
    std::cout << "✓ Total Traffic: " << metrics.getTotalTrafficBytes() << " bytes\n";
    
    // ========== Completion ==========
    std::cout << "\n";
    printHeader("✅ DASHBOARD DEMO COMPLETE");
    std::cout << "\nNote: This dashboard can be integrated into any NVMe-oF simulation.\n";
    std::cout << "Use AdminDashboard::recordGraphDataPoint() to track metrics over time.\n\n";
}

int main() {
    try {
        runDashboardDemo();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
