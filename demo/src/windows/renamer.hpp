#ifndef INCLUDE_OOPRRG_demo_windowsrenamerrenamer_hpp_
#define INCLUDE_OOPRRG_demo_windowsrenamerrenamer_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../popups/file_pick.hpp"
#include "../popups/regex_filter.hpp"
#include "../popups/fragments_replacer.hpp"
#include "../popups/fragment_adder.hpp"
#include "../plan.hpp"
#include <vector>

class WindowRenamer {
public:
  WindowRenamer() = delete;
  explicit WindowRenamer(mdlg::DialogStack& stack)
    : stack(stack)
    , file_pick_popup(stack)
    , regex_filter_popup(stack)
    , fragments_replacer_popup(stack)
    , fragment_adder_popup(stack)
  {}
  ~WindowRenamer() = default;
  WindowRenamer(const WindowRenamer& other) = delete;
  WindowRenamer& operator=(const WindowRenamer& other) = delete;

  void apply_pending_transformation();
  void render();
  void fulfil_plan();
  void validate_plan();

private:
  void render_menus();
  void render_plan();
  void render_bottom_panel();

  FilePickPopup file_pick_popup;
  RegExFilterPopup regex_filter_popup;
  FragmentsReplacerPopup fragments_replacer_popup;
  FragmentAdderPopup fragment_adder_popup;
  mdlg::DialogStack& stack;
  std::vector<RenamePlan> plan;
  bool highlight_invalid { false };
};

#endif
