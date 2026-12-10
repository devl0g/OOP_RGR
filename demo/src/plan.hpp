#ifndef INCLUDE_OOPRRG_demo_srcplanplan_hpp_
#define INCLUDE_OOPRRG_demo_srcplanplan_hpp_

#include <filesystem>
#include <vector>

struct RenamePlan {
  std::filesystem::path from { "" };
  std::filesystem::path to { "" };
  bool valid { false };
  bool selected { false };
};

class PlanTransformer {
public:
  virtual ~PlanTransformer() = default;
  [[nodiscard]] virtual bool transformation_pending() const = 0;
  [[nodiscard]] virtual std::vector<RenamePlan> transform(std::vector<RenamePlan>) = 0;
};

#endif
