#ifndef OOPRRG_LIB_mydialogclosure_dialogclosure_dialog_hpp_
#define OOPRRG_LIB_mydialogclosure_dialogclosure_dialog_hpp_

#include "my_dialog.hpp"
#include <functional>

namespace mdlg {
  class ClosureDialog : public MyDialog {
  public:
    explicit ClosureDialog(std::function<void (ClosureDialog&)> render_closure) : ClosureDialog("My Closure Dialog", std::move(render_closure)) {}
    ClosureDialog(std::string_view title, std::function<void (ClosureDialog&)>&& render_closure) : render_closure(render_closure), MyDialog(std::move(title)) {}
    ~ClosureDialog() = default;

    ClosureDialog& add_close_button() {
      close_button = true;
      return *this;
    }

  private:
    std::function<void (ClosureDialog&)> render_closure { [](ClosureDialog&){} };
    bool close_button { false };

    void render() override;
  };
}

#endif
