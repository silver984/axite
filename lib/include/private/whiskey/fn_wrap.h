#pragma once

#include <whiskey/addr.h>
#include <whiskey/fn_sig.h>

#include <utility>
#include <vector>

namespace wsky {

class fn_wrap_base {
  friend class fn_wrap_handler;

 public:
  fn_wrap_base();

 protected:
  virtual void _resolve() = 0;
};

template <typename Fn>
class fn_wrap final : public fn_wrap_base {
 public:
  fn_wrap(char const* id)
    : _id(id) {}

  template <typename... Args>
  decltype(auto) operator()(Args&&... args) const {
    return _fn(std::forward<Args>(args)...);
  }

 protected:
  void _resolve() override { _fn = reinterpret_cast<fn_sig_t<Fn>>(resolve_fn_addr(_id)); }

 private:
  fn_sig_t<Fn> _fn = nullptr;
  char const*  _id;
};

class fn_wrap_handler final {
 private:
  fn_wrap_handler() = default;

 public:
  static fn_wrap_handler* get();

  void push(fn_wrap_base* ptr);
  void resolve_all_and_clear();

 private:
  std::vector<fn_wrap_base*> _avail;
};

} // namespace wsky