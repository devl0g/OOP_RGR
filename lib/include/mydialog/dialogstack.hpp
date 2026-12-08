#ifndef INCLUDE_OOPRRG_LIB_mydialogdialogstackdialogstack_hpp_
#define INCLUDE_OOPRRG_LIB_mydialogdialogstackdialogstack_hpp_

#include <cstddef>
#include <memory>
#include <vector>

namespace MyDialog {
  class MyDialog;

  class DialogStack {
  public:
    DialogStack() = default;
    ~DialogStack() = default;
    DialogStack(const DialogStack& other) = delete;
    DialogStack& operator=(const DialogStack& other) = delete;

    MyDialog& append(std::unique_ptr<MyDialog>&& dialog);
    MyDialog& operator+=(std::unique_ptr<MyDialog>&& dialog) { return this->append(std::move(dialog)); }
    void begin();
    void end();

  private:
    void render();
    std::vector<std::unique_ptr<MyDialog>> dialogs;
    size_t opened { 0 };
  };
}

#endif
