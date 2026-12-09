#include "mydialog/dialog_stack.hpp"
#include "mydialog/my_dialog.hpp"
#include "imgui.h"
#include <cstddef>

namespace mdlg {
  MyDialog& DialogStack::append(std::unique_ptr<MyDialog>&& dialog) {
    dialogs.push_back(std::move(dialog));
    return *dialogs.back();
  }

  DialogStack& DialogStack::operator+=(std::unique_ptr<MyDialog>&& dialog) {
    this->append(std::move(dialog)).show();
    return *this;
  }

  void DialogStack::begin() {
    bool visible { false };

    if (opened == 0) {
      saved_states.clear();

      // Closes dialogs and fills states map
      for (size_t dialog_index { dialogs.size() }; dialog_index > 0; dialog_index--) {
        const auto& dialog { dialogs[dialog_index - 1] };
        if (dialog->should_close) {
          auto dialog_it { dialogs.begin() + dialog_index - 1 };
          auto state { std::move(dialog_it->get()->state) };
          if (state.has_value()) {
            saved_states.insert({ std::type_index(state.type()), std::move(state) });
          }
          dialogs.erase(dialog_it);
        } else {
          visible |= dialog->shown;
        }
      }
    }

    if (visible) {
      ImGui::BeginDisabled();
      opened++;
    }
  }

  void DialogStack::end() {
    if (opened > 0) {
      ImGui::EndDisabled();
      if (--opened == 0) render();
    }
  }

  void DialogStack::render() {
    for (const auto& dialog : dialogs) {
      if (dialog->shown) dialog->render();
    }
  }
}
