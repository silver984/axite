#include "fnwrap.h"

#include <windows.h>

#include <tlhelp32.h>

#include <cstdio>
#include <filesystem>
#include <iostream>
#include <system_error>

namespace axite {
namespace fs = std::filesystem;

HMODULE modhnd = nullptr;

DWORD findmainthread(DWORD selfthreadid) {
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (snap == INVALID_HANDLE_VALUE) return 0;
  THREADENTRY32 te{};
  te.dwSize = sizeof(te);
  DWORD    besttid{};
  FILETIME besttime{};
  if (Thread32First(snap, &te)) {
    do {
      if (te.th32OwnerProcessID != GetCurrentProcessId()) continue;
      if (te.th32ThreadID == selfthreadid) continue;
      HANDLE thnd = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, te.th32ThreadID);
      if (!thnd) continue;
      FILETIME creation{}, exit{}, kernel{}, user{};
      if (GetThreadTimes(thnd, &creation, &exit, &kernel, &user)) {
        if (besttid == 0 || CompareFileTime(&creation, &besttime) < 0) {
          besttid  = te.th32ThreadID;
          besttime = creation;
        }
      }
      CloseHandle(thnd);
    } while (Thread32Next(snap, &te));
  }
  CloseHandle(snap);
  return besttid;
}

/* forward decl */
bool launchscan();

/* forward decl */
void createconsole();

void init() {
  if (launchscan()) createconsole();
}

/* blocking */
bool launchscan() {
  /* find the main thread so we can suspend it later */
  HANDLE      mainthnd = nullptr;
  DWORD const maintid  = findmainthread(GetCurrentThreadId());
  if (!maintid) return false;
  mainthnd = OpenThread(THREAD_SUSPEND_RESUME, FALSE, maintid);
  if (!mainthnd) return false;
  /* main thread is resumed after scanner is done */
  /* i tried hooking window creation before until i realized we want axite's modifications even before that */
  SuspendThread(mainthnd);
  wchar_t     modfilename[MAX_PATH]{};
  DWORD const len = GetModuleFileNameW(modhnd, modfilename, MAX_PATH);
  if (len == 0 || len >= MAX_PATH) {
    ResumeThread(mainthnd);
    CloseHandle(mainthnd);
    return false;
  }
  std::error_code ec;
  fs::path const  path = fs::weakly_canonical(fs::path(modfilename).parent_path() / L"AxiteScanner.exe", ec);
  if (ec) {
    ResumeThread(mainthnd);
    CloseHandle(mainthnd);
    return false;
  }
  std::wstring const pathwstr = path.wstring();
  std::wstring const wdwstr   = path.parent_path().wstring();
  STARTUPINFOW       si{};
  si.cb          = sizeof(si);
  si.dwFlags     = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  PROCESS_INFORMATION pi{};
  BOOL const          res = CreateProcessW(pathwstr.c_str(), nullptr, nullptr, nullptr, FALSE, 0, nullptr, wdwstr.c_str(), &si, &pi);
  if (res != TRUE) {
    ResumeThread(mainthnd);
    CloseHandle(mainthnd);
    return false;
  }
  WaitForSingleObject(pi.hProcess, INFINITE);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  /* resolve all function trampolines to thunked functions */
  fnwraphndlr::get()->resolveall();
  ResumeThread(mainthnd);
  CloseHandle(mainthnd);
  return true;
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

BOOL APIENTRY DllMain(HMODULE hnd, DWORD reason, LPVOID /* reserved */) {
  if (reason != DLL_PROCESS_ATTACH) return TRUE;
  DisableThreadLibraryCalls(hnd);
  axite::modhnd = hnd;
  HANDLE t      = CreateThread(
    nullptr, 0,
    +[](LPVOID) -> DWORD {
      axite::init();
      return 0;
    },
    nullptr, 0, nullptr);
  if (t) CloseHandle(t);
  return TRUE;
}