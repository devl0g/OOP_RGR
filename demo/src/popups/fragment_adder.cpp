#include "fragment_adder.hpp"
#include "imgui.h"
#include "mydialog/dialog_builder.hpp"
#include "mydialog/message_box.hpp"
#include <string>

struct FragmentAdderPopupState {
  std::string fragment { "" };
  bool start { true };
  bool pass_extension { true };
};

void FragmentAdderPopup::run() {
  (
    stack.add<mdlg::DialogBuilder>("Fragment Adder Dialog")
    <= mdlgw::input(mdlgw::txt("Фрагмент"), &FragmentAdderPopupState::fragment)
    <= [](mdlg::DialogBuilder& builder) {
      if (auto state { builder.get_state<FragmentAdderPopupState>() }) {
        ImGui::Checkbox("На початок?", &state->start);
      }
    }
    <= [](mdlg::DialogBuilder& builder) {
      if (auto state { builder.get_state<FragmentAdderPopupState>() }) {
        ImGui::Checkbox("Повз розширення?", &state->pass_extension);
      }
    }
    <= mdlgw::actions(mdlgw::ACTION_OK|mdlgw::ACTION_CANCEL)
  )
    .with_state(FragmentAdderPopupState {})
    .show();
}

bool FragmentAdderPopup::transformation_pending() const {
  return stack.has_state<FragmentAdderPopupState>();
}

std::vector<RenamePlan> FragmentAdderPopup::transform(std::vector<RenamePlan> plan_in) {
  auto state { stack.take_state<FragmentAdderPopupState>() };
  if (!state) return plan_in;

  auto fail = [&](const char* message) {
    stack.add<mdlg::MessageBoxDialog>(mdlg::MessageBoxType::ERROR, message).show();
    return plan_in;
  };

  if (state->fragment.empty())
    return fail("Фрагмент порожній");
  if (state->fragment.find_first_of("/\\") != std::string::npos)
    return fail("Фрагмент не може містити слеш");

  auto result { plan_in };
  for (auto& item : result) {
    item.valid = false;
    if (!item.selected) continue;

    const std::filesystem::path current { item.to.filename() };
    std::string new_name;

    if (state->start) {
      new_name = state->fragment + current.string();
    } else if (state->pass_extension) {
      new_name = current.stem().string() + state->fragment + current.extension().string();
    } else {
      new_name = current.string() + state->fragment;
    }

    item.to = item.to.parent_path() / new_name;
  }

  return result;
}
