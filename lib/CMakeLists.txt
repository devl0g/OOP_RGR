set(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

include(imgui)

add_library(mydialog
  src/my_dialog.cpp
  src/dialog_stack.cpp
  src/closure_dialog.cpp
  src/dialog_builder.cpp
  src/message_box.cpp
  src/widgets/file_dialog.cpp
)

target_include_directories(mydialog PUBLIC ./include)
target_link_libraries(mydialog PRIVATE
  imgui_interface
)
