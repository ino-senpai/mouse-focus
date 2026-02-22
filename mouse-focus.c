#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>

static BOOL is_current_process_elevated(void) {
    HANDLE tokenHandle = NULL;
    TOKEN_ELEVATION tokenElevation;
    DWORD bytesReturned = 0;
    BOOL elevated = FALSE;

    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &tokenHandle)) {
        if (GetTokenInformation(tokenHandle, TokenElevation, &tokenElevation, sizeof(tokenElevation), &bytesReturned)) {
            elevated = tokenElevation.TokenIsElevated != 0;
        }
        CloseHandle(tokenHandle);
    }
    return elevated;
}

static BOOL relaunch_as_administrator(void) {
    WCHAR executablePath[MAX_PATH];

    if (GetModuleFileNameW(NULL, executablePath, MAX_PATH) == 0) {
        return FALSE;
    }

    HINSTANCE result = ShellExecuteW(NULL, L"runas", executablePath, NULL, NULL, SW_SHOWNORMAL);
    return ((INT_PTR)result > 32);
}

static HWND get_target_window(void) {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return NULL;
    }

    HWND hwnd = WindowFromPoint(pt);
    if (!hwnd) {
        return NULL;
    }

    hwnd = GetAncestor(hwnd, GA_ROOTOWNER);
    if (!hwnd || !IsWindowVisible(hwnd)) {
        return NULL;
    }

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if (exStyle & WS_EX_TOOLWINDOW) {
        return NULL;
    }

    return hwnd;
}

static void activate_window(HWND target) {
    if (!target || !IsWindow(target)) {
        return;
    }

    if (IsIconic(target)) {
        ShowWindow(target, SW_RESTORE);
    }

    HWND hForeground = GetForegroundWindow();
    if (hForeground == target) {
        return;
    }

    DWORD foregroundThreadId = GetWindowThreadProcessId(hForeground, NULL);
    DWORD currentThreadId = GetCurrentThreadId();

    if (foregroundThreadId != currentThreadId && foregroundThreadId != 0) {
        AttachThreadInput(currentThreadId, foregroundThreadId, TRUE);
        BringWindowToTop(target);
        SetForegroundWindow(target);
        AttachThreadInput(currentThreadId, foregroundThreadId, FALSE);
    } else {
        BringWindowToTop(target);
        SetForegroundWindow(target);
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    if (!is_current_process_elevated()) {
        relaunch_as_administrator();
        return 0;
    }

    activate_window(get_target_window());
    return 0;
}
