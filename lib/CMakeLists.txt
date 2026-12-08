set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(glad)
include(glfw)
include(imgui)

add_library(mydialog
  src/mydialog.cpp
)

target_include_directories(mydialog PUBLIC ./include)
target_link_libraries(mydialog PRIVATE
  external::glad
  external::glfw
  external::imgui
)
