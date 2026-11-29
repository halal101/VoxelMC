cmake_minimum_required(VERSION 3.25)
project(VoxelMC VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(VOXELMC_BUILD_TESTS "Build headless GoogleTest suite" ON)
option(VOXELMC_BUILD_BENCHMARKS "Build Google Benchmark suite" OFF)
option(VOXELMC_BUILD_SERVER "Build the headless diagnostic application" ON)
option(VOXELMC_BUILD_WORLD_DEMO "Build headless generate/edit/save/mesh demo" ON)
set(VOXELMC_SANITIZER "" CACHE STRING "Sanitizer: address, undefined, or thread")
set_property(CACHE VOXELMC_SANITIZER PROPERTY STRINGS "" address undefined thread)

add_library(voxelmc_options INTERFACE)
target_compile_features(voxelmc_options INTERFACE cxx_std_23)
if(MSVC)
    target_compile_options(voxelmc_options INTERFACE /W4 /permissive- /Zc:__cplusplus)
else()
    target_compile_options(voxelmc_options INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    if(VOXELMC_SANITIZER)
        if(NOT VOXELMC_SANITIZER MATCHES "^(address|undefined|thread)$")
            message(FATAL_ERROR "Unsupported sanitizer: ${VOXELMC_SANITIZER}")
        endif()
        target_compile_options(voxelmc_options INTERFACE -fsanitize=${VOXELMC_SANITIZER} -fno-omit-frame-pointer)
        target_link_options(voxelmc_options INTERFACE -fsanitize=${VOXELMC_SANITIZER})
    endif()
endif()

include(cmake/Dependencies.cmake)
find_package(Threads REQUIRED)
add_library(voxelmc_core
    engine/src/core/config.cpp
    engine/src/core/engine.cpp
    engine/src/core/job_system.cpp)
target_include_directories(voxelmc_core PUBLIC engine/include)
target_link_libraries(voxelmc_core PUBLIC voxelmc_options Threads::Threads PRIVATE spdlog::spdlog tomlplusplus::tomlplusplus)

add_library(voxelmc_world
    engine/src/world/block_registry.cpp
    engine/src/world/section.cpp
    engine/src/world/chunk.cpp
    engine/src/world/generator.cpp
    engine/src/world/world.cpp
    engine/src/meshing/mesher.cpp
    engine/src/serialization/chunk_archive.cpp)
target_link_libraries(voxelmc_world PUBLIC voxelmc_core PRIVATE libzstd_static)

if(VOXELMC_BUILD_SERVER)
    add_executable(voxelmc_server applications/server/main.cpp)
    target_link_libraries(voxelmc_server PRIVATE voxelmc_core)
endif()
if(VOXELMC_BUILD_TESTS)
    enable_testing()
    add_executable(voxelmc_tests tests/unit/core_test.cpp tests/unit/world_test.cpp tests/unit/mesher_test.cpp tests/unit/archive_test.cpp tests/integration/world_test.cpp)
    target_link_libraries(voxelmc_tests PRIVATE voxelmc_world GTest::gtest_main libzstd_static)
    include(GoogleTest)
    gtest_discover_tests(voxelmc_tests DISCOVERY_TIMEOUT 60)
endif()

if(VOXELMC_BUILD_WORLD_DEMO)
    add_executable(voxelmc_world_demo applications/headless_world/main.cpp)
    target_link_libraries(voxelmc_world_demo PRIVATE voxelmc_world)
    if(VOXELMC_BUILD_TESTS)
        add_test(NAME Integration.WorldDemo COMMAND voxelmc_world_demo "${CMAKE_CURRENT_BINARY_DIR}/world-demo.vxc" 42)
        set_tests_properties(Integration.WorldDemo PROPERTIES TIMEOUT 30)
    endif()
endif()
if(VOXELMC_BUILD_BENCHMARKS)
    add_executable(voxelmc_benchmarks benchmarks/world_benchmark.cpp)
    target_link_libraries(voxelmc_benchmarks PRIVATE voxelmc_world benchmark::benchmark)
endif()
