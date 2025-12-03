#include "directory_counter.h"
#include <sstream>

DirectoryVersionCounter::DirectoryVersionCounter() 
    : counter_value_(0), last_update_time_(std::chrono::steady_clock::now()) {}

DirectoryVersionCounter::DirectoryVersionCounter(CounterValue value) 
    : counter_value_(value), last_update_time_(std::chrono::steady_clock::now()) {}

void DirectoryVersionCounter::increment() {
    ++counter_value_;
    last_update_time_ = std::chrono::steady_clock::now();
}

bool DirectoryVersionCounter::matches(const DirectoryVersionCounter& other) const {
    return counter_value_ == other.counter_value_;
}

uint64_t DirectoryVersionCounter::getAgeMs() const {
    auto now = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - last_update_time_);
    return duration.count();
}

std::string DirectoryVersionCounter::toString() const {
    std::ostringstream oss;
    oss << "DirCounter(v=" << counter_value_ << ", age=" << getAgeMs() << "ms)";
    return oss.str();
}
