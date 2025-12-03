#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

#include <vector>
#include <string>
#include <cstdint>
#include <functional>

/**
 * BloomFilter: Probabilistic data structure for membership testing.
 * Used for efficient directory change detection without fetching full directory listings.
 * 
 * Each directory maintains a Bloom filter summarizing file names or file creation events.
 * Clients query the Bloom filter to check if changes might have occurred.
 * 
 * False positives are possible (element might be in set) but false negatives are not
 * (if filter says element is NOT in set, it definitely isn't).
 */
class BloomFilter {
public:
    /**
     * Constructor
     * @param size: Size of bit array in bits
     * @param num_hash_functions: Number of hash functions to use
     */
    BloomFilter(size_t size = 1024, size_t num_hash_functions = 3);

    // Add element to filter
    void insert(const std::string& element);

    // Check if element might be in filter (may have false positives)
    bool mightContain(const std::string& element) const;

    // Clear the filter
    void clear();

    // Get the size of the bit array
    size_t getSize() const { return bit_array_.size() * 8; }

    // Get number of hash functions
    size_t getNumHashFunctions() const { return num_hash_functions_; }

    // Get number of bits set to 1 (for statistics)
    size_t getPopcount() const;

    // Get false positive rate estimate
    double estimateFalsePositiveRate() const;

    // Merge with another Bloom filter (bitwise OR)
    void merge(const BloomFilter& other);

    // Serialization for network transmission
    std::vector<uint8_t> serialize() const;

    // Deserialization from network
    static BloomFilter deserialize(const std::vector<uint8_t>& data,
                                    size_t num_hash_functions);

private:
    std::vector<uint8_t> bit_array_;
    size_t num_hash_functions_;

    // Hash functions
    uint64_t hash(const std::string& element, size_t seed) const;
    size_t getHashPosition(const std::string& element, size_t hash_index) const;
};

#endif // BLOOM_FILTER_H
