#include "storage_metadata.h"
#include <chrono>

// DirectoryMetadata implementations
DirectoryMetadata::DirectoryMetadata() 
    : version_counter(0), file_name_filter(1024, 3), last_modified_ms(0) {}

DirectoryMetadata::DirectoryMetadata(const std::string& path)
    : dir_path(path), version_counter(0), file_name_filter(1024, 3), last_modified_ms(0) {
    dir_id = path;  // Simplified: use path as ID
}

void DirectoryMetadata::addFile(const FileMetadata& file) {
    files[file.file_id] = file;
    version_counter.increment();
    file_name_filter.insert(file.file_id);
    last_modified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

void DirectoryMetadata::removeFile(const std::string& file_id) {
    files.erase(file_id);
    version_counter.increment();
    updateBloomFilter();  // Rebuild filter after removal
    last_modified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

void DirectoryMetadata::updateBloomFilter() {
    file_name_filter.clear();
    for (const auto& [file_id, _] : files) {
        file_name_filter.insert(file_id);
    }
}

std::vector<std::string> DirectoryMetadata::getFileIds() const {
    std::vector<std::string> ids;
    for (const auto& [file_id, _] : files) {
        ids.push_back(file_id);
    }
    return ids;
}

bool DirectoryMetadata::hasFile(const std::string& file_id) const {
    return files.find(file_id) != files.end();
}

// StorageMetadataTable implementations
StorageMetadataTable::StorageMetadataTable() {}

bool StorageMetadataTable::addFile(const std::string& dir_id, const FileMetadata& file) {
    auto it = directories_.find(dir_id);
    if (it == directories_.end()) {
        return false;  // Directory not found
    }
    it->second.addFile(file);
    return true;
}

bool StorageMetadataTable::removeFile(const std::string& dir_id, const std::string& file_id) {
    auto it = directories_.find(dir_id);
    if (it == directories_.end()) {
        return false;  // Directory not found
    }
    it->second.removeFile(file_id);
    return true;
}

FileMetadata* StorageMetadataTable::getFile(const std::string& dir_id, const std::string& file_id) {
    auto it = directories_.find(dir_id);
    if (it == directories_.end()) {
        return nullptr;
    }
    auto file_it = it->second.files.find(file_id);
    if (file_it == it->second.files.end()) {
        return nullptr;
    }
    return &file_it->second;
}

const FileMetadata* StorageMetadataTable::getFile(const std::string& dir_id, const std::string& file_id) const {
    auto it = directories_.find(dir_id);
    if (it == directories_.end()) {
        return nullptr;
    }
    auto file_it = it->second.files.find(file_id);
    if (file_it == it->second.files.end()) {
        return nullptr;
    }
    return &file_it->second;
}

bool StorageMetadataTable::addDirectory(const DirectoryMetadata& dir) {
    directories_[dir.dir_id] = dir;
    return true;
}

DirectoryMetadata* StorageMetadataTable::getDirectory(const std::string& dir_id) {
    auto it = directories_.find(dir_id);
    if (it == directories_.end()) {
        return nullptr;
    }
    return &it->second;
}

const DirectoryMetadata* StorageMetadataTable::getDirectory(const std::string& dir_id) const {
    auto it = directories_.find(dir_id);
    if (it == directories_.end()) {
        return nullptr;
    }
    return &it->second;
}

std::vector<std::string> StorageMetadataTable::listDirectories() const {
    std::vector<std::string> dir_ids;
    for (const auto& [dir_id, _] : directories_) {
        dir_ids.push_back(dir_id);
    }
    return dir_ids;
}

ValidityToken StorageMetadataTable::getFileToken(const std::string& dir_id, const std::string& file_id) const {
    auto file = getFile(dir_id, file_id);
    if (!file) {
        return ValidityToken();
    }
    return file->validity_token;
}

void StorageMetadataTable::updateFileToken(const std::string& dir_id, const std::string& file_id) {
    auto file = getFile(dir_id, file_id);
    if (file) {
        const_cast<FileMetadata*>(file)->validity_token.increment();
    }
}

DirectoryVersionCounter StorageMetadataTable::getDirectoryCounter(const std::string& dir_id) const {
    auto dir = getDirectory(dir_id);
    if (!dir) {
        return DirectoryVersionCounter();
    }
    return dir->version_counter;
}

void StorageMetadataTable::incrementDirectoryCounter(const std::string& dir_id) {
    auto dir = getDirectory(dir_id);
    if (dir) {
        dir->version_counter.increment();
    }
}

BloomFilter StorageMetadataTable::getDirectoryBloomFilter(const std::string& dir_id) const {
    auto dir = getDirectory(dir_id);
    if (!dir) {
        return BloomFilter();
    }
    return dir->file_name_filter;
}

void StorageMetadataTable::updateDirectoryBloomFilter(const std::string& dir_id) {
    auto dir = getDirectory(dir_id);
    if (dir) {
        dir->updateBloomFilter();
    }
}

size_t StorageMetadataTable::getTotalFiles() const {
    size_t count = 0;
    for (const auto& [_, dir] : directories_) {
        count += dir.files.size();
    }
    return count;
}

size_t StorageMetadataTable::getTotalDirectories() const {
    return directories_.size();
}
