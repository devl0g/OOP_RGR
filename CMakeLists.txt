cmake_minimum_required(VERSION 4.3.0)

# Project set up

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(BUILD_SHARED_LIBS TRUE)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

project(mydialog VERSION 0.1.0 LANGUAGES C CXX)

# Library
add_subdirectory(${CMAKE_SOURCE_DIR}/lib)

## Demo Executable
add_subdirectory(${CMAKE_SOURCE_DIR}/demo)
