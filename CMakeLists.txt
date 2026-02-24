cmake_minimum_required(VERSION 3.13)
project(iCHIP-8 LANGUAGES CXX)

# C++ Standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(wxWidgets REQUIRED COMPONENTS core base)

include(${wxWidgets_USE_FILE})

# ImGui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/third_party/imgui)

add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdl2.cpp
    ${IMGUI_DIR}/backends/imgui_impl_sdlrenderer2.cpp
)

target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(imgui PUBLIC
    ${SDL2_LIBRARIES}
    OpenGL::GL
)

# Main executable
add_executable(iCHIP-8
    src/main.cc
    src/core/chip8.cc
    src/core/memory.cc
    src/core/display.cc
    src/core/register.cc
    src/core/stack.cc
    src/core/timer.cc
    $<$<CONFIG:Debug>:src/debug/debug.cc>
    src/ui/ichip8.cc
    src/ui/sdl_panel.cc
    src/ui/keyboard.cc
)

target_include_directories(iCHIP-8 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(iCHIP-8 PRIVATE
    imgui
    ${SDL2_LIBRARIES}
    OpenGL::GL
    ${wxWidgets_LIBRARIES}
)

# Debug flags
target_compile_definitions(iCHIP-8 PRIVATE
     $<$<CONFIG:Debug>:DEBUG>
)
