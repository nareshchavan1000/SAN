# NVMe-over-Fabrics (NVMe-oF) Storage Simulation

A research-based simulation of an optimized cache validation system for NVMe-oF environments using three lightweight techniques:

1. **Device-Assisted Validity Tokens** - Per-file version tokens for rapid cache validation
2. **Directory-Level Invalidation Counters** - Directory version tracking for metadata coherence
3. **Hybrid Bloom Filter-Based Directory Validation** - Efficient change detection without full directory fetches

## Project Structure

```
nvmeof_sim/
├── include/          # Header files
├── src/              # Implementation files
├── tests/            # Test suite
├── build/            # Build artifacts
├── CMakeLists.txt    # Build configuration
└── README.md         # This file
```

## Building the Project

```bash
cd build
cmake ..
cmake --build .
```

## Running the Simulation

```bash
./nvmeof_simulation
```

## Running Tests

```bash
./nvmeof_tests
```

## System Components

### NVMe Storage Node (Server)
- Maintains per-file validity tokens
- Tracks directory version counters
- Generates and updates Bloom filters
- Stores immutable/WORM file data

### Client Nodes
- Cache files, metadata, and validation tokens
- Perform local cache validation
- Query server for token updates and directory changes
- Use Bloom filters for change detection

## Key Concepts

- **Validity Token**: 64-bit version identifier per file
- **Directory Version Counter**: Incremented on add/delete operations
- **Bloom Filter**: Probabilistic data structure for membership testing
- **Cache Coherence**: Ensures clients see consistent data
- **WORM Semantics**: Write-Once-Read-Many file access model
