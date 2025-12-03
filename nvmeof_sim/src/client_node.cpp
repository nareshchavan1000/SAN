#include "client_node.h"
#include "nvmeof_server.h"
#include <sstream>
#include <algorithm>

// CachedFileEntry implementations
std::string CachedFileEntry::toString() const {
    std::ostringstream oss;
    oss << "CachedFile(id=" << file_id << ", size=" << file_size 
        << ", valid=" << is_valid << ", " << cached_token.toString() << ")";
    return oss.str();
}

// CachedDirectoryEntry implementations
std::string CachedDirectoryEntry::toString() const {
    std::ostringstream oss;
    oss << "CachedDir(id=" << dir_id << ", files=" << files.size() 
        << ", valid=" << is_valid << ", " << cached_counter.toString() << ")";
    return oss.str();
}

// ClientNode implementations
ClientNode::ClientNode(const std::string& node_id, NVMeOFServer* server)
    : node_id_(node_id), server_(server),
      file_read_count_(0), cache_hit_count_(0), cache_miss_count_(0),
      token_validation_count_(0), bloom_filter_query_count_(0) {}

void ClientNode::initialize() {
    // Pre-populate cache with root directory from server
    if (server_) {
        auto server_filter = server_->getDirectoryBloomFilter("/");
        auto server_counter = server_->getDirectoryVersion("/");

        CachedDirectoryEntry cached_root;
        cached_root.dir_id = "/";
        cached_root.dir_path = "/";
        cached_root.cached_counter = server_counter;
        cached_root.cached_filter = server_filter;
        cached_root.cache_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        cached_root.is_valid = true;

        cached_directories_["/"] = cached_root;
    }
}

const CachedFileEntry* ClientNode::readFile(const std::string& dir_id, const std::string& file_id) {
    ++file_read_count_;

    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        // Directory not cached, fetch it
        refreshDirectoryCache(dir_id);
        dir_it = cached_directories_.find(dir_id);
        if (dir_it == cached_directories_.end()) {
            ++cache_miss_count_;
            return nullptr;  // Directory doesn't exist
        }
    }

    auto& cached_dir = dir_it->second;

    // Check if file is in cache
    auto file_it = cached_dir.files.find(file_id);
    if (file_it != cached_dir.files.end() && file_it->second.is_valid) {
        // File is cached, validate it
        if (validateFileToken(dir_id, file_id)) {
            ++cache_hit_count_;
            return &file_it->second;
        } else {
            // Token mismatch, invalidate and refresh
            invalidateFile(dir_id, file_id);
            refreshFileCache(dir_id, file_id);
        }
    }

    // File not cached or invalid
    refreshFileCache(dir_id, file_id);
    ++cache_miss_count_;

    auto file_it2 = cached_dir.files.find(file_id);
    if (file_it2 != cached_dir.files.end() && file_it2->second.is_valid) {
        return &file_it2->second;
    }
    return nullptr;
}

bool ClientNode::isCachedFileValid(const std::string& dir_id, const std::string& file_id) {
    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        return false;
    }

    auto file_it = dir_it->second.files.find(file_id);
    if (file_it == dir_it->second.files.end()) {
        return false;
    }

    return file_it->second.is_valid && validateFileToken(dir_id, file_id);
}

const CachedDirectoryEntry* ClientNode::listDirectory(const std::string& dir_id) {
    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        // Directory not cached, fetch it
        refreshDirectoryCache(dir_id);
        dir_it = cached_directories_.find(dir_id);
        if (dir_it == cached_directories_.end()) {
            return nullptr;
        }
    }

    auto& cached_dir = dir_it->second;

    // Validate directory using version counter and Bloom filter
    if (!validateDirectoryVersion(dir_id)) {
        // Version mismatch, invalidate and refresh
        invalidateDirectory(dir_id);
        refreshDirectoryCache(dir_id);
    }

    return &cached_dir;
}

bool ClientNode::isCachedDirectoryValid(const std::string& dir_id) {
    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        return false;
    }

    return dir_it->second.is_valid && validateDirectoryVersion(dir_id);
}

bool ClientNode::validateFileToken(const std::string& dir_id, const std::string& file_id) {
    ++token_validation_count_;

    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        return false;
    }

    auto file_it = dir_it->second.files.find(file_id);
    if (file_it == dir_it->second.files.end()) {
        return false;
    }

    if (!server_) {
        return false;
    }

    // Query server for current token
    auto server_token = server_->getFileToken(dir_id, file_id);
    auto cached_token = file_it->second.cached_token;

    return server_token.matches(cached_token);
}

