#ifndef CLIENT_NODE_H
#define CLIENT_NODE_H

#include "validity_token.h"
#include "directory_counter.h"
#include "bloom_filter.h"
#include <string>
#include <map>
#include <memory>
#include <cstdint>

// Forward declaration
class NVMeOFServer;

/**
 * CachedFileEntry: Local cache entry for a file on a client node.
 * Stores file metadata along with the last-known validity token.
 */
struct CachedFileEntry {
    std::string file_id;
    std::string file_path;
    uint64_t file_size;
    ValidityToken cached_token;
    uint64_t cache_time_ms;
    bool is_valid;

    CachedFileEntry() : file_size(0), cache_time_ms(0), is_valid(false) {}

    std::string toString() const;
};

/**
 * CachedDirectoryEntry: Local cache entry for a directory on a client node.
 * Stores directory listing and metadata along with the last-known version counter.
 */
struct CachedDirectoryEntry {
    std::string dir_id;
    std::string dir_path;
    DirectoryVersionCounter cached_counter;
    BloomFilter cached_filter;
    std::map<std::string, CachedFileEntry> files;
    uint64_t cache_time_ms;
    bool is_valid;

    CachedDirectoryEntry() : cached_filter(1024, 3), cache_time_ms(0), is_valid(false) {}

    std::string toString() const;
};

/**
 * ClientNode: Represents a compute node reading from NVMe-oF storage.
 * 
 * Responsibilities:
 * - Maintain local cache of files and directory metadata
 * - Validate cached data using tokens and version counters
 * - Query server for token updates and metadata changes
 * - Use Bloom filters for efficient change detection
 * - Collect metrics on cache hits/misses
 */
class ClientNode {
public:
    explicit ClientNode(const std::string& node_id, NVMeOFServer* server);
    ~ClientNode() = default;

    // Cache initialization
    void initialize();

    // File access
    const CachedFileEntry* readFile(const std::string& dir_id, const std::string& file_id);
    bool isCachedFileValid(const std::string& dir_id, const std::string& file_id);

    // Directory access
    const CachedDirectoryEntry* listDirectory(const std::string& dir_id);
    bool isCachedDirectoryValid(const std::string& dir_id);

    // Validation methods
    bool validateFileToken(const std::string& dir_id, const std::string& file_id);
    bool validateDirectoryVersion(const std::string& dir_id);
    bool checkBloomFilterForChanges(const std::string& dir_id);

    // Cache management
    void invalidateFile(const std::string& dir_id, const std::string& file_id);
    void invalidateDirectory(const std::string& dir_id);
    void clearCache();

    // Refresh methods
    void refreshFileCache(const std::string& dir_id, const std::string& file_id);
    void refreshDirectoryCache(const std::string& dir_id);

    // Statistics and metrics
    uint64_t getFileReadCount() const { return file_read_count_; }
    uint64_t getCacheHitCount() const { return cache_hit_count_; }
    uint64_t getCacheMissCount() const { return cache_miss_count_; }
    uint64_t getTokenValidationCount() const { return token_validation_count_; }
    uint64_t getBloomFilterQueryCount() const { return bloom_filter_query_count_; }
    double getCacheHitRate() const;
    size_t getCachedFileCount() const;
    size_t getCachedDirectoryCount() const;

private:
    std::string node_id_;
    NVMeOFServer* server_;  // Pointer to server for queries

    std::map<std::string, CachedDirectoryEntry> cached_directories_;  // dir_id -> CachedDirectoryEntry

    // Metrics
    uint64_t file_read_count_;
    uint64_t cache_hit_count_;
    uint64_t cache_miss_count_;
    uint64_t token_validation_count_;
    uint64_t bloom_filter_query_count_;
};

#endif // CLIENT_NODE_H
