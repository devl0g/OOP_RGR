#ifndef INCLUDE_OOPRRG_LIB_mydialogmessage_boxmessage_box_hpp_
#define INCLUDE_OOPRRG_LIB_mydialogmessage_boxmessage_box_hpp_

#include "mydialog/my_dialog.hpp"
#include <string>
#include <string_view>

namespace mdlg {
  enum class MessageBoxType : char {
    INFO,
    WARNING,
    ERROR
  };

  constexpr std::string_view messagebox_type_to_string(MessageBoxType type) {
    switch (type) {
    case MessageBoxType::INFO: return "Information";
    case MessageBoxType::WARNING: return "Warning";
    case MessageBoxType::ERROR: return "Error";
    }
    return "";
  }

  class MessageBoxDialog : public MyDialog {
  public:
    MessageBoxDialog(MessageBoxType type, std::string message) : message(message), MyDialog(messagebox_type_to_string(type)) {}
    ~MessageBoxDialog() = default;
    MessageBoxDialog(const MessageBoxDialog& other) = delete;
    MessageBoxDialog& operator=(const MessageBoxDialog& other) = delete;

  private:
    void render() override;

    std::string message { "" };
  };
}

#endif
