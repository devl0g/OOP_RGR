#ifndef INCLUDE_OOPRRG_LIB_mydialogdialog_builderdialog_builder_hpp_
#define INCLUDE_OOPRRG_LIB_mydialogdialog_builderdialog_builder_hpp_

#include "my_dialog.hpp"
#include <cstdint>
#include <functional>
#include <vector>

namespace mdlg {
  using DialogWidget = std::function<void()>;

  namespace Widgets {
    constexpr uint8_t ACTION_OK { 1 << 0 };
    constexpr uint8_t ACTION_CANCEL { 1 << 1 };
    constexpr uint8_t ACTION_CLOSE { 1 << 2 };

    [[nodiscard]] DialogWidget label(const std::string&& text);
    [[nodiscard]] DialogWidget button(const std::string&& text);
    [[nodiscard]] DialogWidget input();
    [[nodiscard]] DialogWidget actions(uint8_t FLAGS);
  };

  class DialogBuilder : public MyDialog {
  public:
    DialogBuilder() : MyDialog() {}
    explicit DialogBuilder(std::string title) : MyDialog(std::move(title)) {}
    ~DialogBuilder() = default;
    DialogBuilder(const DialogBuilder& other) = delete;
    DialogBuilder& operator=(const DialogBuilder& other) = delete;

  private:
    std::vector<DialogWidget> widgets;
  };
}

#endif
