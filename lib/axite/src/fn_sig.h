#pragma once

namespace axite {

template <typename>
struct fn_sig;

template <typename Return, typename... Args>
struct fn_sig<Return (*)(Args...)> final {
  fn_sig()   = delete;
  using type = Return (*)(Args...);
};

template <typename Class, typename Return, typename... Args>
struct fn_sig<Return (Class::*)(Args...)> final {
  fn_sig()   = delete;
  using type = Return (*)(Class*, Args...);
};

template <typename Class, typename Return, typename... Args>
struct fn_sig<Return (Class::*)(Args...) const> final {
  fn_sig()   = delete;
  using type = Return (*)(Class const*, Args...);
};

template <typename Fn>
using fn_sig_t = fn_sig<Fn>::type;

} // namespace axite