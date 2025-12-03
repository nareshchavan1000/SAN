#include "nvmeof_server.h"
#include "client_node.h"
#include "metrics.h"
#include <iostream>
#include <vector>
#include <memory>

int main() {
    std::cout << "NVMe-over-Fabrics Storage Simulation\n";
    std::cout << "=====================================\n\n";

    // Initialize server
    NVMeOFServer server;
    server.initialize();
    std::cout << "[Server] Initialized\n";

    // Create storage structure
    server.createDirectory("/data", "/data");
    std::cout << "[Server] Created directory /data\n";

    // Add files
    server.createFile("/data", "file1", "/data/file1", 1024 * 1024);
    server.createFile("/data", "file2", "/data/file2", 2048 * 1024);
    server.createFile("/data", "file3", "/data/file3", 512 * 1024);
    std::cout << "[Server] Created 3 files\n";
    std::cout << "[Server] Total files: " << server.getTotalFiles() << "\n";
    std::cout << "[Server] Total directories: " << server.getTotalDirectories() << "\n\n";

    // Create client nodes
    std::vector<std::unique_ptr<ClientNode>> clients;
    int num_clients = 3;
    for (int i = 0; i < num_clients; ++i) {
        auto client = std::make_unique<ClientNode>("client_" + std::to_string(i), &server);
        client->initialize();
        clients.push_back(std::move(client));
    }
    std::cout << "[Simulation] Created " << num_clients << " client nodes\n\n";

    // Simulate workload: clients read files
    std::cout << "--- Workload: File Reads ---\n";
    
    // First round: all clients read all files (cache misses)
    for (size_t i = 0; i < clients.size(); ++i) {
        std::cout << "\n[Client " << i << "] Reading files...\n";
        
        auto file1 = clients[i]->readFile("/data", "file1");
        if (file1) {
            std::cout << "  ✓ Read file1: " << file1->file_size << " bytes\n";
        }

        auto file2 = clients[i]->readFile("/data", "file2");
        if (file2) {
            std::cout << "  ✓ Read file2: " << file2->file_size << " bytes\n";
        }

        auto file3 = clients[i]->readFile("/data", "file3");
        if (file3) {
            std::cout << "  ✓ Read file3: " << file3->file_size << " bytes\n";
        }
    }

    // Second round: all clients read files again (cache hits expected)
    std::cout << "\n--- Second Round: Cached Reads ---\n";
    for (size_t i = 0; i < clients.size(); ++i) {
        std::cout << "\n[Client " << i << "] Reading cached files...\n";
        
        clients[i]->readFile("/data", "file1");
        clients[i]->readFile("/data", "file2");
        clients[i]->readFile("/data", "file3");
    }

    // Test directory listing
    std::cout << "\n--- Directory Operations ---\n";
    for (size_t i = 0; i < clients.size(); ++i) {
        auto dir = clients[i]->listDirectory("/data");
        if (dir) {
            std::cout << "[Client " << i << "] Directory /data has " << dir->files.size() 
                      << " files (cached)\n";
        }
    }

    // Print metrics
    std::cout << "\n--- Performance Metrics ---\n";
    for (size_t i = 0; i < clients.size(); ++i) {
        std::cout << "\n[Client " << i << "]\n";
        std::cout << "  File Reads: " << clients[i]->getFileReadCount() << "\n";
        std::cout << "  Cache Hits: " << clients[i]->getCacheHitCount() << "\n";
        std::cout << "  Cache Misses: " << clients[i]->getCacheMissCount() << "\n";
        std::cout << "  Cache Hit Rate: " << (clients[i]->getCacheHitRate() * 100.0) << "%\n";
        std::cout << "  Token Validations: " << clients[i]->getTokenValidationCount() << "\n";
        std::cout << "  Bloom Filter Queries: " << clients[i]->getBloomFilterQueryCount() << "\n";
        std::cout << "  Cached Files: " << clients[i]->getCachedFileCount() << "\n";
        std::cout << "  Cached Directories: " << clients[i]->getCachedDirectoryCount() << "\n";
    }

    std::cout << "\n[Server]\n";
    std::cout << "  Token Updates: " << server.getTokenUpdateCount() << "\n";
    std::cout << "  Directory Counter Increments: " << server.getDirectoryCounterIncCount() << "\n";

    std::cout << "\n--- Simulation Complete ---\n";
    return 0;
}
