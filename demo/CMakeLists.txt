set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

find_package(OpenGL COMPONENTS OpenGL EGL)

include(glfw)
include(imgui)

add_executable(mydialogDemo
  ./src/main.cpp
)

target_link_libraries(mydialogDemo PRIVATE
  OpenGL::OpenGL OpenGL::EGL
  external::glfw
  external::imgui
  mydialog
)
