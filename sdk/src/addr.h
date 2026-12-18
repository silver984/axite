#pragma once

#include <cstdint>

namespace axite {

uintptr_t libbaseaddr(wchar_t const* name = nullptr);
uintptr_t resolvefnaddr(char const* fnsig);

} // namespace axite