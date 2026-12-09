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
    void render_input_string(const std::string& label, std::string& state_field) {
      ImGui::InputText(label.c_str(), &state_field);
    }

    void render_ok_button(DialogBuilder& builder, bool accessible) {
      ImGui::BeginDisabled(!accessible);
      if (ImGui::Button("OK")) builder.close();
      ImGui::EndDisabled();
    }
  }

  namespace Widgets {
    TextCallback txt(std::string&& val) {
      return [l = std::move(val)]() {
        return l;
      };
    }

    DialogWidget label(TextCallback&& text_callback) {
      return [tcb = std::move(text_callback)](DialogBuilder& builder) {
        ImGui::TextUnformatted(tcb().c_str());
      };
    }

    DialogWidget label(TextCallbackEx&& text_callback) {
      return [tcb = std::move(text_callback)](DialogBuilder& builder) {
        ImGui::TextUnformatted(tcb(builder).c_str());
      };
    }

    DialogWidget button(TextCallback&& text_callback, std::function<void(DialogBuilder&)>&& click_callback) {
      return [tcb = std::move(text_callback), acb = std::move(click_callback)](DialogBuilder& builder) {
        if (ImGui::Button(tcb().c_str())) {
          acb(builder);
        }
      };
    }

    DialogWidget button(TextCallback&& text_callback, std::function<void()>&& click_callback) {
      return [tcb = std::move(text_callback), acb = std::move(click_callback)](DialogBuilder& builder) {
        if (ImGui::Button(tcb().c_str())) {
          acb();
        }
      };
    }

    DialogWidget button(TextCallbackEx&& text_callback, std::function<void(DialogBuilder&)>&& click_callback) {
      return [tcb = std::move(text_callback), acb = std::move(click_callback)](DialogBuilder& builder) {
        if (ImGui::Button(tcb(builder).c_str())) {
          acb(builder);
        }
      };
    }

    DialogWidget button(TextCallbackEx&& text_callback, std::function<void()>&& click_callback) {
      return [tcb = std::move(text_callback), acb = std::move(click_callback)](DialogBuilder& builder) {
        if (ImGui::Button(tcb(builder).c_str())) {
          acb();
        }
      };
    }

    DialogWidget actions(uint8_t button_flags) {
      return [button_flags](DialogBuilder& builder) {
        if (button_flags & ACTION_OK && ImGui::Button("OK")) {
          builder.close();
        }
        if ((button_flags & ACTION_OK) && (button_flags & ACTION_CANCEL)) ImGui::SameLine();
        if (button_flags & ACTION_CANCEL && ImGui::Button("Cancel")) {
          builder.with_state(nullptr);
          builder.close();
        }
        if (
          (button_flags & ACTION_OK) && (button_flags & ACTION_CLOSE) ||
          (button_flags & ACTION_CANCEL) && (button_flags & ACTION_CLOSE)
        ) ImGui::SameLine();
        if (button_flags & ACTION_CLOSE && ImGui::Button("Close")) {
          builder.with_state(nullptr);
          builder.close();
        }
      };
    }
  };
}
