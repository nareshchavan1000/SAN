#ifndef VALIDITY_TOKEN_H
#define VALIDITY_TOKEN_H

#include <cstdint>
#include <string>
#include <chrono>

/**
 * ValidityToken: Lightweight per-file version identifier for cache validation.
 * Each file on the NVMe storage node has a unique validity token that changes
 * whenever the file is updated. Clients compare cached tokens with server tokens
 * to determine if their cached copy is still valid.
 */
class ValidityToken {
public:
    using TokenValue = uint64_t;

    ValidityToken();
    explicit ValidityToken(TokenValue value);

    // Get the current token value
    TokenValue getValue() const { return token_value_; }

    // Increment token (called on file update)
    void increment();

    // Check if this token matches another
    bool matches(const ValidityToken& other) const;

    // Get token age in milliseconds
    uint64_t getAgeMs() const;

    // Reset token with new timestamp
    void reset();

    // String representation for logging
    std::string toString() const;

private:
    TokenValue token_value_;
    std::chrono::steady_clock::time_point creation_time_;
};

#endif // VALIDITY_TOKEN_H
