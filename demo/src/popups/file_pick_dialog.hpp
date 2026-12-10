#ifndef INCLUDE_OOPRRG_demo_popupsdirectory_dialogdirectory_dialog_hpp_
#define INCLUDE_OOPRRG_demo_popupsdirectory_dialogdirectory_dialog_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../plan.hpp"

class FilePickDialog : public PlanTransformer {
public:
  FilePickDialog() = delete;
  explicit FilePickDialog(mdlg::DialogStack& stack) : stack(stack) {}
  ~FilePickDialog() = default;
  FilePickDialog(const FilePickDialog& other) = delete;
  FilePickDialog& operator=(const FilePickDialog& other) = delete;

  void run();
  [[nodiscard]] bool transformation_pending() const override;
  [[nodiscard]] std::vector<RenamePlan> transform(std::vector<RenamePlan>) override;

private:
  mdlg::DialogStack& stack;
};

#endif
