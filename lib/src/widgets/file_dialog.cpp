#include "mydialog/widgets/file_dialog.hpp"
#include "imgui.h"
#include <filesystem>

namespace mdlg {
  namespace internal {
    void load_file_dialog_metadata(const std::filesystem::path& pointed_path, InternalFileDialogState& internal_state) {
      if (internal_state.loaded_metadata) return;

      internal_state.path_is_file = false;
      internal_state.path_is_exists = false;

      if (std::filesystem::exists(pointed_path)) {
        if (std::filesystem::is_regular_file(pointed_path)) {
          internal_state.path_is_file = true;
          internal_state.path_is_exists = true;
        } else if (std::filesystem::is_directory(pointed_path)) {
          internal_state.path_is_file = false;
          internal_state.path_is_exists = true;
        } else {
          internal_state.path_is_file = false;
          internal_state.path_is_exists = false;
        }
      }

      internal_state.loaded_metadata = true;
    }

    void load_file_dialog_content(const std::filesystem::path& pointed_path, InternalFileDialogState& internal_state) {
      if (internal_state.loaded_content) return;
      if (!internal_state.loaded_metadata) load_file_dialog_metadata(pointed_path, internal_state);

      internal_state.files.clear();
      internal_state.directories.clear();

      if (!internal_state.path_is_exists) {
        internal_state.loaded_content = true;
        return;
      }

      std::filesystem::path directory_path { pointed_path };
      if (internal_state.path_is_file) {
        directory_path = directory_path.parent_path();
      }

      try {
        for (const auto entity : std::filesystem::directory_iterator(directory_path)) {
          if (entity.is_regular_file())
            internal_state.files.push_back(entity.path());
          else if (entity.is_directory())
            internal_state.directories.push_back(entity.path());
        }

        internal_state.loaded_content = true;
      } catch (const std::filesystem::filesystem_error&) {
        internal_state.path_is_exists = false;
      }
    }

    void render_file_dialog(uint8_t dialog_pick, std::filesystem::path& path, bool& is_picked, InternalFileDialogState& internal_state) {
      if (path.is_relative())
        path = std::filesystem::absolute(path);
      if (!path.has_filename())
        path = path.parent_path();

      if (!internal_state.loaded_metadata)
        load_file_dialog_metadata(path, internal_state);
      if (!internal_state.loaded_content)
        load_file_dialog_content(path, internal_state);

      if (dialog_pick & Widgets::PICK_FILES && internal_state.path_is_file && internal_state.path_is_exists) {
        is_picked = true;
      } else if (dialog_pick & Widgets::PICK_DIRECTORIES && !internal_state.path_is_file && internal_state.path_is_exists) {
        is_picked = true;
      } else {
        is_picked = false;
      }

      ImGui::TextUnformatted(path.c_str());

      if (internal_state.path_is_exists) {
        if (ImGui::BeginChild("file_dialog_directory_content", ImVec2(0, 300.0f))) {
          if (path.parent_path() != path) {
            if (ImGui::Selectable("..", false)) {
              path = path.parent_path();
              internal_state.loaded_metadata = false;
              internal_state.loaded_content = false;
            }
          }

          for (const auto item : internal_state.directories) {
            if (ImGui::Selectable((std::string("D ") + item.filename().c_str()).c_str(), false) && internal_state.loaded_metadata) {
              path = item;
              internal_state.loaded_metadata = false;
              internal_state.loaded_content = false;
            }
          }

          if (dialog_pick & Widgets::PICK_FILES) {
            for (const auto item : internal_state.files) {
              if (ImGui::Selectable((std::string("F ") + item.filename().c_str()).c_str(), item == path) && internal_state.loaded_metadata && item != path) {
                path = item;
                internal_state.loaded_metadata = false;
              }
            }
          }
        }
        ImGui::EndChild();
      } else {
        if (ImGui::Button("..")) {
          path = path.parent_path();
          internal_state.loaded_metadata = false;
          internal_state.loaded_content = false;
        }
        ImGui::SameLine();
        ImGui::Text(" Directory not found");
      }
    }
  }
}
