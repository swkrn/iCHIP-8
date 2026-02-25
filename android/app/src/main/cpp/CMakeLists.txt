cmake_minimum_required(VERSION 3.22.1)

add_subdirectory(
        ${CMAKE_SOURCE_DIR}/../../../../../src/core
        core_build
)

add_library(
        native-lib
        SHARED
        native-lib.cc
)

target_link_libraries(
        native-lib
        ichip8_core
)