cmake_minimum_required(VERSION 3.13)

project(iCHIP-8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    src/main.cc
    src/core/chip8.cc
    src/core/memory.cc
    src/core/display.cc
)

add_executable(iCHIP-8 ${SOURCES})

target_include_directories(iCHIP-8
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(iCHIP-8 PRIVATE -gdwarf-4)
endif()