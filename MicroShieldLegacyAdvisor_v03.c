/* Universal Windows MicroShield: Legacy Advisor v0.3
   Free / public-domain starter project. READ-ONLY. NO PATCHING.
   ANSI Win32 GUI; deliberately avoids .NET, PowerShell and newer APIs.
   Not tested on native Windows 95/98/ME/2000/XP/Vista hardware.
*/
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>

#define IDC_REPORT 100
#define IDC_REFRESH 101
#define IDC_HELP 102
#define IDC_EXIT 103

static HWND reportBox;
static char reportText[4096];

static const char *name_os(const OSVERSIONINFOA *v) {
    if (v->dwPlatformId == VER_PLATFORM_WIN32_WINDOWS) {
        if (v->dwMajorVersion == 4 && v->dwMinorVersion == 0) return "Windows 95";
        if (v->dwMajorVersion == 4 && v->dwMinorVersion == 10) return "Windows 98";
        if (v->dwMajorVersion == 4 && v->dwMinorVersion == 90) return "Windows ME";
        return "Windows 9x family (unrecognized release)";
    }
    if (v->dwPlatformId == VER_PLATFORM_WIN32_NT) {
        if (v->dwMajorVersion == 5 && v->dwMinorVersion == 0) return "Windows 2000";
        if (v->dwMajorVersion == 5 && v->dwMinorVersion == 1) return "Windows XP";
        if (v->dwMajorVersion == 5 && v->dwMinorVersion == 2) return "Windows XP x64 / Server 2003 family";
        if (v->dwMajorVersion == 6 && v->dwMinorVersion == 0) return "Windows Vista / Server 2008 family";
        return "Windows NT family (outside legacy target range)";
    }
    return "Unknown Windows family";
}

/* Count visible auto-start Registry values without reading their command data.
   A presence count is NOT a malware verdict or comprehensive startup audit. */
static void append_autoruns(void) {
    const char *path = "Software\\Microsoft\\Windows\\CurrentVersion\\Run";
    HKEY roots[2] = { HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE };
    const char *labels[2] = { "Current user", "All users (machine)" };
    int i;
    lstrcatA(reportText, "\r\nSTARTUP REGISTRY INVENTORY (names only, limited)\r\n");
    for (i = 0; i < 2; i++) {
        HKEY key;
        char row[180];
        DWORD index;
        int count = 0;
        LONG status;
        if (RegOpenKeyExA(roots[i], path, 0, KEY_QUERY_VALUE, &key) != ERROR_SUCCESS) {
            wsprintfA(row, "%s: unavailable or access denied\r\n", labels[i]);
            lstrcatA(reportText, row);
            continue;
        }
        for (index = 0; index < 500; index++) {
            char valName[256];
            DWORD nameLen = sizeof(valName);
            status = RegEnumValueA(key, index, valName, &nameLen, NULL, NULL, NULL, NULL);
            if (status == ERROR_NO_MORE_ITEMS) break;
            if (status == ERROR_SUCCESS) count++;
        }
        RegCloseKey(key);
        wsprintfA(row, "%s: %d readable Run entries%s\r\n", labels[i], count,
                  index == 500 ? " (scan limited)" : "");
        lstrcatA(reportText, row);
    }
    lstrcatA(reportText, "These are not confirmed threats. No entries were changed.\r\n");
}

