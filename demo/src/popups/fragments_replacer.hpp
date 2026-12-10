#ifndef INCLUDE_OOPRRG_demo_popupsfragments_replacerfragments_replacer_hpp_
#define INCLUDE_OOPRRG_demo_popupsfragments_replacerfragments_replacer_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../plan.hpp"

class FragmentsReplacerPopup : public PlanTransformer {
public:
  FragmentsReplacerPopup() = delete;
  explicit FragmentsReplacerPopup(mdlg::DialogStack& stack) : stack(stack) {}
  ~FragmentsReplacerPopup() = default;
  FragmentsReplacerPopup(const FragmentsReplacerPopup& other) = delete;
  FragmentsReplacerPopup& operator=(const FragmentsReplacerPopup& other) = delete;

  void run();
  [[nodiscard]] bool transformation_pending() const override;
  [[nodiscard]] std::vector<RenamePlan> transform(std::vector<RenamePlan>) override;

private:
  mdlg::DialogStack& stack;
  std::string from_memory { "" };
  std::string to_memory { "" };
};

#endif
