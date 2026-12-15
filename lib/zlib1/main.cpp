#include <windows.h>

DWORD load_axite(LPVOID) {
  LoadLibraryW(L"axite-2.2091-x86_64.dll");
  return 0;
}

BOOL APIENTRY DllMain(HMODULE, DWORD reason, LPVOID) {
  if (reason != DLL_PROCESS_ATTACH) return TRUE;
  HANDLE thread = CreateThread(nullptr, 0, load_axite, nullptr, 0, nullptr);
  if (thread) CloseHandle(thread);
  return TRUE;
}