static void make_report(void) {
    OSVERSIONINFOA v;
    const char *name = "Unknown";
    const char *guidance;
    char version[256];
    ZeroMemory(&v, sizeof(v));
    v.dwOSVersionInfoSize = sizeof(v);
    if (GetVersionExA(&v)) {
        name = name_os(&v);
        wsprintfA(version, "Version numbers: %lu.%lu, build %lu", (unsigned long)v.dwMajorVersion,
                 (unsigned long)v.dwMinorVersion, (unsigned long)v.dwBuildNumber);
    } else {
        lstrcpyA(version, "Windows version could not be read.");
    }
    if (v.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS ||
        (v.dwPlatformId == VER_PLATFORM_WIN32_NT && v.dwMajorVersion <= 6)) {
        guidance = "This is a legacy Windows family. Do NOT assume it can be secured through this tool.\r\n"
                   "For maximum risk reduction, disconnect it from the internet and untrusted networks.\r\n"
                   "Move sensitive browsing, email, banking and personal accounts to a supported device.";
    } else {
        guidance = "Check the actual Windows version and support status. Use official Windows Update\r\n"
                   "on supported Windows releases. Version reporting can be affected by compatibility mode.";
    }
    wsprintfA(reportText,
       "UNIVERSAL WINDOWS MICROSHIELD - LEGACY ADVISOR v0.3\r\n"
       "==================================================\r\n\r\n"
       "Detected family: %s\r\n%s\r\n\r\n"
       "STATUS: NOT PATCHED - READ-ONLY REPORT\r\n"
       "No known-vulnerability database has been checked.\r\n"
       "No memory, system files or settings have been modified.\r\n\r\n"
       "RECOMMENDATION\r\n%s\r\n\r\n"
       "NEXT STEPS\r\n"
       "1. Back up important files to a trusted offline location.\r\n"
       "2. Avoid connecting legacy Windows directly to the internet.\r\n"
       "3. If online access is essential, use a separate maintained device.\r\n"
       "4. Do not install unverified patches or claim 100%% protection.\r\n\r\n"
       "This program is independently authored starter code, not a Microsoft patch.\r\n",
       name, version, guidance);
    append_autoruns();
    if (reportBox) SetWindowTextA(reportBox, reportText);
}

static LRESULT CALLBACK main_proc(HWND win, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:
        reportBox = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
            12, 12, 620, 345, win, (HMENU)IDC_REPORT, GetModuleHandleA(NULL), NULL);
        CreateWindowA("BUTTON", "Refresh report", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            12, 365, 135, 30, win, (HMENU)IDC_REFRESH, GetModuleHandleA(NULL), NULL);
        CreateWindowA("BUTTON", "What this does", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            155, 365, 135, 30, win, (HMENU)IDC_HELP, GetModuleHandleA(NULL), NULL);
        CreateWindowA("BUTTON", "Exit", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            300, 365, 90, 30, win, (HMENU)IDC_EXIT, GetModuleHandleA(NULL), NULL);
        make_report();
        return 0;
    case WM_SIZE: {
        int w = LOWORD(lp), h = HIWORD(lp);
        HWND r = GetDlgItem(win, IDC_REFRESH), help = GetDlgItem(win, IDC_HELP), exitBtn = GetDlgItem(win, IDC_EXIT);
        if (reportBox && w > 30 && h > 95) {
            MoveWindow(reportBox, 12, 12, w - 24, h - 68, TRUE);
            MoveWindow(r, 12, h - 44, 135, 30, TRUE);
            MoveWindow(help, 155, h - 44, 135, 30, TRUE);
            MoveWindow(exitBtn, 300, h - 44, 90, 30, TRUE);
        }
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDC_REFRESH: make_report(); return 0;
        case IDC_HELP:
            MessageBoxA(win, "This free prototype identifies the Windows family, counts visible Run startup entries, and shows risk guidance.\n"
                "It does not confirm malware or vulnerabilities, download updates or apply memory patches.\n"
                "Never use it as a replacement for supported security updates.",
                "About MicroShield Legacy Advisor", MB_OK | MB_ICONINFORMATION);
            return 0;
        case IDC_EXIT: DestroyWindow(win); return 0;
        }
        break;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(win, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR args, int show) {
    WNDCLASSA wc;
    HWND win;
    MSG msg;
    (void)previous; (void)args;
    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = main_proc;
    wc.hInstance = instance;
    wc.lpszClassName = "MicroShieldLegacyAdvisorWindow";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    if (!RegisterClassA(&wc)) return 1;
    win = CreateWindowA(wc.lpszClassName, "Universal Windows MicroShield - Legacy Advisor",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 650, 455,
        NULL, NULL, instance, NULL);
    if (!win) return 2;
    ShowWindow(win, show);
    UpdateWindow(win);
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return (int)msg.wParam;
}
