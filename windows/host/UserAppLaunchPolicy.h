#pragma once

#include <cstdint>

namespace tv {

constexpr uint32_t kNoUserSession = 0xffffffffu;

enum class UserAppLaunchKind { None, CurrentUser, SessionUser };

struct UserAppLaunchTarget {
    UserAppLaunchKind kind;
    uint32_t session;
};

// A UI started by the updater must never inherit the service's SYSTEM token.
// Prefer the updater's own interactive session; use the console only from
// session 0. If there is no known interactive session, do not launch a UI.
constexpr UserAppLaunchTarget userAppLaunchTarget(bool identityKnown, bool system,
                                                   uint32_t currentSession, uint32_t consoleSession) {
    if (!identityKnown || currentSession == kNoUserSession)
        return {UserAppLaunchKind::None, kNoUserSession};
    if (!system)
        return {currentSession ? UserAppLaunchKind::CurrentUser : UserAppLaunchKind::None,
                currentSession};
    const uint32_t session = currentSession ? currentSession : consoleSession;
    if (!session || session == kNoUserSession)
        return {UserAppLaunchKind::None, kNoUserSession};
    return {UserAppLaunchKind::SessionUser, session};
}

} // namespace tv
