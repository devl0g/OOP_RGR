#include "mydialog/dialog_stack.hpp"
#include "mydialog/my_dialog.hpp"
#include "imgui.h"
#include <algorithm>
#include <cstddef>

namespace MyDialog {
  MyDialog& DialogStack::append(std::unique_ptr<MyDialog>&& dialog) {
    dialogs.push_back(std::move(dialog));
    return *dialogs.back();
  }

  DialogStack& DialogStack::operator+=(std::unique_ptr<MyDialog>&& dialog) {
    this->append(std::move(dialog)).show();
    return *this;
  }

  void DialogStack::begin() {
    const bool visible { std::ranges::any_of(dialogs, &MyDialog::shown) };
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
    for (size_t dialog_index { dialogs.size() }; dialog_index > 0; dialog_index--) {
      const auto& dialog { dialogs[dialog_index - 1] };
      if (dialog->shown) dialog->render();
      else if (dialog->should_close) {
        dialogs.erase(dialogs.begin() + dialog_index - 1);
      }
    }
  }
}
