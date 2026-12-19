#include <axite/export.h>

#include <windows.h>

#include <frida-gum.h>

#include <filesystem>

namespace fs = std::filesystem;

namespace {

HANDLE                 hevent      = nullptr; /* event used to block main thread */
GumInterceptor*        gumceptor   = nullptr;
GumInvocationListener* gumlistener = nullptr;

/* invoked upon `user32.CreateWindowExW`  */
/* ignored by scanner (diff mem space) */
void probehit(GumInvocationContext*, void*) {
  /* this blocks the thread `user32.CreateWindowExW` is called upon */
  /* which should be the main thread */
  WaitForSingleObject(hevent, INFINITE);
}

/* thread blocking */
void launchscan() {
  std::error_code ec;
  fs::path const  cwd = fs::current_path(ec);
  if (ec)
    return;
  fs::path const      fp = cwd / "AxiteScanner.exe";
  std::wstring const  cwdwstr(cwd);
  std::wstring const  fpwstr(fp);
  STARTUPINFOW        si{};
  PROCESS_INFORMATION pi{};
  si.cb          = sizeof(STARTUPINFOW);
  si.dwFlags     = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  if (!CreateProcessW(fpwstr.c_str(), nullptr, nullptr, nullptr, false, 0, nullptr, cwdwstr.c_str(), &si, &pi))
    return;
  WaitForSingleObject(pi.hProcess, INFINITE);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
}

} /* unnamed namespace */

extern "C" AXITE_EXPORT void axiteinit() {
  HMODULE hmoduser32 = GetModuleHandleW(L"user32.dll");
  if (!hmoduser32)
    return;
  void* addr = reinterpret_cast<void*>(GetProcAddress(hmoduser32, "CreateWindowExW"));
  if (!addr)
    return;
  hevent = CreateEventW(nullptr, true, false, nullptr);
  if (!hevent)
    return;
  /* unfortunately no clean gum cleanup yet so this leaks */
  gum_init_embedded();
  gumceptor   = gum_interceptor_obtain();
  gumlistener = gum_make_probe_listener(probehit, nullptr, nullptr);
  gum_interceptor_begin_transaction(gumceptor);
  GumAttachReturn const attachret = gum_interceptor_attach(gumceptor, addr, gumlistener, nullptr);
  gum_interceptor_end_transaction(gumceptor);
  if (attachret != GUM_ATTACH_OK)
    return;
  launchscan();
  /* continue main thread */
  SetEvent(hevent);
}
