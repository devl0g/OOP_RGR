#ifndef INCLUDE_OOPRGR_LIB_mydialogmydialogmydialog_hpp_
#define INCLUDE_OOPRGR_LIB_mydialogmydialogmydialog_hpp_

namespace MyDialog {
  class MyDialog {
  public:
    virtual ~MyDialog() = default;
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
  };
}

#endif
