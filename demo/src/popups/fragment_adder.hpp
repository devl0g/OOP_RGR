#ifndef INCLUDE_OOPRRG_demo_popupsfragment_adderfragment_adder_hpp_
#define INCLUDE_OOPRRG_demo_popupsfragment_adderfragment_adder_hpp_

#include "mydialog/dialog_stack.hpp"
#include "../plan.hpp"

class FragmentAdderPopup : public PlanTransformer {
public:
  FragmentAdderPopup() = delete;
  explicit FragmentAdderPopup(mdlg::DialogStack& stack) : stack(stack) {}
  ~FragmentAdderPopup() = default;
  FragmentAdderPopup(const FragmentAdderPopup& other) = delete;
  FragmentAdderPopup& operator=(const FragmentAdderPopup& other) = delete;

  void run();
  [[nodiscard]] bool transformation_pending() const override;
  [[nodiscard]] std::vector<RenamePlan> transform(std::vector<RenamePlan>) override;

private:
  mdlg::DialogStack& stack;
};

#endif
