add_library(
    ichip8_core
    STATIC
    chip8.cc
    memory.cc
    display.cc
    register.cc
    stack.cc
    timer.cc
)

target_include_directories(
    ichip8_core
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
