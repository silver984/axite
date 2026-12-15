#include "addr.h"
#include "fn_wrap.h"

#include <cstdlib>
#include <windows.h>

#include <cstdio>
#include <iostream>
#include <print>

namespace axite {

void setup() {
  std::system("AxiteScanner");

  if (AllocConsole()) {
    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONOUT$", "w", stderr);
    freopen_s(&fp, "CONIN$", "r", stdin);
    std::ios::sync_with_stdio();
  }

  std::println("{:#x} | {:#x} | {:#x}", base_addr(L"GeometryDash.exe"), base_addr(L"libcocos2d.dll"), base_addr(nullptr));
  fn_wrap_handler::get()->resolve_all_and_clear();
}

} // namespace axite

BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    axite::setup();
    return TRUE;
  }
  return TRUE;
}