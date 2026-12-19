#include <axite/addr.h>

#include <windows.h>

namespace axite {

uintptr_t libbaseaddr(wchar_t const* name) {
  return reinterpret_cast<uintptr_t>(GetModuleHandleW(name));
}

uintptr_t resolvefnaddr(char const* fnsig) {
  // todo
  return 0x0;
}

} // namespace axite