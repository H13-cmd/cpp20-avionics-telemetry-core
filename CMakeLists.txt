cmake_minimum_required(VERSION 3.20)

project(cpp20-avionics-telemetry-core LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(avionics_core INTERFACE)

target_include_directories(
    avionics_core
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(avionics_core INTERFACE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    #-fno-exceptions
    #-fno-rtti
)

find_package(Catch2 3.3.0 REQUIRED)

add_executable(unit_tests
    tests/test_ring_buffer.cpp
)

target_link_libraries(unit_tests PRIVATE
        avionics_core
        Catch2::Catch2WithMain
)

target_compile_options(unit_tests PRIVATE
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
)

target_link_options(unit_tests PRIVATE
    -fsanitize=address,undefined
)

include(CTest)
include(Catch)
catch_discover_tests(unit_tests)