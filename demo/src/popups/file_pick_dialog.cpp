#include "file_pick_dialog.hpp"
#include "mydialog/dialog_builder.hpp"
#include "mydialog/widgets/file_dialog.hpp"
#include <algorithm>
#include <filesystem>

struct FilePickDialogState {
  std::filesystem::path path { std::filesystem::current_path() };
  bool picked { false };
};

void FilePickDialog::run() {
  (
    stack.add<mdlg::DialogBuilder>("File Dialog")
    <= mdlgw::file_dialog(mdlgw::PICK_FILES|mdlgw::PICK_DIRECTORIES, &FilePickDialogState::path, &FilePickDialogState::picked)
    <= mdlgw::ok_button(&FilePickDialogState::picked)
  )
    .with_state(FilePickDialogState {})
    .show();
}

bool FilePickDialog::transformation_pending() const {
  return stack.has_state<FilePickDialogState>();
}

std::vector<RenamePlan> FilePickDialog::transform(std::vector<RenamePlan> plan_in) {
  if (auto state { stack.take_state<FilePickDialogState>() }) {
    auto path { state->path };
    if (std::filesystem::is_regular_file(path)) {
      plan_in.push_back(RenamePlan {
        .from = path,
        .to = path
      });
    } else if (std::filesystem::is_directory(path)) {
      for (const auto entry : std::filesystem::directory_iterator(path)) {
        if (entry.is_regular_file()) {
          plan_in.push_back(RenamePlan {
            .from = entry.path(),
            .to = entry.path()
          });
        }
      }
    }

    std::sort(plan_in.begin(), plan_in.end(), [](const RenamePlan& a, const RenamePlan& b) {
      return a.from < b.from;
    });
    auto last { std::unique(plan_in.begin(), plan_in.end(), [](const RenamePlan& a, const RenamePlan& b) {
      return std::filesystem::equivalent(a.from, b.from);
    }) };
    plan_in.erase(last, plan_in.end());

    return plan_in;
  }

  return plan_in;
}
