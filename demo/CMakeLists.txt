set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

find_package(OpenGL COMPONENTS OpenGL EGL)

include(glfw)
include(imgui)

add_library(embedded
  ./embedded/embedded.c
)

target_include_directories(embedded PUBLIC
  ./embedded
)

add_executable(mydialogDemo
  ./src/main.cpp
)

target_link_libraries(mydialogDemo PRIVATE
  embedded
  OpenGL::OpenGL OpenGL::EGL
  external::glfw
  external::imgui
  mydialog
)
