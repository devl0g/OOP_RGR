set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(imgui)

add_library(mydialog
  src/dialogstack.cpp
)

target_include_directories(mydialog PUBLIC ./include)
target_link_libraries(mydialog PRIVATE
  imgui_interface
)
