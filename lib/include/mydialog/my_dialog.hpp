#ifndef INCLUDE_OOPRGR_LIB_mydialogmydialogmy_dialog_hpp_
#define INCLUDE_OOPRGR_LIB_mydialogmydialogmy_dialog_hpp_

#include <string>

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

    friend class DialogStack;

  private:
    bool shown { false };
    bool should_close { false };
    virtual void render() = 0;

  protected:
    MyDialog() = default;
    MyDialog(std::string title) : title(title) {};
    std::string title { "My Dialog" };
  };
}

#endif
