#include "mydialog/closure_dialog.hpp"
#include "imgui.h"

namespace MyDialog {
  void ClosureDialog::render() {
    if (ImGui::Begin(get_title())) {
      this->render_closure(*this);
    }
    ImGui::End();
  }
}
