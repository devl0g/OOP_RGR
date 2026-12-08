#ifndef INCLUDE_OOPRRG_LIB_mydialogdialogstackdialog_stack_hpp_
#define INCLUDE_OOPRRG_LIB_mydialogdialogstackdialog_stack_hpp_

#include <concepts>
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
  
    template<std::derived_from<MyDialog> T, class... Args>
    T& add(Args&&... args) {
      return static_cast<T&>(append(std::make_unique<T>(std::forward<Args>(args)...)));
    }

    MyDialog& append(std::unique_ptr<MyDialog>&& dialog);
    DialogStack& operator+=(std::unique_ptr<MyDialog>&& dialog);
    void begin();
    void end();

  private:
    void render();
    std::vector<std::unique_ptr<MyDialog>> dialogs;
    size_t opened { 0 };
  };
}

#endif