bool ClientNode::validateDirectoryVersion(const std::string& dir_id) {
    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        return false;
    }

    if (!server_) {
        return false;
    }

    // Query server for current directory counter
    auto server_counter = server_->getDirectoryVersion(dir_id);
    auto cached_counter = dir_it->second.cached_counter;

    return server_counter.matches(cached_counter);
}

bool ClientNode::checkBloomFilterForChanges(const std::string& dir_id) {
    ++bloom_filter_query_count_;

    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        return true;  // Directory not cached, assume changes
    }

    if (!server_) {
        return true;
    }

    // Get current Bloom filter from server
    auto server_filter = server_->getDirectoryBloomFilter(dir_id);
    auto cached_filter = dir_it->second.cached_filter;

    // Check if any files in cached directory might be missing in server filter
    for (const auto& [file_id, _] : dir_it->second.files) {
        if (!server_filter.mightContain(file_id)) {
            return true;  // File likely deleted
        }
    }

    return false;  // No obvious changes detected
}

void ClientNode::invalidateFile(const std::string& dir_id, const std::string& file_id) {
    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it != cached_directories_.end()) {
        auto file_it = dir_it->second.files.find(file_id);
        if (file_it != dir_it->second.files.end()) {
            file_it->second.is_valid = false;
        }
    }
}

void ClientNode::invalidateDirectory(const std::string& dir_id) {
    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it != cached_directories_.end()) {
        dir_it->second.is_valid = false;
        for (auto& [_, file] : dir_it->second.files) {
            file.is_valid = false;
        }
    }
}

void ClientNode::clearCache() {
    cached_directories_.clear();
}

void ClientNode::refreshFileCache(const std::string& dir_id, const std::string& file_id) {
    if (!server_) {
        return;
    }

    auto server_file = server_->readFile(dir_id, file_id);
    if (!server_file) {
        return;
    }

    auto dir_it = cached_directories_.find(dir_id);
    if (dir_it == cached_directories_.end()) {
        refreshDirectoryCache(dir_id);
        dir_it = cached_directories_.find(dir_id);
        if (dir_it == cached_directories_.end()) {
            return;
        }
    }

    CachedFileEntry cached_file;
    cached_file.file_id = server_file->file_id;
    cached_file.file_path = server_file->file_path;
    cached_file.file_size = server_file->file_size;
    cached_file.cached_token = server_file->validity_token;
    cached_file.cache_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    cached_file.is_valid = true;

    dir_it->second.files[file_id] = cached_file;
}

void ClientNode::refreshDirectoryCache(const std::string& dir_id) {
    if (!server_) {
        return;
    }

    // Get directory metadata from server
    auto server_counter = server_->getDirectoryVersion(dir_id);
    auto server_filter = server_->getDirectoryBloomFilter(dir_id);
    auto server_files = server_->listDirectoryFiles(dir_id);

    CachedDirectoryEntry cached_dir;
    cached_dir.dir_id = dir_id;
    cached_dir.dir_path = dir_id;
    cached_dir.cached_counter = server_counter;
    cached_dir.cached_filter = server_filter;
    cached_dir.cache_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    cached_dir.is_valid = true;

    // Populate files in cache
    for (const auto& file_id : server_files) {
        auto server_file = server_->readFile(dir_id, file_id);
        if (server_file) {
            CachedFileEntry cached_file;
            cached_file.file_id = server_file->file_id;
            cached_file.file_path = server_file->file_path;
            cached_file.file_size = server_file->file_size;
            cached_file.cached_token = server_file->validity_token;
            cached_file.cache_time_ms = cached_dir.cache_time_ms;
            cached_file.is_valid = true;
            cached_dir.files[file_id] = cached_file;
        }
    }

    cached_directories_[dir_id] = cached_dir;
}

double ClientNode::getCacheHitRate() const {
    if (file_read_count_ == 0) {
        return 0.0;
    }
    return static_cast<double>(cache_hit_count_) / file_read_count_;
}

size_t ClientNode::getCachedFileCount() const {
    size_t count = 0;
    for (const auto& [_, dir] : cached_directories_) {
        count += dir.files.size();
    }
    return count;
}

size_t ClientNode::getCachedDirectoryCount() const {
    return cached_directories_.size();
}
