#include <whiskey/addr.h>

#include <windows.h>

namespace wsky {

uintptr_t base_addr(wchar_t const* name) {
  return reinterpret_cast<uintptr_t>(GetModuleHandleW(name));
}

uintptr_t resolve_fn_addr(char const* type, char const* fn_sig) {
  // todo
  return 0x0;
}

} // namespace wsky