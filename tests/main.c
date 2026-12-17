#define WIN32_LEAN_AND_MEAN
#include <windowsx.h>
#include <windows.h>
#include <stdint.h>
#include <stdio.h>

#include "../runtime/include/core/runtime.h"


static bool mouse_left = false;
static bool mouse_right = false;

static int mouse_x = 0;
static int mouse_y = 0;

static bool running = true;


static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
        case WM_CLOSE:
            running = false;
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_LBUTTONDOWN:
            mouse_left = true;
            SetCapture(hwnd);
            return 0;

        case WM_LBUTTONUP:
            mouse_left = false;
            ReleaseCapture();
            return 0;

        case WM_RBUTTONDOWN:
            mouse_right = true;
            SetCapture(hwnd);
            return 0;

        case WM_RBUTTONUP:
            mouse_right = false;
            ReleaseCapture();
            return 0;

        case WM_MOUSEMOVE:
            mouse_x = GET_X_LPARAM(lparam);
            mouse_y = GET_Y_LPARAM(lparam);
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wparam, lparam);
    }

}


static void present_frame(HWND hwnd) {
    HDC dc = GetDC(hwnd);

    const uint32_t *framebuffer = getFramebuffer();
    const BITMAPINFO bitmap_info = {
        .bmiHeader = {.biSize = sizeof(BITMAPINFOHEADER), .biWidth = FB_WIDTH, .biHeight = -FB_HEIGHT, .biPlanes = 1, .biBitCount = 32, .biCompression = BI_RGB}
    };

    SetDIBitsToDevice(dc, 0, 0, FB_WIDTH, FB_HEIGHT, 0, 0, 0, FB_HEIGHT, framebuffer, &bitmap_info, DIB_RGB_COLORS);

    ReleaseDC(hwnd, dc);
}


int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command) {

    RuntimeInit();

    (void) previous;
    (void) command_line;

    const wchar_t CLASS_NAME[] = L"WinRenderer";

    WNDCLASSW wc = {.lpfnWndProc = window_proc, .hInstance = instance, .lpszClassName = CLASS_NAME, .hCursor = LoadCursorW(nullptr, (LPCWSTR) IDC_ARROW)};

    RegisterClassW(&wc);

    RECT rect = {0, 0, FB_WIDTH, FB_HEIGHT};

    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, CLASS_NAME, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top,
                                NULL, NULL, instance, NULL);


    printf("AAA");
    if (!hwnd) return 1;
    printf("BBB");

    ShowWindow(hwnd, show_command);

    // Request 60 FPS pacing.
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);

    LARGE_INTEGER start;
    QueryPerformanceCounter(&start);

    const int64_t frame_time = frequency.QuadPart / FPS;

    MSG msg = {0};

    while (running) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (!running) break;


        RuntimeUpdate();
        present_frame(hwnd);

        start.QuadPart += frame_time;

        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);

        while (now.QuadPart < start.QuadPart) {
            Sleep(0);
            QueryPerformanceCounter(&now);
        }
    }

    return 0;
}
