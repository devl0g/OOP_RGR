#ifndef INCLUDE_OOPRRG_demo_windowsrenamerrenamer_hpp_
#define INCLUDE_OOPRRG_demo_windowsrenamerrenamer_hpp_

#include "mydialog/dialog_stack.hpp"
#include <filesystem>
#include <vector>

struct RenamePlan {
  std::filesystem::path from { "" };
  std::filesystem::path to { "" };
  bool valid { false };
};

class WindowRenamer {
public:
  WindowRenamer() = delete;
  explicit WindowRenamer(mdlg::DialogStack& stack) : stack(stack) {}
  ~WindowRenamer() = default;
  WindowRenamer(const WindowRenamer& other) = delete;
  WindowRenamer& operator=(const WindowRenamer& other) = delete;

  void render();

private:
  void render_menus();
  void render_plan();
  void render_bottom_panel();

  std::vector<RenamePlan> plan;
  std::vector<bool> selection;
  mdlg::DialogStack& stack;
  bool highlight_invalid { false };
};

#endif
