#include "validity_token.h"
#include <sstream>
#include <iomanip>

ValidityToken::ValidityToken() 
    : token_value_(1), creation_time_(std::chrono::steady_clock::now()) {}

ValidityToken::ValidityToken(TokenValue value) 
    : token_value_(value), creation_time_(std::chrono::steady_clock::now()) {}

void ValidityToken::increment() {
    ++token_value_;
    creation_time_ = std::chrono::steady_clock::now();
}

bool ValidityToken::matches(const ValidityToken& other) const {
    return token_value_ == other.token_value_;
}

uint64_t ValidityToken::getAgeMs() const {
    auto now = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - creation_time_);
    return duration.count();
}

void ValidityToken::reset() {
    ++token_value_;
    creation_time_ = std::chrono::steady_clock::now();
}

std::string ValidityToken::toString() const {
    std::ostringstream oss;
    oss << "Token(0x" << std::hex << std::setw(16) << std::setfill('0') 
        << token_value_ << std::dec << ", age=" << getAgeMs() << "ms)";
    return oss.str();
}
