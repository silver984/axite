#include "fnwrap.h"

#include <windows.h>

#include <tlhelp32.h>

#include <cstdio>
#include <filesystem>
#include <iostream>
#include <string>

namespace axite {

HMODULE dllhnd = nullptr;

void setup() {
  if (AllocConsole()) {
    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONOUT$", "w", stderr);
    freopen_s(&fp, "CONIN$", "r", stdin);
    std::ios::sync_with_stdio();
  }
  fnwraphndlr::get()->resolveall();
}

} // namespace axite

namespace {

DWORD findmainthread(DWORD selftid) {
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (snap == INVALID_HANDLE_VALUE) return 0;
  THREADENTRY32 te{sizeof(THREADENTRY32)};
  DWORD         besttid{};
  FILETIME      besttime{}, curtime{}, dummy{};
  if (Thread32First(snap, &te)) {
    while (Thread32Next(snap, &te)) {
      if (te.th32OwnerProcessID != GetCurrentProcessId()) continue;
      if (te.th32ThreadID == selftid) continue;
      HANDLE h = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, te.th32ThreadID);
      if (!h) continue;
      if (GetThreadTimes(h, &curtime, &dummy, &dummy, &dummy)) {
        if (besttid == 0 || CompareFileTime(&curtime, &besttime) < 0) {
          besttid  = te.th32ThreadID;
          besttime = curtime;
        }
      }
      CloseHandle(h);
    }
  }
  CloseHandle(snap);
  return besttid;
}

void worker() {
  HANDLE      main    = nullptr;
  const DWORD maintid = findmainthread(GetCurrentThreadId());
  if (maintid) {
    main = OpenThread(THREAD_SUSPEND_RESUME, FALSE, maintid);
    if (main) SuspendThread(main);
  }
  wchar_t     wstr[MAX_PATH]{};
  const DWORD len = GetModuleFileNameW(axite::dllhnd, wstr, MAX_PATH);
  if (len == 0 || len >= MAX_PATH) {
    if (main) {
      ResumeThread(main);
      CloseHandle(main);
    }
    return;
  }
  std::error_code             ec;
  std::filesystem::path const modpath(wstr);
  std::filesystem::path const path = std::filesystem::weakly_canonical(modpath.parent_path() / L"AxiteScanner.exe", ec);
  if (ec) {
    if (main) {
      ResumeThread(main);
      CloseHandle(main);
    }
    return;
  }
  std::wstring const pathwstr = path.wstring();
  std::wstring const wdwstr   = path.parent_path().wstring();
  STARTUPINFOW       si{sizeof(STARTUPINFOW)};
  si.dwFlags     = STARTF_USESHOWWINDOW;
  si.wShowWindow = SW_HIDE;
  PROCESS_INFORMATION pi{};
  if (!CreateProcessW(pathwstr.c_str(), nullptr, nullptr, nullptr, FALSE, 0, nullptr, wdwstr.c_str(), &si, &pi)) return;
  WaitForSingleObject(pi.hProcess, INFINITE);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  if (main) {
    ResumeThread(main);
    CloseHandle(main);
  }
  axite::setup();
}

DWORD spawnworker(LPVOID) {
  worker();
  return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
  if (fdwReason != DLL_PROCESS_ATTACH) return TRUE;
  axite::dllhnd = hinstDLL;
  DisableThreadLibraryCalls(hinstDLL);
  HANDLE t = CreateThread(nullptr, 0, spawnworker, nullptr, 0, nullptr);
  if (t) CloseHandle(t);
  return TRUE;
}