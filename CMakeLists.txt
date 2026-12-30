cmake_minimum_required(VERSION 3.16)

# compiler
set(CMAKE_CXX_COMPILER "clang++")
set(CMAKE_C_COMPILER "clang")

set(CMAKE_CXX_STANDARD 20)              # C++ 20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # for lsp

# project
set(PROJECT_VERSION "0.0.0")
set(PROJECT "app")
project(${PROJECT} VERSION ${PROJECT_VERSION})

# resource
set(DEST_RESOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/build")
set(SRC_RESOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/asset")

# source path
set(SOURCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/src")

file(GLOB_RECURSE SOURCE_LIST CONFIGURE_DEPENDS "${SOURCE_PATH}/*.cpp")


# exeute build
add_executable(${PROJECT} "${SOURCE_LIST}")



#
# target_include_directories(${PROJECT} PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/src
# )
#
# compiler options
# set_source_files_properties(${SOURCE_LIST} PROPERTIES COMPILE_OPTIONS "-Wall;-Wextra;-Wshadow")
# target_include_directories(${PROJECT} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/external")


# cmd = "time cmake -S . -B build/ -G Ninja  -DCMAKE_EXPORT_COMPILE_COMMANDS=ON && time cmake --build build/ --verbose && ./build/app", file(REMOVE_RECURSE "${DEST_RESOURCE_PATH}")
file(COPY "${SRC_RESOURCE_PATH}" DESTINATION "${DEST_RESOURCE_PATH}")

# precompile headers
# target_precompile_headers(${PROJECT} PRIVATE
#     <nlohmann/json.hpp>
#     # <raylib.h>
#     <box2d/box2d.h>
#     <glm/glm.hpp>
#
#     <fstream>
#     <vector>
#     <variant>
#     <iostream>
#     <memory>
# )

target_precompile_headers(${PROJECT} PRIVATE
    <glm/glm.hpp>
    <box2d/box2d.h>
    <memory>
)


# added
target_link_libraries(${PROJECT} PRIVATE "box2d")
target_link_libraries(${PROJECT} PRIVATE "raylib")
target_link_libraries(${PROJECT} PRIVATE "LDtkLoader")

# required
target_link_libraries(${PROJECT} PRIVATE "GL")
target_link_libraries(${PROJECT} PRIVATE "m")
target_link_libraries(${PROJECT} PRIVATE "pthread")
target_link_libraries(${PROJECT} PRIVATE "dl")
target_link_libraries(${PROJECT} PRIVATE "rt")

# display server
target_link_libraries(${PROJECT} PRIVATE "X11")
target_link_libraries(${PROJECT} PRIVATE "wayland-client")
