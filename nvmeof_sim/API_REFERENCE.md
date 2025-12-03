# NVMe-oF Simulation - API Reference

## Core Classes and Methods

---

## `ValidityToken` Class

### Purpose
Represents a 64-bit version identifier for a single file. Used for rapid cache validation.

### Constructor
```cpp
ValidityToken();           // Initialize with value=1
ValidityToken(uint64_t);   // Initialize with specific value
```

### Methods

#### `getValue()` → uint64_t
Returns the current token value.
```cpp
auto token = ValidityToken(100);
uint64_t val = token.getValue();  // val = 100
```

#### `increment()` → void
Increments token value and updates creation timestamp.
```cpp
token.increment();  // token value changes
```

#### `matches(const ValidityToken& other)` → bool
Compares two tokens for equality.
```cpp
if (local_token.matches(server_token)) {
    // Cache is valid
}
```

#### `getAgeMs()` → uint64_t
Returns milliseconds since token was created/updated.
```cpp
uint64_t age = token.getAgeMs();
if (age > 5000) {
    // Token is old, consider refresh
}
```

#### `reset()` → void
Increments token and updates timestamp.
```cpp
token.reset();  // Same as increment()
```

#### `toString()` → std::string
Returns human-readable representation.
```cpp
std::cout << token.toString();
// Output: Token(0x0000000000000064, age=123ms)
```

---

## `DirectoryVersionCounter` Class

### Purpose
Tracks directory changes via monotonically increasing version numbers.

### Constructor
```cpp
DirectoryVersionCounter();      // Initialize to 0
DirectoryVersionCounter(uint64_t);  // Initialize with value
```

### Methods

#### `getValue()` → uint64_t
Returns current counter value.
```cpp
auto counter = server->getDirectoryCounter("/data");
uint64_t version = counter.getValue();
```

#### `increment()` → void
Increments counter (called on directory modification).
```cpp
counter.increment();  // Called by server when file added/deleted
```

#### `matches(const DirectoryVersionCounter&)` → bool
Compares with another counter for coherence check.
```cpp
if (!cached_counter.matches(server_counter)) {
    // Directory has changed, refresh listing
}
```

#### `add(uint64_t delta)` → void
Adds delta to counter (for batch operations).
```cpp
counter.add(5);  // Increment by 5
```

#### `getAgeMs()` → uint64_t
Returns milliseconds since last update.
```cpp
uint64_t age = counter.getAgeMs();
```

#### `toString()` → std::string
Returns human-readable representation.
```cpp
std::cout << counter.toString();
// Output: DirCounter(v=42, age=567ms)
```

---

## `BloomFilter` Class

### Purpose
Probabilistic data structure for efficient membership testing.

### Constructor
```cpp
BloomFilter(size_t size = 1024, size_t num_hash_functions = 3);
// size: number of bits in filter
// num_hash_functions: number of independent hash functions (typically 2-4)
```

### Methods

#### `insert(const std::string& element)` → void
Adds element to filter.
```cpp
BloomFilter filter(1024, 3);
filter.insert("file1");
filter.insert("file2");
filter.insert("file3");
```

#### `mightContain(const std::string& element)` → bool
Tests membership (may have false positives).
```cpp
if (filter.mightContain("file1")) {
    // "file1" is probably in filter
}
if (!filter.mightContain("nonexistent")) {
    // "nonexistent" is definitely NOT in filter
}
```

#### `clear()` → void
Clears all bits in filter.
```cpp
filter.clear();  // Reset to empty
```

#### `getSize()` → size_t
Returns total bits in filter.
```cpp
size_t bits = filter.getSize();  // 1024
```

#### `getNumHashFunctions()` → size_t
Returns number of hash functions.
```cpp
size_t k = filter.getNumHashFunctions();  // 3
```

#### `getPopcount()` → size_t
Returns number of bits set to 1.
```cpp
size_t set_bits = filter.getPopcount();
double density = (double)set_bits / filter.getSize();
```

#### `estimateFalsePositiveRate()` → double
Returns estimated false positive rate (0.0 to 1.0).
```cpp
double fp_rate = filter.estimateFalsePositiveRate();
std::cout << "FP Rate: " << (fp_rate * 100) << "%\n";
```

#### `merge(const BloomFilter& other)` → void
Merges another filter using bitwise OR.
```cpp
BloomFilter filter1(1024, 3);
BloomFilter filter2(1024, 3);
filter1.merge(filter2);  // Combines both filters
```

#### `serialize()` → std::vector<uint8_t>
Serializes filter for network transmission.
```cpp
auto data = filter.serialize();
// Send 'data' over network
```

#### `deserialize(const std::vector<uint8_t>&, size_t)` → static BloomFilter
Reconstructs filter from serialized data.
```cpp
auto filter = BloomFilter::deserialize(data, 3);
```

---

## `NVMeOFServer` Class

