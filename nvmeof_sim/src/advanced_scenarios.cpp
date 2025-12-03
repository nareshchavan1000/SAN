#include "nvmeof_server.h"
#include "client_node.h"
#include "metrics.h"
#include <iostream>
#include <vector>
#include <memory>
#include <iomanip>
#include <chrono>
#include <random>

// Scenario 1: Single Client Repeated Reads (Cache Effectiveness)
void scenario_single_client_repeated_reads() {
    std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ Scenario 1: Single Client - Repeated File Reads (Cache Tests) ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

    NVMeOFServer server;
    server.initialize();
    server.createDirectory("/dataset", "/dataset");
    
    // Create 10 files
    for (int i = 0; i < 10; ++i) {
        std::string file_id = "file_" + std::to_string(i);
        std::string file_path = "/dataset/" + file_id;
        server.createFile("/dataset", file_id, file_path, (i + 1) * 1024 * 1024);
    }

    ClientNode client("client_0", &server);
    client.initialize();

    // Read each file 5 times
    for (int round = 0; round < 5; ++round) {
        std::cout << "Round " << (round + 1) << ": ";
        for (int i = 0; i < 10; ++i) {
            std::string file_id = "file_" + std::to_string(i);
            auto file = client.readFile("/dataset", file_id);
            if (file) {
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }

    std::cout << "\nResults:\n";
    std::cout << "  Total Reads: " << client.getFileReadCount() << "\n";
    std::cout << "  Cache Hits: " << client.getCacheHitCount() << "\n";
    std::cout << "  Cache Misses: " << client.getCacheMissCount() << "\n";
    std::cout << "  Cache Hit Rate: " << std::fixed << std::setprecision(1) 
              << (client.getCacheHitRate() * 100.0) << "%\n";
    std::cout << "  Token Validations: " << client.getTokenValidationCount() << "\n";
}

// Scenario 2: Multiple Clients Concurrent Reads
void scenario_multi_client_concurrent_reads() {
    std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ Scenario 2: Multiple Clients - Concurrent File Reads          ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

    NVMeOFServer server;
    server.initialize();
    server.createDirectory("/shared", "/shared");

    // Create shared dataset
    for (int i = 0; i < 5; ++i) {
        std::string file_id = "shared_file_" + std::to_string(i);
        server.createFile("/shared", file_id, "/shared/" + file_id, (i + 1) * 512 * 1024);
    }

    // Create 4 clients
    std::vector<std::unique_ptr<ClientNode>> clients;
    for (int i = 0; i < 4; ++i) {
        auto client = std::make_unique<ClientNode>("client_" + std::to_string(i), &server);
        client->initialize();
        clients.push_back(std::move(client));
    }

    // Each client reads all shared files multiple times
    for (int round = 0; round < 3; ++round) {
        std::cout << "Round " << (round + 1) << ": ";
        for (size_t c = 0; c < clients.size(); ++c) {
            for (int f = 0; f < 5; ++f) {
                std::string file_id = "shared_file_" + std::to_string(f);
                clients[c]->readFile("/shared", file_id);
            }
            std::cout << "C";
        }
        std::cout << "\n";
    }

    std::cout << "\nResults:\n";
    for (size_t i = 0; i < clients.size(); ++i) {
        std::cout << "\n[Client " << i << "]\n";
        std::cout << "  Reads: " << clients[i]->getFileReadCount();
        std::cout << " | Hit Rate: " << std::fixed << std::setprecision(1) 
                  << (clients[i]->getCacheHitRate() * 100.0) << "%\n";
    }
}

// Scenario 3: Directory Changes - Version Counter Tracking
void scenario_directory_changes() {
    std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ Scenario 3: Directory Changes - Version Counter Tracking      ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

    NVMeOFServer server;
    server.initialize();
    server.createDirectory("/projects", "/projects");

    // Client pre-caches directory
    ClientNode client("client_0", &server);
    client.initialize();

    auto dir1 = client.listDirectory("/projects");
    std::cout << "Initial directory list: " << dir1->files.size() << " files\n";
    std::cout << "Directory version: " << dir1->cached_counter.getValue() << "\n";

    // Add files to server
    std::cout << "\nAdding 3 files to server...\n";
    server.createFile("/projects", "project_1", "/projects/project_1", 1024);
    server.createFile("/projects", "project_2", "/projects/project_2", 2048);
    server.createFile("/projects", "project_3", "/projects/project_3", 4096);

    // Client re-lists directory
    auto dir2 = client.listDirectory("/projects");
    std::cout << "Updated directory list: " << dir2->files.size() << " files\n";
    std::cout << "Directory version: " << dir2->cached_counter.getValue() << "\n";

    std::cout << "\nDirectory counter increment count on server: " 
              << server.getDirectoryCounterIncCount() << "\n";
}

// Scenario 4: Bloom Filter - Change Detection without Full Refresh
void scenario_bloom_filter_validation() {
    std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ Scenario 4: Bloom Filter - Efficient Change Detection         ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

    NVMeOFServer server;
    server.initialize();
    server.createDirectory("/archive", "/archive");

    // Add initial files
    for (int i = 0; i < 20; ++i) {
        server.createFile("/archive", "archive_" + std::to_string(i), 
                         "/archive/archive_" + std::to_string(i), (i + 1) * 100);
    }

    // Get Bloom filter
    auto bloom = server.getDirectoryBloomFilter("/archive");
    std::cout << "Bloom filter size: " << bloom.getSize() << " bits\n";
    std::cout << "Bloom filter population: " << bloom.getPopcount() << " bits set\n";
    std::cout << "False positive rate estimate: " 
              << std::fixed << std::setprecision(4) 
              << (bloom.estimateFalsePositiveRate() * 100.0) << "%\n";

    // Test membership
    std::cout << "\nMembership tests:\n";
    std::cout << "  archive_5 in filter: " << (bloom.mightContain("archive_5") ? "YES" : "NO") << "\n";
    std::cout << "  archive_19 in filter: " << (bloom.mightContain("archive_19") ? "YES" : "NO") << "\n";
    std::cout << "  nonexistent_file in filter: " 
              << (bloom.mightContain("nonexistent_file") ? "YES (FP)" : "NO") << "\n";
}

// Scenario 5: WORM Semantics - Write-Once-Read-Many
void scenario_worm_semantics() {
    std::cout << "\n╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║ Scenario 5: WORM Semantics - Write-Once-Read-Many             ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n\n";

    NVMeOFServer server;
    server.initialize();
    server.createDirectory("/immutable", "/immutable");

    // Create WORM file
    server.createFile("/immutable", "immutable_data", "/immutable/immutable_data", 1024);
    std::cout << "Created WORM file: immutable_data\n";

    // Try to update WORM file (should fail)
    bool update_result = server.updateFile("/immutable", "immutable_data", 2048);
    std::cout << "Attempted update: " << (update_result ? "SUCCESS" : "FAILED (expected)") << "\n";

    // Client can read multiple times
    ClientNode client("client_0", &server);
    client.initialize();

    std::cout << "\nMultiple client reads:\n";
    for (int i = 0; i < 5; ++i) {
        auto file = client.readFile("/immutable", "immutable_data");
        if (file) {
            std::cout << "  Read " << (i + 1) << ": " << file->file_size << " bytes\n";
        }
    }

    std::cout << "Token validations performed: " << client.getTokenValidationCount() << "\n";
}

int main() {
    std::cout << "╔══════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║  NVMe-over-Fabrics Storage Simulation - Advanced Scenarios      ║\n";
    std::cout << "║  Research-based validation and performance analysis            ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════════╝\n";

    try {
        scenario_single_client_repeated_reads();
        scenario_multi_client_concurrent_reads();
        scenario_directory_changes();
        scenario_bloom_filter_validation();
        scenario_worm_semantics();

        std::cout << "\n╔══════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║ All Scenarios Completed Successfully                           ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════════════╝\n\n";

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\nError: " << e.what() << "\n";
        return 1;
    }
}
