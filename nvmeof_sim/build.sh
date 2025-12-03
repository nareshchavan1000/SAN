#!/bin/bash
# Build script for NVMe-oF Simulation

mkdir -p build
cd build

# Compile all source files
g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/nvmeof_server.cpp \
    ../src/client_node.cpp \
    ../src/communication.cpp \
    ../src/metrics.cpp \
    ../src/main.cpp \
    -o nvmeof_simulation

# Compile tests
g++ -std=c++17 -O2 -Wall -Wextra -I../include \
    ../src/validity_token.cpp \
    ../src/directory_counter.cpp \
    ../src/bloom_filter.cpp \
    ../src/storage_metadata.cpp \
    ../src/nvmeof_server.cpp \
    ../src/client_node.cpp \
    ../src/communication.cpp \
    ../src/metrics.cpp \
    ../tests/test_main.cpp \
    -o nvmeof_tests

echo "Build complete!"
echo "Run simulation: ./nvmeof_simulation"
echo "Run tests: ./nvmeof_tests"