### Purpose
Represents the NVMe storage node maintaining metadata and enforcing access policies.

### Constructor
```cpp
NVMeOFServer();
```

### Initialization
```cpp
void initialize();
// Creates root directory and initializes metadata table
```

### File Management

#### `createFile(dir_id, file_id, file_path, file_size)` → bool
Creates file with initial token.
```cpp
bool success = server.createFile("/data", "file1", "/data/file1", 1024*1024);
```

#### `deleteFile(dir_id, file_id)` → bool
Removes file from directory.
```cpp
server.deleteFile("/data", "file1");
```

#### `readFile(dir_id, file_id)` → const FileMetadata*
Returns file metadata (null if not found).
```cpp
auto file = server.readFile("/data", "file1");
if (file) {
    std::cout << "Size: " << file->file_size << "\n";
}
```

#### `updateFile(dir_id, file_id, new_size)` → bool
Updates file (fails if WORM-protected).
```cpp
bool success = server.updateFile("/data", "file1", 2048*1024);
// Increments token on success
```

### Token Operations

#### `getFileToken(dir_id, file_id)` → ValidityToken
Retrieves current file token from server.
```cpp
auto token = server.getFileToken("/data", "file1");
```

#### `validateToken(dir_id, file_id, client_token)` → bool
Compares client token with server token.
```cpp
bool is_valid = server.validateToken("/data", "file1", cached_token);
```

### Directory Operations

#### `createDirectory(dir_id, dir_path)` → bool
Creates new directory.
```cpp
server.createDirectory("/data", "/data");
```

#### `listDirectories()` → std::vector<std::string>
Returns list of all directory IDs.
```cpp
auto dirs = server.listDirectories();
```

#### `listDirectoryFiles(dir_id)` → std::vector<std::string>
Returns list of file IDs in directory.
```cpp
auto files = server.listDirectoryFiles("/data");
```

#### `getDirectoryVersion(dir_id)` → DirectoryVersionCounter
Returns current directory version counter.
```cpp
auto counter = server.getDirectoryVersion("/data");
```

### Bloom Filter Operations

#### `getDirectoryBloomFilter(dir_id)` → BloomFilter
Returns Bloom filter for directory membership testing.
```cpp
auto filter = server.getDirectoryBloomFilter("/data");
```

#### `bloomFilterMightContainFile(dir_id, file_id)` → bool
Quick check using Bloom filter (may have false positives).
```cpp
if (server.bloomFilterMightContainFile("/data", "file1")) {
    // File probably exists
}
```

### Statistics

#### `getTotalFiles()` → size_t
```cpp
size_t count = server.getTotalFiles();
```

#### `getTotalDirectories()` → size_t
```cpp
size_t count = server.getTotalDirectories();
```

#### `getTokenUpdateCount()` → uint64_t
```cpp
uint64_t updates = server.getTokenUpdateCount();
```

#### `getDirectoryCounterIncCount()` → uint64_t
```cpp
uint64_t increments = server.getDirectoryCounterIncCount();
```

---

## `ClientNode` Class

### Purpose
Represents a compute node with local caching and validation logic.

### Constructor
```cpp
ClientNode(const std::string& node_id, NVMeOFServer* server);
```

### Initialization
```cpp
void initialize();
// Pre-populates cache with root directory metadata
```

### File Access

#### `readFile(dir_id, file_id)` → const CachedFileEntry*
Reads file with automatic cache validation and refresh.
```cpp
auto file = client.readFile("/data", "file1");
if (file) {
    std::cout << "File size: " << file->file_size << "\n";
}
// Returns nullptr if file not found or invalid
```

#### `isCachedFileValid(dir_id, file_id)` → bool
Checks if cached file is still valid.
```cpp
if (client.isCachedFileValid("/data", "file1")) {
    // File is valid in cache
}
```

### Directory Access

#### `listDirectory(dir_id)` → const CachedDirectoryEntry*
Lists directory with version validation.
```cpp
auto dir = client.listDirectory("/data");
if (dir) {
    std::cout << "Files: " << dir->files.size() << "\n";
}
```

#### `isCachedDirectoryValid(dir_id)` → bool
Checks if cached directory listing is still valid.
```cpp
if (client.isCachedDirectoryValid("/data")) {
    // Directory listing is valid
}
```

### Validation Methods

#### `validateFileToken(dir_id, file_id)` → bool
Queries server and compares file token.
```cpp
if (!client.validateFileToken("/data", "file1")) {
    // Token mismatch - file has changed
}
```

#### `validateDirectoryVersion(dir_id)` → bool
Queries server and compares directory version.
```cpp
if (!client.validateDirectoryVersion("/data")) {
    // Directory has changed
}
```

#### `checkBloomFilterForChanges(dir_id)` → bool
Uses Bloom filter for quick change detection.
```cpp
if (client.checkBloomFilterForChanges("/data")) {
    // Changes likely detected
}
```

