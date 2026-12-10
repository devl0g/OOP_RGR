#include "regex_filter.hpp"
#include "imgui.h"
#include "mydialog/dialog_builder.hpp"
#include "mydialog/message_box.hpp"
#include <regex>

struct RegExFilterPopupState {
  std::string regex { "" };
  bool reverse { false };
};

void RegExFilterPopup::run() {
  (
    stack.add<mdlg::DialogBuilder>("RegEx Dialog")
    <= mdlgw::input(mdlgw::txt("Regular expression"), &RegExFilterPopupState::regex)
    <= [](mdlg::DialogBuilder& builder) {
      if (auto state { builder.get_state<RegExFilterPopupState>() }) {
        ImGui::Checkbox("Реверс", &state->reverse);
      }
    }
    <= mdlgw::actions(mdlgw::ACTION_OK|mdlgw::ACTION_CANCEL)
  )
    .with_state(RegExFilterPopupState {
      .regex = regex_memory
    })
    .show();
}

bool RegExFilterPopup::transformation_pending() const {
  return stack.has_state<RegExFilterPopupState>();
}

std::vector<RenamePlan> RegExFilterPopup::transform(std::vector<RenamePlan> plan_in) {
  if (auto state { stack.take_state<RegExFilterPopupState>() }) {
    regex_memory = state->regex;
    try {
      std::regex regex_test(
        state->regex.begin(),
        state->regex.end(),
        std::regex_constants::ECMAScript
      );

      for (auto& plan_item : plan_in) {
        plan_item.selected |= std::regex_search(plan_item.to.string(), regex_test) ^ state->reverse;
      }
    } catch(const std::regex_error&) {
      stack.add<mdlg::MessageBoxDialog>(mdlg::MessageBoxType::ERROR, "Хибний regex").show();
    }
  }

  return plan_in;
}
