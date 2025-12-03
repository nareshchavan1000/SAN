#ifndef NVMEOF_SERVER_H
#define NVMEOF_SERVER_H

#include "storage_metadata.h"
#include <string>
#include <map>
#include <vector>
#include <memory>
#include <cstdint>

/**
 * NVMeOFServer: NVMe-over-Fabrics storage server.
 * 
 * Responsibilities:
 * - Maintain central metadata repository (StorageMetadataTable)
 * - Track validity tokens for each file
 * - Manage directory version counters
 * - Generate and update Bloom filters for directories
 * - Handle client requests for token validation and metadata queries
 * - Enforce WORM semantics for immutable data
 */
class NVMeOFServer {
public:
    NVMeOFServer();
    ~NVMeOFServer() = default;

    // Initialization
    void initialize();

    // File management
    bool createFile(const std::string& dir_id, const std::string& file_id,
                   const std::string& file_path, uint64_t file_size);
    bool deleteFile(const std::string& dir_id, const std::string& file_id);

    // Directory management
    bool createDirectory(const std::string& dir_id, const std::string& dir_path);
    std::vector<std::string> listDirectories() const;

    // Token queries
    ValidityToken getFileToken(const std::string& dir_id, const std::string& file_id);
    bool validateToken(const std::string& dir_id, const std::string& file_id,
                      const ValidityToken& client_token);

    // Directory metadata queries
    DirectoryVersionCounter getDirectoryVersion(const std::string& dir_id);
    std::vector<std::string> listDirectoryFiles(const std::string& dir_id);

    // Bloom filter queries
    BloomFilter getDirectoryBloomFilter(const std::string& dir_id);
    bool bloomFilterMightContainFile(const std::string& dir_id, const std::string& file_id);

    // File update (invalidates token)
    bool updateFile(const std::string& dir_id, const std::string& file_id, uint64_t new_size);

    // File read (returns metadata if valid)
    const FileMetadata* readFile(const std::string& dir_id, const std::string& file_id);

    // Statistics
    size_t getTotalFiles() const;
    size_t getTotalDirectories() const;
    uint64_t getTokenUpdateCount() const { return token_update_count_; }
    uint64_t getDirectoryCounterIncCount() const { return dir_counter_inc_count_; }

private:
    StorageMetadataTable metadata_table_;
    uint64_t token_update_count_;
    uint64_t dir_counter_inc_count_;
};

#endif // NVMEOF_SERVER_H
