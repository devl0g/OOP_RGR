#ifndef INCLUDE_OOPRRG_LIB_widgetsfile_dialogfile_dialog_hpp_
#define INCLUDE_OOPRRG_LIB_widgetsfile_dialogfile_dialog_hpp_

#include "../dialog_builder.hpp"
#include <cstdint>
#include <filesystem>
#include <vector>

namespace mdlg {
  namespace internal {
    struct InternalFileDialogState {
      bool loaded_metadata { false };
      bool path_is_file { false };
      bool path_is_exists { true };
      bool loaded_content { false };
      std::vector<std::filesystem::path> files;
      std::vector<std::filesystem::path> directories;
    };

    void load_file_dialog_metadata(const std::filesystem::path& pointed_path, InternalFileDialogState& internal_state);
    void load_file_dialog_content(const std::filesystem::path& pointed_path, InternalFileDialogState& internal_state);
    void render_file_dialog(uint8_t dialog_pick, std::filesystem::path& path, bool& is_picked, InternalFileDialogState& internal_state);
  }

  namespace Widgets {
    constexpr uint8_t PICK_FILES = (1 << 0);
    constexpr uint8_t PICK_DIRECTORIES = (1 << 1);

    template<typename T>
    [[nodiscard]] DialogWidget file_dialog(uint8_t dialog_pick, std::filesystem::path T::* path_state_field, bool T::* is_picked_indicator_state_field) {
      return [
        dialog_pick,
        path_state_field,
        is_picked_indicator_state_field,
        internal_state = internal::InternalFileDialogState{ 0 }
      ](DialogBuilder& builder) mutable {
        if (T* state { builder.get_state<T>() }) {
          mdlg::internal::render_file_dialog(dialog_pick, state->*path_state_field, state->*is_picked_indicator_state_field, internal_state);
        }
      };
    }
  }
}

#endif
