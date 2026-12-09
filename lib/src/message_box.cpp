#include "mydialog/message_box.hpp"
#include "dialog_window.hpp"
#include "imgui.h"

namespace mdlg {
  void MessageBoxDialog::render() {
    if (BeginWindowDialog(this->get_title())) {
      ImGui::TextUnformatted(message.c_str());
      if (ImGui::Button("OK")) this->close();
    }
    ImGui::End();
  }
}
