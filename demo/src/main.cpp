#include "window_runtime.hpp"
#include "mydialog/dialog_builder.hpp"
#include "mydialog/dialog_stack.hpp"
#include "mydialog/my_dialog.hpp"
#include <cstdint>
#include <iostream>
#include <string>

struct MyState {
  uint64_t clicks { 0 };
  std::string input { "" };
};

int main(int, char**) {
  mdlg::DialogStack dialog_stack;

  run_window([&](ImGuiWindowFlags window_flags) {
    dialog_stack.begin();

    if (auto state { dialog_stack.take_state<MyState>() }) {
      std::cout << state->clicks << '\n';
      std::cout << "Entered: " << state->input << '\n';
    }

    if (ImGui::Begin("File renamer", nullptr, window_flags)) {
      if (ImGui::Button("click")) {
        auto button_on_click = [](mdlg::DialogBuilder& builder) {
          if (auto state { builder.get_state<MyState>() }) {
            state->clicks++;
          }
        };

        auto label_clicks = [](mdlg::DialogBuilder& builder) {
          if (auto state { builder.get_state<MyState>() }) {
            return std::to_string(state->clicks);
          }
          return std::string("");
        };

        (dialog_stack.add<mdlg::DialogBuilder>("Hello")
          <= mdlgw::button(label_clicks, button_on_click) < mdlgw::label(label_clicks)
          <= mdlgw::input<MyState>("Enter something", &MyState::input)
          <= mdlgw::actions(mdlgw::ACTION_OK)
        )
          .with_state(MyState {0})
          .show();
      }
    }
    ImGui::End();

    dialog_stack.end();
  });
}
