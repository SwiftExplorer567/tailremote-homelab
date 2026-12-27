#pragma once

#include "ProtectedFs.h"
#include "UserAppLaunchPolicy.h"
#include <shellapi.h>
#include <userenv.h>
#include <wtsapi32.h>

namespace tv {

// Used by the setup and portable update paths. The executable and arguments
// come from the existing validated installation, never from a remote caller.
inline bool launchUserApp(const std::wstring& app, const std::wstring& dir,
                          const wchar_t* args) {
    const auto sid = fs::currentUserSidString();
    DWORD current = kNoUserSession;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &current))
        current = kNoUserSession;
    const auto target = userAppLaunchTarget(!sid.empty(), sid == L"S-1-5-18", current,
                                            WTSGetActiveConsoleSessionId());
    if (target.kind == UserAppLaunchKind::None) return false;
    if (target.kind == UserAppLaunchKind::CurrentUser)
        return reinterpret_cast<INT_PTR>(ShellExecuteW(nullptr, L"open", app.c_str(),
            args, dir.c_str(), SW_SHOWNORMAL)) > 32;

    HANDLE token = nullptr;
    if (!WTSQueryUserToken(target.session, &token)) return false;
    LPVOID environment = nullptr;
    // Never fall back to the service's environment if the user profile cannot
    // be resolved.
    if (!CreateEnvironmentBlock(&environment, token, FALSE)) {
        CloseHandle(token);
        return false;
    }

    std::wstring cmd = L"\"" + app + L"\"";
    if (args && *args) {
        cmd += L" ";
        cmd += args;
    }
    wchar_t desktop[] = L"winsta0\\default";
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.lpDesktop = desktop;
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNORMAL;
    PROCESS_INFORMATION pi{};
    const BOOL ok = CreateProcessAsUserW(token, app.c_str(), cmd.data(), nullptr, nullptr,
        FALSE, CREATE_UNICODE_ENVIRONMENT, environment, dir.c_str(), &si, &pi);
    if (ok) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
    DestroyEnvironmentBlock(environment);
    CloseHandle(token);
    return ok != FALSE;
}

} // namespace tv
