#ifndef INCLUDE_OOPRRG_LIB_srcdialog_windowdialog_window_hpp_
#define INCLUDE_OOPRRG_LIB_srcdialog_windowdialog_window_hpp_

#include "imgui.h"

static inline bool BeginWindowDialog(const char* title) {
  return ImGui::Begin(title, nullptr, ImGuiWindowFlags_NoResize|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_AlwaysAutoResize);
}

#endif
