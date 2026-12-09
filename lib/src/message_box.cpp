#include "mydialog/message_box.hpp"
#include "dialog_window.hpp"
#include "imgui.h"

namespace mdlg {
  MessageBoxDialog::MessageBoxDialog(MessageBoxType type, std::string message) : message(message) {
    static size_t id { 0 };
    MyDialog::set_title(std::string(messagebox_type_to_string(type)).append("##").append(std::to_string(id++)));
    MyDialog::show();
  }

  void MessageBoxDialog::render() {
    if (BeginWindowDialog(this->title.c_str())) {
      ImGui::TextUnformatted(message.c_str());
      if (ImGui::Button("OK")) this->close();
    }
    ImGui::End();
  }
}
