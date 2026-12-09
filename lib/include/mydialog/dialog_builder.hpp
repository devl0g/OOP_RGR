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
    explicit DialogBuilder(std::string_view title) : MyDialog(std::move(title)) {}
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
    void render_input_string(const std::string& label, std::string& state_field);
    void render_ok_button(DialogBuilder& builder, bool accessible);
  }

  namespace Widgets {
    constexpr uint8_t ACTION_OK { 1 << 0 };
    constexpr uint8_t ACTION_CANCEL { 1 << 1 };
    constexpr uint8_t ACTION_CLOSE { 1 << 2 };

    TextCallback txt(std::string&& val);
    [[nodiscard]] DialogWidget label(TextCallback&& text_callback);
    [[nodiscard]] DialogWidget label(TextCallbackEx&& text_callback);
    [[nodiscard]] DialogWidget button(TextCallback&& text_callback, ActionCallback&& click_callback = [](){});
    [[nodiscard]] DialogWidget button(TextCallback&& text_callback, ActionCallbackEx&& click_callback);
    [[nodiscard]] DialogWidget button(TextCallbackEx&& text_callback, ActionCallback&& click_callback = [](){});
    [[nodiscard]] DialogWidget button(TextCallbackEx&& text_callback, ActionCallbackEx&& click_callback);
    [[nodiscard]] DialogWidget actions(uint8_t button_flags = ACTION_CLOSE);

    template<typename T>
    [[nodiscard]] DialogWidget input(TextCallback&& text_callback, std::string T::* state_field) {
      return [tcb = std::move(text_callback), state_field](DialogBuilder& builder) {
        if (T* state { builder.get_state<T>() }) {
          mdlg::internal::render_input_string(tcb(), (*state).*state_field);
        }
      };
    }

    template<typename T>
    [[nodiscard]] DialogWidget input(TextCallbackEx&& text_callback, std::string T::* state_field) {
      return [tcb = std::move(text_callback), state_field](DialogBuilder& builder) {
        if (T* state { builder.get_state<T>() }) {
          mdlg::internal::render_input_string(tcb(builder), state->*state_field);
        }
      };
    }

    template<typename T>
    [[nodiscard]] DialogWidget ok_button(bool T::* accessible_indicator) {
      return [accessible_indicator](DialogBuilder& builder) {
        if (T* state { builder.get_state<T>() }) {
          internal::render_ok_button(builder, state->*accessible_indicator);
        }
      };
    }
  };
}

namespace mdlgw = mdlg::Widgets;

#endif
