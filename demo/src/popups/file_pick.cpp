#include "file_pick.hpp"
#include "mydialog/dialog_builder.hpp"
#include "mydialog/widgets/file_dialog.hpp"
#include <algorithm>
#include <filesystem>

struct FilePickPopupState {
  std::filesystem::path path { std::filesystem::current_path() };
  bool picked { false };
};

void FilePickPopup::run() {
  (
    stack.add<mdlg::DialogBuilder>("File Dialog")
    <= mdlgw::file_dialog(mdlgw::PICK_FILES|mdlgw::PICK_DIRECTORIES, &FilePickPopupState::path, &FilePickPopupState::picked)
    <= mdlgw::ok_button(&FilePickPopupState::picked) < mdlgw::actions(mdlgw::ACTION_CANCEL)
  )
    .with_state(FilePickPopupState {})
    .show();
}

bool FilePickPopup::transformation_pending() const {
  return stack.has_state<FilePickPopupState>();
}

std::vector<RenamePlan> FilePickPopup::transform(std::vector<RenamePlan> plan_in) {
  if (auto state { stack.take_state<FilePickPopupState>() }) {
    auto path { state->path };
    if (std::filesystem::is_regular_file(path)) {
      bool exist { std::ranges::any_of(plan_in, [&path](const RenamePlan& plan) {
        return plan.from == path;
      }) };

      if (!exist) {
        plan_in.push_back(RenamePlan {
          .from = path,
          .to = path
        });
      }
    } else if (std::filesystem::is_directory(path)) {
      for (const auto entry : std::filesystem::directory_iterator(path)) {
        if (entry.is_regular_file()) {
          bool exist { std::ranges::any_of(plan_in, [&entry](const RenamePlan& plan) {
            return plan.from == entry.path();
          }) };
          if (!exist) {
            plan_in.push_back(RenamePlan {
              .from = entry.path(),
              .to = entry.path()
            });
          }
        }
      }
    }

    return plan_in;
  }

  return plan_in;
}
