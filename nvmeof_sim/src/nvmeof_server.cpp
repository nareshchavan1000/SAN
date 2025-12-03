#include "nvmeof_server.h"
#include <iostream>
#include <algorithm>

NVMeOFServer::NVMeOFServer() 
    : token_update_count_(0), dir_counter_inc_count_(0) {}

void NVMeOFServer::initialize() {
    // Create root directory
    DirectoryMetadata root_dir("/");
    root_dir.dir_id = "/";
    metadata_table_.addDirectory(root_dir);
}

bool NVMeOFServer::createFile(const std::string& dir_id, const std::string& file_id,
                               const std::string& file_path, uint64_t file_size) {
    auto dir = metadata_table_.getDirectory(dir_id);
    if (!dir) {
        return false;  // Directory not found
    }

    if (dir->hasFile(file_id)) {
        return false;  // File already exists
    }

    FileMetadata file(file_id, file_path, file_size, true);  // WORM=true by default
    file.creation_time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    file.last_modified_ms = file.creation_time_ms;

    return metadata_table_.addFile(dir_id, file);
}

bool NVMeOFServer::deleteFile(const std::string& dir_id, const std::string& file_id) {
    return metadata_table_.removeFile(dir_id, file_id);
}

bool NVMeOFServer::createDirectory(const std::string& dir_id, const std::string& dir_path) {
    DirectoryMetadata new_dir(dir_path);
    new_dir.dir_id = dir_id;
    return metadata_table_.addDirectory(new_dir);
}

std::vector<std::string> NVMeOFServer::listDirectories() const {
    return metadata_table_.listDirectories();
}

ValidityToken NVMeOFServer::getFileToken(const std::string& dir_id, const std::string& file_id) {
    auto file = metadata_table_.getFile(dir_id, file_id);
    if (!file) {
        return ValidityToken();
    }
    return file->validity_token;
}

bool NVMeOFServer::validateToken(const std::string& dir_id, const std::string& file_id,
                                   const ValidityToken& client_token) {
    auto server_token = getFileToken(dir_id, file_id);
    return server_token.matches(client_token);
}

DirectoryVersionCounter NVMeOFServer::getDirectoryVersion(const std::string& dir_id) {
    return metadata_table_.getDirectoryCounter(dir_id);
}

std::vector<std::string> NVMeOFServer::listDirectoryFiles(const std::string& dir_id) {
    auto dir = metadata_table_.getDirectory(dir_id);
    if (!dir) {
        return {};
    }
    return dir->getFileIds();
}

BloomFilter NVMeOFServer::getDirectoryBloomFilter(const std::string& dir_id) {
    return metadata_table_.getDirectoryBloomFilter(dir_id);
}

bool NVMeOFServer::bloomFilterMightContainFile(const std::string& dir_id, const std::string& file_id) {
    auto filter = getDirectoryBloomFilter(dir_id);
    return filter.mightContain(file_id);
}

bool NVMeOFServer::updateFile(const std::string& dir_id, const std::string& file_id, uint64_t new_size) {
    auto file = metadata_table_.getFile(dir_id, file_id);
    if (!file) {
        return false;
    }

    // WORM check: if WORM flag is set, don't allow updates
    if (file->is_worm) {
        return false;  // Cannot update WORM files
    }

    file->file_size = new_size;
    file->last_modified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    // Invalidate token on update
    file->validity_token.increment();
    ++token_update_count_;

    return true;
}

const FileMetadata* NVMeOFServer::readFile(const std::string& dir_id, const std::string& file_id) {
    return metadata_table_.getFile(dir_id, file_id);
}

size_t NVMeOFServer::getTotalFiles() const {
    return metadata_table_.getTotalFiles();
}

size_t NVMeOFServer::getTotalDirectories() const {
    return metadata_table_.getTotalDirectories();
}
