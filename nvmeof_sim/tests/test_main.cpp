#include "validity_token.h"
#include "directory_counter.h"
#include "bloom_filter.h"
#include "storage_metadata.h"
#include "nvmeof_server.h"
#include "client_node.h"
#include <iostream>
#include <cassert>

void testValidityToken() {
    std::cout << "Testing ValidityToken...\n";
    
    ValidityToken token1;
    ValidityToken token2(token1.getValue());
    
    assert(token1.matches(token2));
    std::cout << "  ✓ Token matching works\n";
    
    token1.increment();
    assert(!token1.matches(token2));
    std::cout << "  ✓ Token increment invalidates cache\n";
}

void testBloomFilter() {
    std::cout << "Testing BloomFilter...\n";
    
    BloomFilter filter(512, 3);
    
    filter.insert("file1");
    filter.insert("file2");
    filter.insert("file3");
    
    assert(filter.mightContain("file1"));
    assert(filter.mightContain("file2"));
    assert(filter.mightContain("file3"));
    std::cout << "  ✓ Bloom filter contains inserted elements\n";
    
    // This might be a false positive, but should be rare
    assert(!filter.mightContain("nonexistent_file_xyz_123"));
    std::cout << "  ✓ Bloom filter correctly rejects absent element\n";
}

void testDirectoryCounter() {
    std::cout << "Testing DirectoryVersionCounter...\n";
    
    DirectoryVersionCounter counter1;
    DirectoryVersionCounter counter2(counter1.getValue());
    
    assert(counter1.matches(counter2));
    std::cout << "  ✓ Directory counter matching works\n";
    
    counter1.increment();
    assert(!counter1.matches(counter2));
    std::cout << "  ✓ Directory counter increment works\n";
}

void testServer() {
    std::cout << "Testing NVMeOFServer...\n";
    
    NVMeOFServer server;
    server.initialize();
    
    server.createDirectory("/test", "/test");
    server.createFile("/test", "file1", "/test/file1", 1024);
    
    assert(server.getTotalFiles() == 1);
    assert(server.getTotalDirectories() == 2);  // "/" and "/test"
    std::cout << "  ✓ File and directory creation works\n";
    
    auto token1 = server.getFileToken("/test", "file1");
    auto token2 = server.getFileToken("/test", "file1");
    assert(token1.matches(token2));
    std::cout << "  ✓ Token retrieval is consistent\n";
}

void testClient() {
    std::cout << "Testing ClientNode...\n";
    
    NVMeOFServer server;
    server.initialize();
    server.createDirectory("/data", "/data");
    server.createFile("/data", "file1", "/data/file1", 1024);
    server.createFile("/data", "file2", "/data/file2", 2048);
    
    ClientNode client("test_client", &server);
    client.initialize();
    
    // First read - should refresh cache
    auto file1 = client.readFile("/data", "file1");
    assert(file1 != nullptr);
    std::cout << "  ✓ First file read succeeds\n";
    
    // Second read from same file should be cache hit
    auto file1_again = client.readFile("/data", "file1");
    assert(file1_again != nullptr);
    assert(client.getCacheHitCount() > 0);
    std::cout << "  ✓ Cached file read triggers cache hit\n";
    
    // Directory listing
    auto dir = client.listDirectory("/data");
    assert(dir != nullptr);
    assert(dir->files.size() >= 1);
    std::cout << "  ✓ Directory listing works\n";
}

int main() {
    std::cout << "NVMe-oF Simulation Unit Tests\n";
    std::cout << "============================\n\n";
    
    try {
        testValidityToken();
        testBloomFilter();
        testDirectoryCounter();
        testServer();
        testClient();
        
        std::cout << "\n✓ All tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n✗ Test failed: " << e.what() << "\n";
        return 1;
    }
}
