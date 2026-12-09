#ifndef INCLUDE_OOPRRG_LIB_srcdialog_windowdialog_window_hpp_
#define INCLUDE_OOPRRG_LIB_srcdialog_windowdialog_window_hpp_

#include "imgui.h"
#include <cstddef>

static inline size_t title_window_id() {
  static size_t id { 1 };
  return id++;
}

static inline bool BeginWindowDialog(const char* title) {
  return ImGui::Begin(title, nullptr, ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_AlwaysAutoResize);
}

#endif
