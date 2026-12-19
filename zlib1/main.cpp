#include <windows.h>

namespace {

DWORD worker(LPVOID) {
  HMODULE hmodaxite     = LoadLibraryW(L"Axite.dll");
  using fnaxiteinit     = void (*)();
  fnaxiteinit axiteinit = reinterpret_cast<fnaxiteinit>(GetProcAddress(hmodaxite, "axiteinit"));
  axiteinit();
  return 0;
}

} /* unnamed namespace */

BOOL APIENTRY DllMain(HMODULE hmod, DWORD reason, LPVOID) {
  if (reason != DLL_PROCESS_ATTACH)
    return TRUE;
  DisableThreadLibraryCalls(hmod);
  HANDLE hthread = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
  if (hthread)
    CloseHandle(hthread);
  return TRUE;
}