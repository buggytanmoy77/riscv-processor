cmake_minimum_required(VERSION 3.20)

project(RISCVProcessor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

# Decoder library
add_library(decoder STATIC
    simulator/src/decoder.cpp
)

target_include_directories(decoder PUBLIC
    simulator/include
)

# Simulator executable
add_executable(simulator
    simulator/src/main.cpp
)

target_link_libraries(simulator PRIVATE decoder)

# Test executable
add_executable(decoder_test
    tests/decoder_test.cpp
)

target_link_libraries(decoder_test PRIVATE decoder)

target_compile_options(decoder_test PRIVATE -UNDEBUG)

# Enable automated testing
enable_testing()

add_test(NAME DecoderTest COMMAND decoder_test)