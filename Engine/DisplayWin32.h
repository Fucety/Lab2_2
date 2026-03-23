#pragma once
#include <windows.h>

class DisplayWin32 {
public:
    HWND hWnd;
    int ClientWidth;
    int ClientHeight;

    DisplayWin32(LPCWSTR applicationName, int width, int height, WNDPROC wndProc);
};