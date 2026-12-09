#include "window_runtime.hpp"
#include "mydialog/my_dialog.hpp"
#include "mydialog/dialog_stack.hpp"
#include "windows/renamer.hpp"
#include <cstdint>
#include <filesystem>
#include <string>

struct MyState {
  uint64_t clicks { 0 };
  std::string input { "" };
  std::filesystem::path current_path { "/" };
  bool picked { false };
};

int main() {
  mdlg::DialogStack dialog_stack;
  WindowRenamer window_renamer(dialog_stack);

  return run_window("Ultimate File Renamer Pro Max", [&]() {
      window_renamer.render();
  });
}
