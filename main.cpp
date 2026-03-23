#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

#include "Engine/DisplayWin32.h"
#include "PongGame/Pong.h"
#include <iostream>

Game* g_Game = nullptr;

LRESULT CALLBACK GlobalWndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
    case WM_INPUT: {
        if (!g_Game || !g_Game->Input) break;

        UINT dwSize = 0;
        GetRawInputData((HRAWINPUT)lparam, RID_INPUT, nullptr, &dwSize, sizeof(RAWINPUTHEADER));
        LPBYTE lpb = new BYTE[dwSize];

        if (GetRawInputData((HRAWINPUT)lparam, RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER)) != dwSize) {
            OutputDebugString(TEXT("GetRawInputData incorrect size\n"));
        }

        RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(lpb);

        // Обработка клавиатуры
        if (raw->header.dwType == RIM_TYPEKEYBOARD) {
            g_Game->Input->OnKeyDown({
                raw->data.keyboard.MakeCode,
                raw->data.keyboard.Flags,
                raw->data.keyboard.VKey,
                raw->data.keyboard.Message
                });
        }
        // Обработка мыши
        else if (raw->header.dwType == RIM_TYPEMOUSE) {
            g_Game->Input->OnMouseMove({
                raw->data.mouse.usFlags,
                raw->data.mouse.usButtonFlags,
                static_cast<int>(raw->data.mouse.ulExtraInformation),
                static_cast<int>(raw->data.mouse.ulRawButtons),
                static_cast<short>(raw->data.mouse.usButtonData),
                raw->data.mouse.lLastX,
                raw->data.mouse.lLastY
                });
        }

        delete[] lpb;  // ← было обрезано здесь
        break;
    }
    default:
        return DefWindowProc(hwnd, msg, wparam, lparam);
    }
    return 0;
}

int main() {
    DisplayWin32 display(L"Pong Game", 800, 800, GlobalWndProc);

    Pong game;
    game.Display = &display;

    g_Game = &game;

    game.Initialize();
    game.Run();

    return 0;
}