#ifndef OOPRRG_LIB_mydialogclosure_dialogclosure_dialog_hpp_
#define OOPRRG_LIB_mydialogclosure_dialogclosure_dialog_hpp_

#include "my_dialog.hpp"
#include <functional>

namespace MyDialog {
  class ClosureDialog : public MyDialog {
  public:
    explicit ClosureDialog(std::function<void (ClosureDialog&)> render_closure) : ClosureDialog("My Closure Dialog", render_closure) {};
    ClosureDialog(std::string title, std::function<void (ClosureDialog&)> render_closure) : render_closure(render_closure), MyDialog(title) {};
    ~ClosureDialog() = default;

  private:
    void render() override;

    std::function<void (ClosureDialog&)> render_closure { [](ClosureDialog&){} };
  };
}

#endif
