#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include "validity_token.h"
#include "directory_counter.h"
#include "bloom_filter.h"
#include <string>
#include <vector>
#include <cstdint>

/**
 * Communication protocols for NVMe-oF client-server interactions.
 * Defines request/response messages for:
 * - Token validation queries
 * - Directory metadata synchronization
 * - Bloom filter updates
 * - Cache invalidation
 */

// Message types
enum class MessageType : uint8_t {
    GET_FILE_TOKEN = 1,
    GET_DIR_VERSION = 2,
    GET_DIR_BLOOM_FILTER = 3,
    LIST_DIRECTORY = 4,
    VALIDATE_TOKEN = 5,
    INVALIDATE_CACHE = 6
};

// Request/Response structures would go here in a real implementation
// For simulation purposes, we keep this minimal

class CommunicationManager {
public:
    CommunicationManager() = default;
    ~CommunicationManager() = default;

    // Request metrics
    uint64_t getTotalRequests() const { return total_requests_; }
    uint64_t getTotalResponses() const { return total_responses_; }
    uint64_t getTotalDataTransferred() const { return total_data_bytes_; }

    // Record a request
    void recordRequest(MessageType type, size_t data_size);

private:
    uint64_t total_requests_;
    uint64_t total_responses_;
    uint64_t total_data_bytes_;
};

#endif // COMMUNICATION_H
