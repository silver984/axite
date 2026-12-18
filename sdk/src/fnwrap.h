#pragma once

#include "addr.h"
#include "fnsig.h"

#include <utility>
#include <vector>

namespace axite {

class fnwrapbase {
  friend class fnwraphndlr;

 public:
  fnwrapbase();

 protected:
  virtual void _resolve() = 0;
};

template <typename Fn>
class fnwrap final : public fnwrapbase {
 public:
  fnwrap(char const* id)
    : _id(id) {}

  template <typename... Args>
  decltype(auto) operator()(Args&&... args) const {
    return _fn(std::forward<Args>(args)...);
  }

 protected:
  void _resolve() override { _fn = reinterpret_cast<fnsig<Fn>::type>(resolvefnaddr(_id)); }

 private:
  fnsig<Fn>::type _fn = nullptr;
  char const*     _id;
};

class fnwraphndlr final {
 private:
  fnwraphndlr() = default;

 public:
  static fnwraphndlr* get();

  void push(fnwrapbase* ptr);
  void resolveall();

 private:
  std::vector<fnwrapbase*> _avail;
};

} // namespace axite