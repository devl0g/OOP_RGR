#include "mydialog/dialog_builder.hpp"
#include "dialog_window.hpp"
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"
#include <utility>

static void same_line_widget(mdlg::DialogBuilder&) {
  ImGui::SameLine();
}

namespace mdlg {
  DialogBuilder& DialogBuilder::operator<(DialogWidget&& widget) {
    widgets.push_back(same_line_widget);
    widgets.push_back(std::move(widget));
    return *this;
  }

  DialogBuilder& DialogBuilder::operator<=(DialogWidget&& widget) {
    widgets.push_back(std::move(widget));
    return *this;
  }

  void DialogBuilder::render() {
    if (BeginWindowDialog(this->title.c_str())) {
      for (const auto& widget : widgets) {
        widget(*this);
      }
    }
    ImGui::End();
  }

  namespace internal {
    void __draw_input_string(const std::string& label, std::string& state_field) {
      ImGui::InputText(label.c_str(), &state_field);
    }
  }

  namespace Widgets {
    DialogWidget label(std::string&& text) {
      return [l = std::move(text)](DialogBuilder& builder) {
        ImGui::TextUnformatted(l.c_str());
      };
    }

    DialogWidget button(std::string&& text) {
      return [l = std::move(text)](DialogBuilder& builder) {
        ImGui::Button(l.c_str());
      };
    }

    DialogWidget actions(uint8_t button_flags) {
      return [button_flags](DialogBuilder& builder) {
        if (button_flags & ACTION_OK && ImGui::Button("OK")) {
          builder.close();
        }
        if (button_flags & ACTION_CANCEL && ImGui::Button("Cancel")) {
          builder.with_state(nullptr);
          builder.close();
        }
        if (button_flags & ACTION_CLOSE && ImGui::Button("Close")) {
          builder.with_state(nullptr);
          builder.close();
        }
      };
    }
  };
}
