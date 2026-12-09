#include "mydialog/closure_dialog.hpp"
#include "dialog_window.hpp"
#include "imgui.h"

namespace mdlg {
  void ClosureDialog::render() {
    if (BeginWindowDialog(this->title.c_str())) {
      this->render_closure(*this);
      if (this->close_button && ImGui::Button("Close")) {
        this->close();
      }
    }
    ImGui::End();
  }
}
