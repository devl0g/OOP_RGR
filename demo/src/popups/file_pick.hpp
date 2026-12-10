#ifndef INCLUDE_OOPRRG_demo_popupsfile_pickfile_pick_hpp_
#define INCLUDE_OOPRRG_demo_popupsfile_pickfile_pick_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../plan.hpp"

class FilePickPopup : public PlanTransformer {
public:
  FilePickPopup() = delete;
  explicit FilePickPopup(mdlg::DialogStack& stack) : stack(stack) {}
  ~FilePickPopup() = default;
  FilePickPopup(const FilePickPopup& other) = delete;
  FilePickPopup& operator=(const FilePickPopup& other) = delete;

  void run();
  [[nodiscard]] bool transformation_pending() const override;
  [[nodiscard]] std::vector<RenamePlan> transform(std::vector<RenamePlan>) override;

private:
  mdlg::DialogStack& stack;
};

#endif
