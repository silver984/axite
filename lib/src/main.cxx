#include <whiskey/addr.h>

#include <windows.h>

#include <cstdio>
#include <iostream>
#include <print>

namespace wsky {

void setup() {
  if (!AllocConsole()) return;

  FILE* fp;
  freopen_s(&fp, "CONOUT$", "w", stdout);
  freopen_s(&fp, "CONOUT$", "w", stderr);
  freopen_s(&fp, "CONIN$", "r", stdin);

  std::ios::sync_with_stdio();

  // just to see
  std::println("{:#x} | {:#x} | {:#x}", base_addr(L"GeometryDash.exe"), base_addr(L"libcocos2d.dll"), base_addr(nullptr));
}

} // namespace wsky

BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    wsky::setup();
    return TRUE;
  }

  return TRUE;
}