#ifndef INCLUDE_OOPRRG_LIB_mydialogdialog_builderdialog_builder_hpp_
#define INCLUDE_OOPRRG_LIB_mydialogdialog_builderdialog_builder_hpp_

#include "my_dialog.hpp"
#include <cstdint>
#include <functional>
#include <vector>

namespace mdlg {
  class DialogBuilder;

  using DialogWidget = std::function<void(DialogBuilder&)>;
  using ActionCallback = std::function<void()>;
  using ActionCallbackEx = std::function<void(DialogBuilder&)>;
  using TextCallback = std::function<std::string()>;
  using TextCallbackEx = std::function<std::string(DialogBuilder&)>;

  class DialogBuilder : public MyDialog {
  public:
    DialogBuilder() : MyDialog() {}
    explicit DialogBuilder(std::string title) : MyDialog(std::move(title)) {}
    ~DialogBuilder() = default;
    DialogBuilder(const DialogBuilder& other) = delete;
    DialogBuilder& operator=(const DialogBuilder& other) = delete;

    DialogBuilder& operator<(DialogWidget&& widget);
    DialogBuilder& operator<=(DialogWidget&& widget);

  private:
    std::vector<DialogWidget> widgets;

    void render() override;
  };

  namespace internal {
    void __draw_input_string(const std::string& label, std::string& state_field);
  }

  namespace Widgets {
    constexpr uint8_t ACTION_OK { 1 << 0 };
    constexpr uint8_t ACTION_CANCEL { 1 << 1 };
    constexpr uint8_t ACTION_CLOSE { 1 << 2 };

    TextCallback txt(std::string&& val);
    [[nodiscard]] DialogWidget label(TextCallback&& text_callback);
    [[nodiscard]] DialogWidget label(TextCallbackEx&& text_callback);
    [[nodiscard]] DialogWidget button(TextCallback&& text, ActionCallback&& click_callback = [](){});
    [[nodiscard]] DialogWidget button(TextCallback&& text, ActionCallbackEx&& click_callback);
    [[nodiscard]] DialogWidget button(TextCallbackEx&& text, ActionCallback&& click_callback = [](){});
    [[nodiscard]] DialogWidget button(TextCallbackEx&& text, ActionCallbackEx&& click_callback);
    [[nodiscard]] DialogWidget actions(uint8_t button_flags = ACTION_CLOSE);

    template<typename T>
    [[nodiscard]] DialogWidget input(std::string&& label, std::string T::* state_field) {
      return [l = std::move(label), state_field](DialogBuilder& builder) {
        if (T* state { builder.get_state<T>() }) {
          mdlg::internal::__draw_input_string(l, (*state).*state_field);
        }
      };
    }
  };
}

namespace mdlgw = mdlg::Widgets;

#endif
