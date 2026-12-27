// Explorer can replace the full-screen Task View host while moving between desktops.
#pragma once

#include <windows.h>

#include <string_view>

namespace atrium {

constexpr bool IsTaskViewClass(std::wstring_view cls)
{
    return cls == L"XamlExplorerHostIslandWindow" || cls == L"XamlExplorerHostIslandWindow_WASDK" || cls == L"MultitaskingViewFrame";
}

struct TaskViewFocus {
    bool active = false;
    ULONGLONG handoffUntil = 0;

    // A zero-size WASDK host also exists on an idle desktop. It can bridge a short
    // handoff, but must neither start a session nor renew the deadline.
    void Update(std::wstring_view cls, bool shell, bool fullScreen, bool empty, ULONGLONG now)
    {
        if (shell && IsTaskViewClass(cls) && fullScreen) {
            active = true;
            handoffUntil = 0;
        } else if (active && shell && cls == L"XamlExplorerHostIslandWindow_WASDK" && empty) {
            if (!handoffUntil)
                handoffUntil = now + 900;
            active = now < handoffUntil;
        } else {
            *this = {};
        }
    }
};

} // namespace atrium
