#include "renamer.hpp"
#include "imgui.h"
#include <cstddef>
#include <strings.h>

void WindowRenamer::apply_pending_transformation() {
  if (fragment_adder_popup.transformation_pending()) plan = fragment_adder_popup.transform(std::move(plan));
  if (file_pick_popup.transformation_pending()) plan = file_pick_popup.transform(std::move(plan));
  if (regex_filter_popup.transformation_pending()) plan = regex_filter_popup.transform(std::move(plan));
  if (fragments_replacer_popup.transformation_pending()) plan = fragments_replacer_popup.transform(std::move(plan));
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
        file_pick_popup.run();
      }

      ImGui::Separator();

      ImGui::BeginDisabled(plan.empty());
      if (ImGui::MenuItem("Додати префікс/суфікс")) fragment_adder_popup.run();
      if (ImGui::MenuItem("RegEx фільтр")) regex_filter_popup.run();
      if (ImGui::MenuItem("Заміна фрагментів")) fragments_replacer_popup.run();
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
      for (size_t plan_index { 0 }; plan_index < plan.size(); ++plan_index) {
        auto& plan_item { plan[plan_index] };
        const auto label = plan_item.from.filename().string() + "  -->  " + plan_item.to.filename().string();

        if (!plan_item.valid && highlight_invalid) ImGui::PushStyleColor(ImGuiCol_Text, ImColor(255, 0, 0).Value);
        ImGui::PushID(static_cast<int>(plan_index));
        ImGui::Checkbox(label.c_str(), &plan_item.selected);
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
  }
  ImGui::SameLine();
  if (ImGui::Button("Прибрати виділене")) {
    for (size_t index { plan.size() }; index > 0; --index) {
      if (!plan[index - 1].selected) continue;
      plan.erase(plan.begin() + index - 1);
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Виділити все")) {
    for (auto& plan_item : plan) {
      plan_item.selected = true;
    }
  }
  ImGui::SameLine();
  if (ImGui::Button("Зняти виділення")) {
    for (auto& plan_item : plan) {
      plan_item.selected = false;
    }
  }
  ImGui::SameLine();
  ImGui::Button("Виконати");
  ImGui::SameLine();
  ImGui::Button("Перевірити");
  ImGui::SameLine();
  ImGui::Checkbox("Показати хибні", &highlight_invalid);
  ImGui::EndDisabled();
}

