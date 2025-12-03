#include "bloom_filter.h"
#include <algorithm>
#include <cstring>

BloomFilter::BloomFilter(size_t size, size_t num_hash_functions) 
    : bit_array_((size + 7) / 8, 0), num_hash_functions_(num_hash_functions) {}

void BloomFilter::insert(const std::string& element) {
    for (size_t i = 0; i < num_hash_functions_; ++i) {
        size_t pos = getHashPosition(element, i);
        size_t byte_idx = pos / 8;
        size_t bit_idx = pos % 8;
        bit_array_[byte_idx] |= (1 << bit_idx);
    }
}

bool BloomFilter::mightContain(const std::string& element) const {
    for (size_t i = 0; i < num_hash_functions_; ++i) {
        size_t pos = getHashPosition(element, i);
        size_t byte_idx = pos / 8;
        size_t bit_idx = pos % 8;
        if ((bit_array_[byte_idx] & (1 << bit_idx)) == 0) {
            return false;  // Definitely not in set
        }
    }
    return true;  // Might be in set
}

void BloomFilter::clear() {
    std::fill(bit_array_.begin(), bit_array_.end(), 0);
}

size_t BloomFilter::getPopcount() const {
    size_t count = 0;
    for (uint8_t byte : bit_array_) {
        count += __builtin_popcount(byte);
    }
    return count;
}

double BloomFilter::estimateFalsePositiveRate() const {
    size_t m = getSize();  // Number of bits
    size_t bits_set = getPopcount();
    double p = static_cast<double>(bits_set) / m;
    // FP rate ≈ p^k where k is number of hash functions
    double fp_rate = 1.0;
    for (size_t i = 0; i < num_hash_functions_; ++i) {
        fp_rate *= p;
    }
    return fp_rate;
}

void BloomFilter::merge(const BloomFilter& other) {
    if (bit_array_.size() != other.bit_array_.size()) {
        return;  // Incompatible sizes
    }
    for (size_t i = 0; i < bit_array_.size(); ++i) {
        bit_array_[i] |= other.bit_array_[i];
    }
}

std::vector<uint8_t> BloomFilter::serialize() const {
    std::vector<uint8_t> data;
    // Add metadata
    data.push_back(num_hash_functions_);
    // Add bit array
    data.insert(data.end(), bit_array_.begin(), bit_array_.end());
    return data;
}

BloomFilter BloomFilter::deserialize(const std::vector<uint8_t>& data,
                                      size_t num_hash_functions) {
    BloomFilter filter(data.size() * 8 - 1, num_hash_functions);
    if (data.size() > 0) {
        filter.bit_array_.assign(data.begin() + 1, data.end());
    }
    return filter;
}

uint64_t BloomFilter::hash(const std::string& element, size_t seed) const {
    // Simple FNV-1a hash with seed variation
    uint64_t hash = 14695981039346656037ULL ^ seed;
    for (unsigned char c : element) {
        hash ^= c;
        hash *= 1099511628211ULL;
    }
    return hash;
}

size_t BloomFilter::getHashPosition(const std::string& element, size_t hash_index) const {
    uint64_t h = hash(element, hash_index);
    size_t total_bits = getSize();
    return h % total_bits;
}
