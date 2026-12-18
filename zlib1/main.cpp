#include <windows.h>

namespace {

DWORD loadaxite(LPVOID) {
  LoadLibraryW(L"Axite.dll");
  return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
  if (fdwReason != DLL_PROCESS_ATTACH) return TRUE;
  DisableThreadLibraryCalls(hinstDLL);
  HANDLE t = CreateThread(nullptr, 0, loadaxite, nullptr, 0, nullptr);
  if (t) CloseHandle(t);
  return TRUE;
}