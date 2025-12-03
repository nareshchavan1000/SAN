#ifndef DIRECTORY_COUNTER_H
#define DIRECTORY_COUNTER_H

#include <cstdint>
#include <string>
#include <chrono>

/**
 * DirectoryVersionCounter: Tracks directory metadata changes.
 * Each directory maintains a version counter that increments whenever:
 * - A file is added to the directory
 * - A file is removed from the directory
 * - Directory metadata is modified
 *
 * Clients cache directory listings with the version counter and compare
 * against the server's current counter before using cached metadata.
 */
class DirectoryVersionCounter {
public:
    using CounterValue = uint64_t;

    DirectoryVersionCounter();
    explicit DirectoryVersionCounter(CounterValue value);

    // Get current counter value
    CounterValue getValue() const { return counter_value_; }

    // Increment counter (called on directory modification)
    void increment();

    // Check if this counter matches another
    bool matches(const DirectoryVersionCounter& other) const;

    // Add N to counter
    void add(CounterValue delta) { counter_value_ += delta; }

    // Get counter age in milliseconds
    uint64_t getAgeMs() const;

    // String representation for logging
    std::string toString() const;

private:
    CounterValue counter_value_;
    std::chrono::steady_clock::time_point last_update_time_;
};

#endif // DIRECTORY_COUNTER_H
