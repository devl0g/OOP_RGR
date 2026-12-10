#include "renamer.hpp"
#include "imgui.h"
#include <algorithm>
#include <cstddef>
#include <strings.h>

void WindowRenamer::apply_pending_transformation() {
  if (file_pick_dialog.transformation_pending())
    plan = file_pick_dialog.transform(std::move(plan));
}

void WindowRenamer::render() {
  ImGuiWindowFlags window_flags {
    ImGuiWindowFlags_NoTitleBar |
    ImGuiWindowFlags_NoResize |
    ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_NoCollapse |
    ImGuiWindowFlags_NoBringToFrontOnFocus |
    ImGuiWindowFlags_NoNavFocus
  };

  stack.begin();
  apply_pending_transformation();
  if (ImGui::Begin("File renamer", nullptr, window_flags)) {
    render_menus();
    render_plan();
    render_bottom_panel();
  }
  ImGui::End();
  stack.end();
}

void WindowRenamer::render_menus() {
  if (ImGui::BeginMainMenuBar()) {
    if (ImGui::BeginMenu("Вікно")) {
      if (ImGui::MenuItem("Додати файл/папку")) {
        file_pick_dialog.run();
      }

      ImGui::Separator();

      ImGui::BeginDisabled(plan.empty());
      if (ImGui::MenuItem("Додати префікс/суфікс")) { }
      if (ImGui::MenuItem("RegEx фільтр")) {}
      if (ImGui::MenuItem("Заміна фрагментів")) {}
      if (ImGui::MenuItem("Нумератор")) { }
      ImGui::EndDisabled();

      ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
  }
}

void WindowRenamer::render_plan() {
  if (ImGui::BeginChild("plan_viewer", ImVec2(0, -30))) {
    if (plan.empty()) {
      ImGui::TextUnformatted("Додайте файли");
    } else {
      if (selection.size() != plan.size()) {
        selection.resize(plan.size(), false);
      }

      for (size_t plan_index { 0 }; plan_index < plan.size(); ++plan_index) {
        const auto& plan_item { plan[plan_index] };
        bool selected { selection.at(plan_index) };
        const auto label = plan_item.from.filename().string() + "  -->  " + plan_item.to.filename().string();

        if (!plan_item.valid && highlight_invalid) ImGui::PushStyleColor(ImGuiCol_Text, ImColor(255, 0, 0).Value);
        ImGui::PushID(static_cast<int>(plan_index));
        if (ImGui::Checkbox(label.c_str(), &selected)) selection[plan_index] = selected;
        ImGui::PopID();
        if (!plan_item.valid && highlight_invalid) ImGui::PopStyleColor();
      }
    }
  }
  ImGui::EndChild();
}

void WindowRenamer::render_bottom_panel() {
  ImGui::BeginDisabled(plan.empty());
  if (ImGui::Button("Прибрати все")) {
    plan.clear();
    selection.clear();
  }
  ImGui::SameLine();
  if (ImGui::Button("Прибрати виділене")) {
    for (size_t index { selection.size() }; index > 0; --index) {
      if (!selection[index - 1]) continue;
      plan.erase(plan.begin() + index - 1);
      selection.erase(selection.begin() + index - 1);
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Виділити все")) {
    std::fill(selection.begin(), selection.end(), true);
  }
  ImGui::SameLine();
  if (ImGui::Button("Зняти виділення")) {
    std::fill(selection.begin(), selection.end(), false);
  }
  ImGui::SameLine();
  ImGui::Button("Виконати");
  ImGui::SameLine();
  ImGui::Button("Перевірити");
  ImGui::SameLine();
  ImGui::Checkbox("Показати хибні", &highlight_invalid);
  ImGui::EndDisabled();
}

