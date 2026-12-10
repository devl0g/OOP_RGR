#ifndef INCLUDE_OOPRRG_demo_popupsregex_filterregex_filter_hpp_
#define INCLUDE_OOPRRG_demo_popupsregex_filterregex_filter_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../plan.hpp"

class RegExFilterPopup : public PlanTransformer {
public:
  RegExFilterPopup() = delete;
  explicit RegExFilterPopup(mdlg::DialogStack& stack) : stack(stack) {}
  ~RegExFilterPopup() = default;
  RegExFilterPopup(const RegExFilterPopup& other) = delete;
  RegExFilterPopup& operator=(const RegExFilterPopup& other) = delete;

  void run();
  [[nodiscard]] bool transformation_pending() const override;
  [[nodiscard]] std::vector<RenamePlan> transform(std::vector<RenamePlan>) override;

private:
  mdlg::DialogStack& stack;
  std::string regex_memory { "^.*/myfile$" };
};

#endif
