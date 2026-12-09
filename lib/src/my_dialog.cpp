#include "mydialog/my_dialog.hpp"
#include "dialog_window.hpp"
#include <string>

namespace mdlg {
  MyDialog::MyDialog() : MyDialog("My Dialog") {};

  MyDialog::MyDialog(std::string_view title) {
    title_id = std::to_string(title_window_id());
    set_title(std::move(title));
  }

  MyDialog& MyDialog::set_title(std::string_view title) {
    this->title = std::string(title).append("##").append(title_id);
    return *this;
  };
}
