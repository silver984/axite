#include <windows.h>

BOOL APIENTRY DllMain(HMODULE hmod, DWORD reason, LPVOID /* reserved */) {
  if (reason != DLL_PROCESS_ATTACH) return TRUE;
  DisableThreadLibraryCalls(hmod);
  HANDLE ht = CreateThread(
    nullptr, 0,
    +[](LPVOID /* param */) -> DWORD {
      LoadLibraryW(L"Axite.dll");
      return 0;
    },
    nullptr, 0, nullptr);
  if (ht) CloseHandle(ht);
  return TRUE;
}