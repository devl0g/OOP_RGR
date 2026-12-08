add_executable(mydialogDemo
  ./src/main.cpp
)

target_link_libraries(mydialogDemo PRIVATE
  mydialog
)
