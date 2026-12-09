#ifndef INCLUDE_OOPRGR_LIB_mydialogmydialogmy_dialog_hpp_
#define INCLUDE_OOPRGR_LIB_mydialogmydialogmy_dialog_hpp_

#include <any>
#include <cassert>
#include <cstddef>
#include <string>
#include <utility>

namespace mdlg {
  class MyDialog {
  public:
    virtual ~MyDialog() = default;
    MyDialog& set_title(std::string title) {
      this->title = std::move(title);
      return *this;
    };
    [[nodiscard]] const char* get_title() {
      return this->title.c_str();
    };
    void show() { this->shown = true; }
    void hide() { this->shown = false; }
    void close() {
      this->should_close = true;
      this->shown = false;
    }

    MyDialog& with_state(std::nullptr_t state_value) {
      state.reset();
      return *this;
    }

    template<typename T>
    MyDialog& with_state(T state_value) {
      static_assert(std::is_copy_constructible_v<T>, "use aggregative objects as state");
      state = std::move(state_value);
      return *this;
    }

    template<typename T>
    [[nodiscard]] T* get_state() {
      return std::any_cast<T>(&state);
    }

    template<typename T>
    [[nodiscard]] const T* get_state() const {
      return std::any_cast<T>(&state);
    }

    friend class DialogStack;

  private:
    virtual void render() = 0;

    std::any state { nullptr };
    bool shown { false };
    bool should_close { false };

  protected:
    MyDialog() = default;
    MyDialog(std::string title) : title(title) {};
    std::string title { "My Dialog" };
  };
}

#endif
