cmake_minimum_required(VERSION 3.10)
project(NVMEOF_Sim VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Core library sources
set(CORE_SOURCES
    src/validity_token.cpp
    src/directory_counter.cpp
    src/bloom_filter.cpp
    src/storage_metadata.cpp
    src/nvmeof_server.cpp
    src/client_node.cpp
    src/communication.cpp
    src/metrics.cpp
)

# Create core library
add_library(nvmeof_core STATIC ${CORE_SOURCES})

# Executable for simulation
add_executable(nvmeof_simulation src/main.cpp)
target_link_libraries(nvmeof_simulation PRIVATE nvmeof_core)

# Test executable
add_executable(nvmeof_tests tests/test_main.cpp)
target_link_libraries(nvmeof_tests PRIVATE nvmeof_core)

# Enable testing
enable_testing()
add_test(NAME BasicTests COMMAND nvmeof_tests)
