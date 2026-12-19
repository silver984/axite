#include <windows.h>

#include <frida-gum.h>

#include <cstdio>
#include <iostream>
#include <iterator>

namespace axite {

/* forward decl */
void probehit(GumInvocationContext*, gpointer);
/* forward decl */
void launchscan();
/* forward decl */
void createconsole();

GumInterceptor*        interceptor = nullptr;
GumInvocationListener* probe       = nullptr;

/* proc sequence enforcer */
HANDLE he = nullptr;

void init() {
  gum_init_embedded();
  interceptor = gum_interceptor_obtain();
  probe       = gum_make_probe_listener(probehit, nullptr, nullptr);
  gum_interceptor_begin_transaction(interceptor);
  gpointer              addr = reinterpret_cast<gpointer>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "CreateWindowExW"));
  GumAttachReturn const res  = gum_interceptor_attach(interceptor, addr, probe, nullptr);
  gum_interceptor_end_transaction(interceptor);
  if (res != GUM_ATTACH_OK) return;
  he = CreateEventW(nullptr, true, false, nullptr);
  if (!he) return;
  launchscan();
  createconsole();
  /* release wait at probe */
  SetEvent(he);
}

/* invoke upon proc window create */
void probehit(GumInvocationContext* /* ic */, gpointer /* userdata */) {
  if (he) WaitForSingleObject(he, INFINITE);
  gum_interceptor_detach(interceptor, probe);
  g_object_unref(probe);
}

void launchscan() {
  /* create working dir str */
  DWORD const buflen = GetCurrentDirectoryW(0, nullptr);
  if (!buflen) return;
  size_t const bufsize = buflen * sizeof(wchar_t);
  wchar_t*     wdwstr  = reinterpret_cast<wchar_t*>(alloca(bufsize));
  DWORD const  strlen  = GetCurrentDirectoryW(buflen, wdwstr);
  if (!strlen || strlen >= buflen) return;
  /* create scanner file path */
  constexpr wchar_t namewstr[] = L"AxiteScanner.exe";
  size_t const      fpbuflen   = buflen + std::size(namewstr);
  wchar_t*          fpwstr     = reinterpret_cast<wchar_t*>(alloca(fpbuflen * sizeof(wchar_t)));
  int const         fpstrlen   = swprintf(fpwstr, fpbuflen, L"%ls\\%ls", wdwstr, namewstr);
  if (fpstrlen < 0 || static_cast<size_t>(fpstrlen) >= fpbuflen) return;
  /* setup proc create */
  STARTUPINFOW si{};
  si.cb          = sizeof(STARTUPINFOW);
  si.dwFlags     = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  PROCESS_INFORMATION pi{};
  BOOL const          res = CreateProcessW(fpwstr, nullptr, nullptr, nullptr, false, 0, nullptr, wdwstr, &si, &pi);
  if (!res) return;
  WaitForSingleObject(pi.hProcess, INFINITE);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
}

void createconsole() {
  if (!AllocConsole()) return;
  FILE* fp;
  freopen_s(&fp, "CONOUT$", "w", stdout);
  freopen_s(&fp, "CONOUT$", "w", stderr);
  freopen_s(&fp, "CONIN$", "r", stdin);
  std::ios::sync_with_stdio();
}

} /* namespace axite */

BOOL APIENTRY DllMain(HMODULE hmod, DWORD reason, LPVOID /* reserved */) {
  if (reason != DLL_PROCESS_ATTACH) return TRUE;
  DisableThreadLibraryCalls(hmod);
  HANDLE ht = CreateThread(
    nullptr, 0,
    +[](LPVOID /* param */) -> DWORD {
      axite::init();
      return 0;
    },
    nullptr, 0, nullptr);
  if (ht) CloseHandle(ht);
  return TRUE;
}