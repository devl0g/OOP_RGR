find_package(OpenGL COMPONENTS OpenGL EGL)

add_library(glad
  ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/src/gl.c
)

target_include_directories(glad PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
)

target_link_libraries(glad PRIVATE OpenGL::GL OpenGL::EGL)

add_library(external::glad ALIAS glad)
