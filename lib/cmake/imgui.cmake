add_library(imgui_interface INTERFACE)

target_include_directories(imgui_interface INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui
)

target_compile_features(imgui_interface INTERFACE cxx_std_20)
