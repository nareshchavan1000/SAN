#include "communication.h"

void CommunicationManager::recordRequest(MessageType type, size_t data_size) {
    ++total_requests_;
    total_data_bytes_ += data_size;
}
