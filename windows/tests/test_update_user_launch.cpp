#include "../host/UserAppLaunchPolicy.h"
#include <cstdio>

using namespace tv;

#define CHECK(cond) do { if (!(cond)) { std::fprintf(stderr, "FAIL: %s\n", #cond); return 1; } } while (0)

int main() {
    const auto ordinary = userAppLaunchTarget(true, false, 4, 2);
    CHECK(ordinary.kind == UserAppLaunchKind::CurrentUser && ordinary.session == 4);
    const auto serviceHost = userAppLaunchTarget(true, true, 4, 2);
    CHECK(serviceHost.kind == UserAppLaunchKind::SessionUser && serviceHost.session == 4);
    const auto sessionZero = userAppLaunchTarget(true, true, 0, 2);
    CHECK(sessionZero.kind == UserAppLaunchKind::SessionUser && sessionZero.session == 2);
    CHECK(userAppLaunchTarget(true, true, 0, kNoUserSession).kind == UserAppLaunchKind::None);
    CHECK(userAppLaunchTarget(true, true, 0, 0).kind == UserAppLaunchKind::None);
    CHECK(userAppLaunchTarget(true, false, 0, 2).kind == UserAppLaunchKind::None);
    CHECK(userAppLaunchTarget(false, false, 4, 2).kind == UserAppLaunchKind::None);
    CHECK(userAppLaunchTarget(true, true, kNoUserSession, 2).kind == UserAppLaunchKind::None);
    std::puts("8 user app launch routing checks passed");
    return 0;
}