### Cache Management

#### `invalidateFile(dir_id, file_id)` → void
Marks file cache entry as invalid.
```cpp
client.invalidateFile("/data", "file1");
```

#### `invalidateDirectory(dir_id)` → void
Invalidates entire directory cache.
```cpp
client.invalidateDirectory("/data");
```

#### `clearCache()` → void
Clears all cached data.
```cpp
client.clearCache();
```

### Cache Refresh

#### `refreshFileCache(dir_id, file_id)` → void
Fetches file metadata from server and updates cache.
```cpp
client.refreshFileCache("/data", "file1");
```

#### `refreshDirectoryCache(dir_id)` → void
Fetches directory listing from server and updates cache.
```cpp
client.refreshDirectoryCache("/data");
```

### Performance Metrics

#### `getFileReadCount()` → uint64_t
Total number of file read requests.
```cpp
uint64_t reads = client.getFileReadCount();
```

#### `getCacheHitCount()` → uint64_t
Number of requests satisfied by cache.
```cpp
uint64_t hits = client.getCacheHitCount();
```

#### `getCacheMissCount()` → uint64_t
Number of cache misses.
```cpp
uint64_t misses = client.getCacheMissCount();
```

#### `getCacheHitRate()` → double
Calculated hit rate (0.0 to 1.0).
```cpp
double rate = client.getCacheHitRate();
std::cout << "Hit rate: " << (rate * 100) << "%\n";
```

#### `getTokenValidationCount()` → uint64_t
Number of token validations performed.
```cpp
uint64_t validations = client.getTokenValidationCount();
```

#### `getBloomFilterQueryCount()` → uint64_t
Number of Bloom filter queries.
```cpp
uint64_t queries = client.getBloomFilterQueryCount();
```

#### `getCachedFileCount()` → size_t
Number of files in local cache.
```cpp
size_t cached = client.getCachedFileCount();
```

#### `getCachedDirectoryCount()` → size_t
Number of directories in local cache.
```cpp
size_t cached_dirs = client.getCachedDirectoryCount();
```

---

## Data Structures

### FileMetadata
```cpp
struct FileMetadata {
    std::string file_id;
    std::string file_path;
    uint64_t file_size;
    ValidityToken validity_token;
    bool is_worm;
    uint64_t creation_time_ms;
    uint64_t last_modified_ms;
};
```

### DirectoryMetadata
```cpp
struct DirectoryMetadata {
    std::string dir_id;
    std::string dir_path;
    DirectoryVersionCounter version_counter;
    BloomFilter file_name_filter;
    std::map<std::string, FileMetadata> files;
    uint64_t last_modified_ms;
};
```

### CachedFileEntry
```cpp
struct CachedFileEntry {
    std::string file_id;
    std::string file_path;
    uint64_t file_size;
    ValidityToken cached_token;
    uint64_t cache_time_ms;
    bool is_valid;
};
```

### CachedDirectoryEntry
```cpp
struct CachedDirectoryEntry {
    std::string dir_id;
    std::string dir_path;
    DirectoryVersionCounter cached_counter;
    BloomFilter cached_filter;
    std::map<std::string, CachedFileEntry> files;
    uint64_t cache_time_ms;
    bool is_valid;
};
```

---

## Example Workflows

### Workflow 1: Typical File Read Operation
```cpp
// Client reads file, getting automatic cache validation
auto file = client.readFile("/data", "file1");
// If cache hit: returns cached entry (fast)
// If cache miss: fetches from server, updates cache (slow)
// If token mismatch: detects change, auto-refreshes (correctness)
```

### Workflow 2: Directory Listing with Version Checking
```cpp
auto dir = client.listDirectory("/data");
if (dir) {
    // Directory listing is valid (version counter matched)
    for (const auto& [file_id, file] : dir->files) {
        std::cout << file_id << ": " << file.file_size << " bytes\n";
    }
}
// If version mismatch: automatically refreshes directory
```

### Workflow 3: WORM File Creation and Multiple Reads
```cpp
// Server creates immutable file
server.createFile("/immutable", "data.bin", "/immutable/data.bin", 1024);

// Multiple clients read without concern about invalidation
for (int i = 0; i < 100; ++i) {
    auto file = client1.readFile("/immutable", "data.bin");
    auto file = client2.readFile("/immutable", "data.bin");
    auto file = client3.readFile("/immutable", "data.bin");
    // All 100 iterations hit cache (token never changes)
}
```

### Workflow 4: Change Detection with Bloom Filter
```cpp
// Client has cached directory with 100 files
auto dir = client.listDirectory("/data");

// Check if any changes using Bloom filter (fast)
if (!client.checkBloomFilterForChanges("/data")) {
    // No obvious changes detected, use cached listing
} else {
    // Changes likely detected, refresh from server
    client.refreshDirectoryCache("/data");
}
```

