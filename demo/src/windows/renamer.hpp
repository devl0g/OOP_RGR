#ifndef INCLUDE_OOPRRG_demo_windowsrenamerrenamer_hpp_
#define INCLUDE_OOPRRG_demo_windowsrenamerrenamer_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../popups/file_pick_dialog.hpp"
#include "../plan.hpp"
#include <vector>

class WindowRenamer {
public:
  WindowRenamer() = delete;
  explicit WindowRenamer(mdlg::DialogStack& stack) : stack(stack), file_pick_dialog(stack) {}
  ~WindowRenamer() = default;
  WindowRenamer(const WindowRenamer& other) = delete;
  WindowRenamer& operator=(const WindowRenamer& other) = delete;

  void apply_pending_transformation();
  void render();

private:
  void render_menus();
  void render_plan();
  void render_bottom_panel();

  FilePickDialog file_pick_dialog;
  mdlg::DialogStack& stack;
  std::vector<RenamePlan> plan;
  std::vector<bool> selection;
  bool highlight_invalid { false };
};

#endif
