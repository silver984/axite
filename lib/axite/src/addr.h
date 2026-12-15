#pragma once

#include <cstdint>

namespace axite {

uintptr_t base_addr(wchar_t const* name);
uintptr_t resolve_fn_addr(char const* fn_sig);

} // namespace axite