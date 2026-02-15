#include <windows.h>
#include <thread>
#include <atomic>
#include <cstdlib>
#include <cmath>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

std::atomic<bool> running(false);
std::atomic<int> mode(0);

void GDIWorker() {
    HDC hdc = GetDC(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    int scroll = 0;

    while (running) {
        switch (mode.load()) {

        case 1: // Invert
            PatBlt(hdc, 0, 0, w, h, PATINVERT);
            Sleep(80);
            break;

        case 2: // Melt
            for (int x = 0; x < w; x += 8) {
                int offset = rand() % 40;
                BitBlt(hdc, x, offset, 8, h, hdc, x, 0, SRCCOPY);
            }
            Sleep(30);
            break;

        case 3: // Wave Melt
            for (int x = 0; x < w; x += 4) {
                int y = (int)(20 * sin(GetTickCount() / 150.0 + x));
                BitBlt(hdc, x, y, 4, h, hdc, x, 0, SRCCOPY);
            }
            Sleep(25);
            break;

        case 4: // Move Left / Right (smooth)
            BitBlt(
                hdc,
                (int)(12 * sin(GetTickCount() / 120.0)),
                0,
                w,
                h,
                hdc,
                0,
                0,
                SRCCOPY
            );
            Sleep(16);
            break;

        case 5: // Move Up / Down
            BitBlt(
                hdc,
                0,
                (int)(12 * cos(GetTickCount() / 120.0)),
                w,
                h,
                hdc,
                0,
                0,
                SRCCOPY
            );
            Sleep(16);
            break;

        case 6: // Move Right (train)
            scroll = (scroll + 8) % w;
            BitBlt(hdc, scroll, 0, w - scroll, h, hdc, 0, 0, SRCCOPY);
            BitBlt(hdc, 0, 0, scroll, h, hdc, w - scroll, 0, SRCCOPY);
            Sleep(16);
            break;

        case 7: // Move Left (train)
            scroll = (scroll + 8) % w;
            BitBlt(hdc, 0, 0, w - scroll, h, hdc, scroll, 0, SRCCOPY);
            BitBlt(hdc, w - scroll, 0, scroll, h, hdc, 0, 0, SRCCOPY);
            Sleep(16);
            break;

        case 8: // Screen Shaker (fast)
            BitBlt(
                hdc,
                (rand() % 20) - 10,
                0,
                w,
                h,
                hdc,
                0,
                0,
                SRCCOPY
            );
            Sleep(10);
            break;
        }
    }

    ReleaseDC(NULL, hdc);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    case WM_CREATE:
        CreateWindow("BUTTON", "Invert",
            WS_VISIBLE | WS_CHILD, 30, 20, 200, 35,
            hwnd, (HMENU)1, NULL, NULL);

        CreateWindow("BUTTON", "Melt",
            WS_VISIBLE | WS_CHILD, 30, 65, 200, 35,
            hwnd, (HMENU)2, NULL, NULL);

        CreateWindow("BUTTON", "Wave Melt",
            WS_VISIBLE | WS_CHILD, 30, 110, 200, 35,
            hwnd, (HMENU)3, NULL, NULL);

        CreateWindow("BUTTON", "Move Smooth L/R",
            WS_VISIBLE | WS_CHILD, 30, 155, 200, 35,
            hwnd, (HMENU)4, NULL, NULL);

        CreateWindow("BUTTON", "Move Up / Down",
            WS_VISIBLE | WS_CHILD, 30, 200, 200, 35,
            hwnd, (HMENU)5, NULL, NULL);

        CreateWindow("BUTTON", "Move Right",
            WS_VISIBLE | WS_CHILD, 30, 245, 200, 35,
            hwnd, (HMENU)6, NULL, NULL);

        CreateWindow("BUTTON", "Move Left",
            WS_VISIBLE | WS_CHILD, 30, 290, 200, 35,
            hwnd, (HMENU)7, NULL, NULL);

        CreateWindow("BUTTON", "Screen Shaker",
            WS_VISIBLE | WS_CHILD, 30, 335, 200, 35,
            hwnd, (HMENU)8, NULL, NULL);

        CreateWindow("BUTTON", "STOP",
            WS_VISIBLE | WS_CHILD, 30, 390, 200, 40,
            hwnd, (HMENU)9, NULL, NULL);
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) >= 1 && LOWORD(wParam) <= 8) {
            mode = LOWORD(wParam);
            if (!running) {
                running = true;
                std::thread(GDIWorker).detach();
            }
        }

        if (LOWORD(wParam) == 9) {
            running = false;
        }
        break;

    case WM_DESTROY:
        running = false;
        PostQuitMessage(0);
        break;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "GDIPanel500";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClass(&wc);

    HWND hwnd = CreateWindow(
        "GDIPanel500",
        "GDI Effects Panel V3",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        300, 100,
        500, 500,   // ✅ 500x500 window
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
