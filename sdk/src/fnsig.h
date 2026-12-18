#pragma once

namespace axite {

template <typename>
struct fnsig;

template <typename Return, typename... Args>
struct fnsig<Return (*)(Args...)> final {
  fnsig()    = delete;
  using type = Return (*)(Args...);
};

template <typename Class, typename Return, typename... Args>
struct fnsig<Return (Class::*)(Args...)> final {
  fnsig()    = delete;
  using type = Return (*)(Class*, Args...);
};

template <typename Class, typename Return, typename... Args>
struct fnsig<Return (Class::*)(Args...) const> final {
  fnsig()    = delete;
  using type = Return (*)(Class const*, Args...);
};

} // namespace axite