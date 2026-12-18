#include <windows.h>

// #include <libloaderapi.h>
// #include <tlhelp32.h>

#include <frida-gum.h>

#include <cstdio>
#include <filesystem>
#include <iostream>

namespace axite {

GumInterceptor* interceptor = nullptr;

using fn_CreateWindowExW = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
using fn_ExitProcess     = VOID(WINAPI*)(UINT);

fn_CreateWindowExW proto_CreateWindowExW = nullptr;
fn_ExitProcess     proto_ExitProcess     = nullptr;

gpointer addr_CreateWindowExW = nullptr;
gpointer addr_ExitProcess     = nullptr;

bool volatile scandone = false;

HWND WINAPI det_CreateWindowExW(DWORD p1, LPCWSTR p2, LPCWSTR p3, DWORD p4, int p5, int p6, int p7, int p8, HWND p9, HMENU p10,
                                HINSTANCE p11, LPVOID p12) {
  while (scandone != true) {}
  return proto_CreateWindowExW(p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11, p12);
}

/* forward decl */
void shutdown();

VOID WINAPI det_ExitProcess(UINT p1) {
  shutdown();
  proto_ExitProcess(p1);
}

/* forward decl */
void launchscan();

void init() {
  gum_init_embedded();
  interceptor          = gum_interceptor_obtain();
  HMODULE user32dll    = GetModuleHandleW(L"user32.dll");
  HMODULE kernel32dll  = GetModuleHandleW(L"kernel32.dll");
  addr_CreateWindowExW = reinterpret_cast<gpointer>(GetProcAddress(user32dll, "CreateWindowExW"));
  addr_ExitProcess     = reinterpret_cast<gpointer>(GetProcAddress(kernel32dll, "ExitProcess"));
  gum_interceptor_begin_transaction(interceptor);
  gum_interceptor_replace(interceptor, addr_CreateWindowExW, reinterpret_cast<gpointer>(&det_CreateWindowExW),
                          reinterpret_cast<gpointer*>(&proto_CreateWindowExW), nullptr);
  gum_interceptor_replace(interceptor, addr_ExitProcess, reinterpret_cast<gpointer>(&det_ExitProcess),
                          reinterpret_cast<gpointer*>(&proto_ExitProcess), nullptr);
  gum_interceptor_end_transaction(interceptor);
  launchscan();
  if (!AllocConsole()) return;
  FILE* fp;
  freopen_s(&fp, "CONOUT$", "w", stdout);
  freopen_s(&fp, "CONOUT$", "w", stderr);
  freopen_s(&fp, "CONIN$", "r", stdin);
  std::ios::sync_with_stdio();
}

void shutdown() {
  g_object_unref(interceptor);
  gum_deinit_embedded();
}

void launchscan() {
  wchar_t                     wstr[MAX_PATH]{};
  const DWORD                 len = GetModuleFileNameW(nullptr, wstr, MAX_PATH);
  std::error_code             ec;
  std::filesystem::path const modpath(wstr);
  std::filesystem::path const path     = std::filesystem::weakly_canonical(modpath.parent_path() / L"AxiteScanner.exe", ec);
  std::wstring const          pathwstr = path.wstring();
  std::wstring const          wdwstr   = path.parent_path().wstring();
  STARTUPINFOW                si{sizeof(STARTUPINFOW)};
  si.dwFlags     = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  PROCESS_INFORMATION pi{};
  CreateProcessW(pathwstr.c_str(), nullptr, nullptr, nullptr, FALSE, 0, nullptr, wdwstr.c_str(), &si, &pi);
  WaitForSingleObject(pi.hProcess, INFINITE);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  scandone = true;
}

} /* namespace axite */

BOOL APIENTRY DllMain(HMODULE hnd, DWORD reason, LPVOID /* reserved */) {
  if (reason != DLL_PROCESS_ATTACH) return TRUE;
  DisableThreadLibraryCalls(hnd);
  HANDLE t = CreateThread(
    nullptr, 0,
    +[](LPVOID) -> DWORD {
      axite::init();
      return 0;
    },
    nullptr, 0, nullptr);
  if (t) CloseHandle(t);
  return TRUE;
}