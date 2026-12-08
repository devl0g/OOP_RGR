set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(glad)
include(glfw)
include(imgui)

add_executable(mydialogDemo
  ./src/main.cpp
)

target_link_libraries(mydialogDemo PRIVATE
  external::glad
  external::glfw
  external::imgui
  mydialog
)
