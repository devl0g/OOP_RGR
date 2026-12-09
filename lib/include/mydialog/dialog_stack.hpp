#ifndef INCLUDE_OOPRRG_LIB_mydialogdialogstackdialog_stack_hpp_
#define INCLUDE_OOPRRG_LIB_mydialogdialogstackdialog_stack_hpp_

#include <any>
#include <concepts>
#include <cstddef>
#include <memory>
#include <optional>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace mdlg {
  class MyDialog;

  class DialogStack {
  public:
    DialogStack() = default;
    ~DialogStack() = default;
    DialogStack(const DialogStack& other) = delete;
    DialogStack& operator=(const DialogStack& other) = delete;
  
    template<std::derived_from<MyDialog> T, class... Args>
    T& add(Args&&... args) {
      return static_cast<T&>(append(std::make_unique<T>(std::forward<Args>(args)...)));
    }

    MyDialog& append(std::unique_ptr<MyDialog>&& dialog);
    DialogStack& operator+=(std::unique_ptr<MyDialog>&& dialog);
    void begin();
    void end();

    template<class T>
    [[nodiscard]] std::optional<T> take_state() {
      const auto index { std::type_index(typeid(T)) };
      auto node { saved_states.extract(index) };
      if (node.empty()) return std::nullopt;
      return std::any_cast<T>(std::move(node.mapped()));
    }

    template<class T>
    [[nodiscard]] bool has_state() const {
      return saved_states.contains(std::type_index(typeid(T)));
    }

  private:
    void render();

    std::unordered_map<std::type_index, std::any> saved_states;
    std::vector<std::unique_ptr<MyDialog>> dialogs;
    size_t opened { 0 };
  };
}

#endif
