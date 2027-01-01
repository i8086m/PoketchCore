#define WIN32_LEAN_AND_MEAN
#include <windowsx.h>
#include <windows.h>
#include <stdint.h>
#include <stdio.h>

#include "platinum/rtc.h"
#include "win_audio.h"
#include "runtime.h"
#include "platinum/timer.h"
#include "rocket/rocket.h"

static bool running = true;

static void set_rtc() {
    SYSTEMTIME st;
    GetLocalTime(&st);

    RTC_SetCurrentTime(
        st.wHour,
        st.wMinute,
        st.wSecond
    );

    RTC_SetCurrentData(
        st.wYear,
        st.wMonth,
        st.wDay,
        (RTCWeek) st.wDayOfWeek
    );
}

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
            Runtime_SetTouchpadTouch(true);
            SetCapture(hwnd);
            return 0;

        case WM_LBUTTONUP:
            Runtime_SetTouchpadTouch(false);
            ReleaseCapture();
            return 0;

        case WM_MOUSEMOVE:
            Runtime_SetTouchpadPosition(GET_X_LPARAM(lparam), GET_Y_LPARAM(lparam));
            return 0;
        default:
            return DefWindowProcW(hwnd, msg, wparam, lparam);
    }
}

static void present_frame(HWND hwnd) {
    HDC dc = GetDC(hwnd);

    const uint32_t *framebuffer = Rocket_GetFramebuffer();
    const BITMAPINFO bitmap_info = {
        .bmiHeader = {
            .biSize = sizeof(BITMAPINFOHEADER), .biWidth = ROCKET_DISPLAY_WIDTH, .biHeight = -ROCKET_DISPLAY_HEIGHT, .biPlanes = 1, .biBitCount = 32,
            .biCompression = BI_RGB
        }
    };

    SetDIBitsToDevice(dc, 0, 0, ROCKET_DISPLAY_WIDTH, ROCKET_DISPLAY_HEIGHT, 0, 0, 0, ROCKET_DISPLAY_HEIGHT, framebuffer, &bitmap_info, DIB_RGB_COLORS);

    ReleaseDC(hwnd, dc);
}

static uint64_t read_clock() {
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (uint64_t) counter.QuadPart;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command) {
    WinAudio_Init();
    LARGE_INTEGER clock_frequency;
    QueryPerformanceFrequency(&clock_frequency);
    Timer_SetSystemTicksPerSecond(clock_frequency.QuadPart);
    Timer_SetClockSource(read_clock);
    Runtime_Init();

    (void) previous;
    (void) command_line;

    const wchar_t CLASS_NAME[] = L"WinRenderer";

    WNDCLASSW wc = {.lpfnWndProc = window_proc, .hInstance = instance, .lpszClassName = CLASS_NAME, .hCursor = LoadCursorW(nullptr, (LPCWSTR) IDC_ARROW)};

    RegisterClassW(&wc);

    RECT rect = {0, 0, ROCKET_DISPLAY_WIDTH, ROCKET_DISPLAY_HEIGHT};

    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, false);

    HWND hwnd = CreateWindowExW(0, CLASS_NAME, CLASS_NAME, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top,
                                nullptr, nullptr, instance, nullptr);

    if (!hwnd) {
        WinAudio_Shutdown();
        return 1;
    }

    ShowWindow(hwnd, show_command);

    // Request 60 FPS pacing.
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);

    LARGE_INTEGER start;
    QueryPerformanceCounter(&start);

    const int64_t frame_time = frequency.QuadPart / ROCKET_FPS;

    MSG msg = {0};

    while (running) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                running = false;
                break;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        if (!running) break;

        set_rtc();
        Runtime_Update();
        WinAudio_Update();
        present_frame(hwnd);

        start.QuadPart += frame_time;

        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);

        while (now.QuadPart < start.QuadPart) {
            Sleep(0);
            QueryPerformanceCounter(&now);
        }
    }

    WinAudio_Shutdown();
    return 0;
}
