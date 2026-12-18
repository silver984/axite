#include <windows.h>

BOOL APIENTRY DllMain(HMODULE hnd, DWORD reason, LPVOID /* reserved */) {
  if (reason != DLL_PROCESS_ATTACH) return TRUE;
  DisableThreadLibraryCalls(hnd);
  HANDLE t = CreateThread(
    nullptr, 0,
    +[](LPVOID) -> DWORD {
      LoadLibraryW(L"Axite.dll");
      return 0;
    },
    nullptr, 0, nullptr);
  if (t) CloseHandle(t);
  return TRUE;
}