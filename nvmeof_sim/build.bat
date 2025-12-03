@echo off
REM Build script for NVMe-oF Simulation on Windows

if exist build (
    rmdir /s /q build
)
mkdir build
cd build

echo Compiling simulation executable...
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ^
    ..\src\validity_token.cpp ^
    ..\src\directory_counter.cpp ^
    ..\src\bloom_filter.cpp ^
    ..\src\storage_metadata.cpp ^
    ..\src\nvmeof_server.cpp ^
    ..\src\client_node.cpp ^
    ..\src\communication.cpp ^
    ..\src\metrics.cpp ^
    ..\src\main.cpp ^
    -o nvmeof_simulation.exe

echo.
echo Compiling test executable...
g++ -std=c++17 -O2 -Wall -Wextra -I..\include ^
    ..\src\validity_token.cpp ^
    ..\src\directory_counter.cpp ^
    ..\src\bloom_filter.cpp ^
    ..\src\storage_metadata.cpp ^
    ..\src\nvmeof_server.cpp ^
    ..\src\client_node.cpp ^
    ..\src\communication.cpp ^
    ..\src\metrics.cpp ^
    ..\tests\test_main.cpp ^
    -o nvmeof_tests.exe

echo.
echo Build complete!
echo Run simulation: nvmeof_simulation.exe
echo Run tests: nvmeof_tests.exe
