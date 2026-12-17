/*
 * Even or Odd Checker - Native Win32 GUI front end using inline assembly.
 *
 * Build (MinGW / MSYS2 gcc on Windows):
 *     gcc even_odd_win32.c -o even_odd.exe -mwindows
 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#define ID_EDIT   101
#define ID_CHECK  102
#define ID_CLEAR  103
#define ID_RESULT 104

/* Returns 1 if odd, 0 if even using inline x86 assembly */
static int is_odd_asm(int n) {
    int result = 0;

    __asm__ volatile (
        "movl %1, %%eax;"
        "andl $1, %%eax;"
        "movl %%eax, %0;"
        : "=r" (result)
        : "r" (n)
        : "%eax"
    );

    return result;
}

static HWND hEdit, hResult;

static void check_number(void) {
    char buf[64];
    char *end;
    long v;

    GetWindowTextA(hEdit, buf, sizeof buf);

    errno = 0;
    v = strtol(buf, &end, 10);
    while (*end == ' ' || *end == '\t') end++;

    if (buf[0] == '\0' || end == buf || *end != '\0' || errno == ERANGE ||
        v > INT_MAX || v < INT_MIN) {
        SetWindowTextA(hResult, "Please enter a valid number!");
        SetFocus(hEdit);
        SendMessageA(hEdit, EM_SETSEL, 0, -1);
        return;
    }

    if (is_odd_asm((int)v) == 1) {
        SetWindowTextA(hResult, "ODD NUMBER");
    } else {
        SetWindowTextA(hResult, "EVEN NUMBER");
    }
}

static void clear_fields(void) {
    SetWindowTextA(hEdit, "");
    SetWindowTextA(hResult, "Result will appear here");
    SetFocus(hEdit);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HFONT font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        HWND h;

        h = CreateWindowA("STATIC", "EVEN / ODD CHECKER",
                          WS_CHILD | WS_VISIBLE | SS_CENTER,
                          20, 20, 320, 22, hwnd, NULL, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)font, TRUE);

        hEdit = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
                                20, 55, 320, 24, hwnd, (HMENU)ID_EDIT, NULL, NULL);
        SendMessageA(hEdit, WM_SETFONT, (WPARAM)font, TRUE);

        h = CreateWindowA("BUTTON", "CHECK",
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON,
                          20, 92, 150, 28, hwnd, (HMENU)ID_CHECK, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)font, TRUE);

        h = CreateWindowA("BUTTON", "CLEAR",
                          WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                          190, 92, 150, 28, hwnd, (HMENU)ID_CLEAR, NULL, NULL);
        SendMessageA(h, WM_SETFONT, (WPARAM)font, TRUE);

        hResult = CreateWindowA("STATIC", "Result will appear here",
                                WS_CHILD | WS_VISIBLE | SS_CENTER,
                                20, 140, 320, 24, hwnd, (HMENU)ID_RESULT, NULL, NULL);
        SendMessageA(hResult, WM_SETFONT, (WPARAM)font, TRUE);

        SetFocus(hEdit);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == ID_CHECK || LOWORD(wp) == IDOK) {
            check_number();
        } else if (LOWORD(wp) == ID_CLEAR) {
            clear_fields();
        }
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR cmd, int show) {
    WNDCLASSA wc = {0};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInst;
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = "EvenOddCheckerWnd";
    RegisterClassA(&wc);

    RECT r = {0, 0, 360, 185};
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    AdjustWindowRect(&r, style, FALSE);

    HWND hwnd = CreateWindowA("EvenOddCheckerWnd", "Even or Odd Checker", style,
                              CW_USEDEFAULT, CW_USEDEFAULT,
                              r.right - r.left, r.bottom - r.top,
                              NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG m;
    while (GetMessageA(&m, NULL, 0, 0) > 0) {
        if (!IsDialogMessageA(hwnd, &m)) {
            TranslateMessage(&m);
            DispatchMessageA(&m);
        }
    }
    return (int)m.wParam;
}
