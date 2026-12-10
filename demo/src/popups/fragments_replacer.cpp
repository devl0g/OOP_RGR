#include "fragments_replacer.hpp"
#include "mydialog/dialog_builder.hpp"
#include "mydialog/message_box.hpp"
#include <string>

struct FragmentsReplacerPopupState {
  std::string from { "" };
  std::string to { "" };
};

void FragmentsReplacerPopup::run() {
  (
    stack.add<mdlg::DialogBuilder>("Fragments Replacer Dialog")
    <= mdlgw::input(mdlgw::txt("З"), &FragmentsReplacerPopupState::from)
    <= mdlgw::input(mdlgw::txt("На"), &FragmentsReplacerPopupState::to)
    <= mdlgw::actions(mdlgw::ACTION_OK|mdlgw::ACTION_CANCEL)
  )
    .with_state(FragmentsReplacerPopupState {
      .from = from_memory,
      .to = to_memory
    })
    .show();
}

bool FragmentsReplacerPopup::transformation_pending() const {
  return stack.has_state<FragmentsReplacerPopupState>();
}

std::vector<RenamePlan> FragmentsReplacerPopup::transform(std::vector<RenamePlan> plan_in) {
  auto result { plan_in };
  if (auto state { stack.take_state<FragmentsReplacerPopupState>() }) {
    from_memory = state->from;
    to_memory = state->to;

    for (auto& plan_item : result) {
      plan_item.valid = false;
      if (!plan_item.selected) continue;

      std::string filename { plan_item.to.filename().string() };
      
      if (state->from.empty()) continue;
    
      size_t pos = 0;
      while ((pos = filename.find(state->from, pos)) != std::string::npos) {
          filename.replace(pos, state->from.length(), state->to);
          pos += state->to.length();
      }

      if (filename.empty()) {
        stack.add<mdlg::MessageBoxDialog>(mdlg::MessageBoxType::ERROR, "Назва файлу стала порожньою")
          .show();
        return plan_in;
      }

      const auto prev_parent_dir { plan_item.to.parent_path() };
      auto new_to { prev_parent_dir };
      new_to /= filename;
      const auto parent_dir { new_to.parent_path() };

      if (prev_parent_dir != parent_dir) {
        stack.add<mdlg::MessageBoxDialog>(mdlg::MessageBoxType::ERROR, "Вихід з меж папки недопустимий")
          .show();
        return plan_in;
      }

      plan_item.selected = plan_item.to != new_to;
      plan_item.to = new_to;
    }
  }

  return result;
}
