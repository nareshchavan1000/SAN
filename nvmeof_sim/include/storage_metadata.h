#ifndef STORAGE_METADATA_H
#define STORAGE_METADATA_H

#include "validity_token.h"
#include "directory_counter.h"
#include "bloom_filter.h"
#include <string>
#include <cstdint>
#include <map>
#include <vector>
#include <memory>

/**
 * FileMetadata: Metadata for a single file on the NVMe storage node.
 * Includes file identifier, size, validity token, and WORM flags.
 */
struct FileMetadata {
    std::string file_id;
    std::string file_path;
    uint64_t file_size;
    ValidityToken validity_token;
    bool is_worm;  // Write-Once-Read-Many flag
    uint64_t creation_time_ms;
    uint64_t last_modified_ms;

    FileMetadata() : is_worm(false), file_size(0), creation_time_ms(0), last_modified_ms(0) {}
    
    FileMetadata(const std::string& id, const std::string& path, 
                 uint64_t size, bool worm = true)
        : file_id(id), file_path(path), file_size(size), is_worm(worm),
          creation_time_ms(0), last_modified_ms(0) {}
};

/**
 * DirectoryMetadata: Metadata for a directory on the NVMe storage node.
 * Includes directory path, version counter, and Bloom filter of file names.
 */
struct DirectoryMetadata {
    std::string dir_id;
    std::string dir_path;
    DirectoryVersionCounter version_counter;
    BloomFilter file_name_filter;
    std::map<std::string, FileMetadata> files;  // Map of file_id -> FileMetadata
    uint64_t last_modified_ms;

    DirectoryMetadata();
    explicit DirectoryMetadata(const std::string& path);

    // Add file to directory
    void addFile(const FileMetadata& file);

    // Remove file from directory
    void removeFile(const std::string& file_id);

    // Update Bloom filter with current file names
    void updateBloomFilter();

    // Get list of all file IDs
    std::vector<std::string> getFileIds() const;

    // Check if file exists
    bool hasFile(const std::string& file_id) const;
};

/**
 * StorageMetadataTable: Central metadata repository on the NVMe storage node.
 * Maintains all file and directory metadata, validity tokens, and version counters.
 */
class StorageMetadataTable {
public:
    StorageMetadataTable();

    // File operations
    bool addFile(const std::string& dir_id, const FileMetadata& file);
    bool removeFile(const std::string& dir_id, const std::string& file_id);
    FileMetadata* getFile(const std::string& dir_id, const std::string& file_id);
    const FileMetadata* getFile(const std::string& dir_id, const std::string& file_id) const;

    // Directory operations
    bool addDirectory(const DirectoryMetadata& dir);
    DirectoryMetadata* getDirectory(const std::string& dir_id);
    const DirectoryMetadata* getDirectory(const std::string& dir_id) const;
    std::vector<std::string> listDirectories() const;

    // Token operations
    ValidityToken getFileToken(const std::string& dir_id, const std::string& file_id) const;
    void updateFileToken(const std::string& dir_id, const std::string& file_id);

    // Directory counter operations
    DirectoryVersionCounter getDirectoryCounter(const std::string& dir_id) const;
    void incrementDirectoryCounter(const std::string& dir_id);

    // Bloom filter operations
    BloomFilter getDirectoryBloomFilter(const std::string& dir_id) const;
    void updateDirectoryBloomFilter(const std::string& dir_id);

    // Statistics
    size_t getTotalFiles() const;
    size_t getTotalDirectories() const;

private:
    std::map<std::string, DirectoryMetadata> directories_;  // dir_id -> DirectoryMetadata
};

#endif // STORAGE_METADATA_H
