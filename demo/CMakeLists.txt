set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

find_package(OpenGL COMPONENTS OpenGL EGL)

include(glfw)
include(imgui)

# Embed feature of C

add_library(embedded
  ./embedded/embedded.c
)

target_include_directories(embedded PUBLIC
  ./embedded
)

# Main program

add_executable(mydialogDemo
  ./src/main.cpp
  ./src/windows/renamer.cpp
  ./src/popups/file_pick.cpp
  ./src/popups/regex_filter.cpp
  ./src/popups/fragments_replacer.cpp
  ./src/popups/fragment_adder.cpp
)

target_link_libraries(mydialogDemo PRIVATE
  embedded
  OpenGL::OpenGL OpenGL::EGL
  external::glfw
  external::imgui
  mydialog
)
