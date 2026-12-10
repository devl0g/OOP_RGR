#include "window_runtime.hpp"
#include "mydialog/my_dialog.hpp"
#include "mydialog/dialog_stack.hpp"
#include "windows/renamer.hpp"

int main() {
  mdlg::DialogStack dialog_stack;
  WindowRenamer window_renamer(dialog_stack);

  return run_window("Ultimate File Renamer Pro Max", [&]() {
      window_renamer.render();
  });
}
