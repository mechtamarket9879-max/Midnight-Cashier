#define UNICODE
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include "game.h"

static Input held, taps;
static bool full, active = true;
static RECT saved;
static BITMAPINFO bi;
static HWAVEOUT device;
enum { BUFS = 6, FRAMES = 441 };
static WAVEHDR headers[BUFS];
static int16_t sound[BUFS][FRAMES];
static int nextBuf;
static void soundStart(void) {
    WAVEFORMATEX f = {WAVE_FORMAT_PCM, 1, 22050, 44100, 2, 16, 0};
    if (waveOutOpen(&device, WAVE_MAPPER, &f, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        device = NULL;
        return;
    }
    for (int i = 0; i < BUFS; i++) {
        headers[i].lpData = (LPSTR)sound[i];
        headers[i].dwBufferLength = FRAMES * 2;
        waveOutPrepareHeader(device, headers + i, sizeof(WAVEHDR));
    }
}
static void soundFeed(void) {
    if (!device)
        return;
    for (int i = 0; i < BUFS; i++) {
        WAVEHDR *buf = &headers[nextBuf];
        if ((buf->dwFlags & WHDR_INQUEUE) || !(buf->dwFlags & WHDR_PREPARED))
            break;
        if (active)
            mix_audio(sound[nextBuf], FRAMES);
        else
            ZeroMemory(sound[nextBuf], sizeof sound[nextBuf]);
        if (waveOutWrite(device, buf, sizeof *buf) != MMSYSERR_NOERROR)
            break;
        nextBuf = (nextBuf + 1) % BUFS;
    }
}
static void soundStop(void) {
    if (!device)
        return;
    waveOutReset(device);
    for (int i = 0; i < BUFS; i++)
        waveOutUnprepareHeader(device, headers + i, sizeof(WAVEHDR));
    waveOutClose(device);
}
static void draw(HWND h, HDC dc) {
    RECT r;
    GetClientRect(h, &r);
    int cw = r.right, ch = r.bottom;
    if (cw < 1 || ch < 1)
        return;
    int w = cw, hg = cw * 9 / 16;
    if (hg > ch) {
        hg = ch;
        w = ch * 16 / 9;
    }
    int u = (cw - w) / 2, v = (ch - hg) / 2;
    if (w != cw) {
        PatBlt(dc, 0, 0, u, ch, BLACKNESS);
        PatBlt(dc, u + w, 0, cw - u - w, ch, BLACKNESS);
    }
    if (hg != ch) {
        PatBlt(dc, 0, 0, cw, v, BLACKNESS);
        PatBlt(dc, 0, v + hg, cw, ch - v - hg, BLACKNESS);
    }
    SetStretchBltMode(dc, COLORONCOLOR);
    StretchDIBits(dc, u, v, w, hg, 0, 0, W, H, pixels, &bi, DIB_RGB_COLORS, SRCCOPY);
}
static void flipWindow(HWND h) {
    full = !full;
    if (full) {
        MONITORINFO mi = {.cbSize = sizeof mi};
        GetMonitorInfo(MonitorFromWindow(h, MONITOR_DEFAULTTONEAREST), &mi);
        GetWindowRect(h, &saved);
        RECT r = mi.rcMonitor;
        SetWindowLongPtr(h, GWL_STYLE, WS_POPUP | WS_VISIBLE);
        SetWindowPos(h, HWND_TOP, r.left, r.top, r.right - r.left, r.bottom - r.top,
                     SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    } else {
        SetWindowLongPtr(h, GWL_STYLE, WS_OVERLAPPEDWINDOW | WS_VISIBLE);
        SetWindowPos(h, HWND_TOP, saved.left, saved.top, saved.right - saved.left,
                     saved.bottom - saved.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    }
}
static bool *binding(Input *k, WPARAM v, int scan) {
    switch (v) {
    case VK_LEFT:
        return &k->key[1][NAV_L];
    case VK_RIGHT:
        return &k->key[1][NAV_R];
    case VK_UP:
        return &k->key[1][NAV_U];
    case VK_DOWN:
        return &k->key[1][NAV_D];
    case VK_RETURN:
        return &k->key[1][ACT];
    case VK_ESCAPE:
        return &k->esc;
    case VK_F1:
        return &k->help;
    }
    switch (scan) {
    case 30:
        return &k->key[0][NAV_L];
    case 32:
        return &k->key[0][NAV_R];
    case 17:
        return &k->key[0][NAV_U];
    case 31:
        return &k->key[0][NAV_D];
    case 18:
        return &k->key[0][ACT];
    case 19:
        return &k->reset;
    case 50:
        return &k->mute;
    }
    switch (v) {
    case 'A':
        return &k->key[0][NAV_L];
    case 'D':
        return &k->key[0][NAV_R];
    case 'W':
        return &k->key[0][NAV_U];
    case 'S':
        return &k->key[0][NAV_D];
    case 'E':
        return &k->key[0][ACT];
    case 'M':
        return &k->mute;
    case 'R':
        return &k->reset;
    }
    return NULL;
}
static LRESULT CALLBACK procedure(HWND h, UINT msg, WPARAM v, LPARAM data) {
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;
    case WM_GETMINMAXINFO:
        ((MINMAXINFO *)data)->ptMinTrackSize = (POINT){656, 399};
        return 0;
    case WM_ACTIVATEAPP:
        active = v != 0;
        if (!active) {
            held = (Input){0};
            taps = (Input){0};
            g.paused = true;
            g.prev = (Input){0};
        }
        return 0;
    case WM_KEYDOWN:
    case WM_KEYUP: {
        bool down = msg == WM_KEYDOWN;
        if (down && (data & (1 << 30)))
            return 0;
        int scan = (data >> 16) & 255;
        if (down && v == VK_F11) {
            flipWindow(h);
            return 0;
        }
        if (down && g.paused && (scan == 16 || v == 'Q')) {
            DestroyWindow(h);
            return 0;
        }
        bool *a = binding(&held, v, scan);
        if (a) {
            *a = down;
            if (down)
                *binding(&taps, v, scan) = true;
        }
        return 0;
    }
    case WM_PAINT: {
        PAINTSTRUCT p;
        HDC dc = BeginPaint(h, &p);
        draw(h, dc);
        EndPaint(h, &p);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(h, msg, v, data);
}
static Input snapshot(void) {
    Input v = held;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 5; j++)
            v.key[i][j] |= taps.key[i][j];
    v.reset |= taps.reset;
    v.mute |= taps.mute;
    v.esc |= taps.esc;
    v.help |= taps.help;
    taps = (Input){0};
    return v;
}
int WINAPI WinMain(HINSTANCE inst, HINSTANCE old, LPSTR arg, int show) {
    (void)old;
    bool check = lstrcmpA(arg, "--check") == 0;
    (void)show;
    SetProcessDPIAware();
    LARGE_INTEGER freq, last, now;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&last);
    init((unsigned)(last.QuadPart ^ GetTickCount()));
    render();
    WNDCLASS wc = {0};
    wc.lpfnWndProc = procedure;
    wc.hInstance = inst;
    wc.lpszClassName = L"MidnightCashier117";
    wc.hIcon = LoadIcon(inst, MAKEINTRESOURCE(101));
    if (!wc.hIcon)
        wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    if (!RegisterClass(&wc))
        return 1;
    bi.bmiHeader = (BITMAPINFOHEADER){.biSize = sizeof(BITMAPINFOHEADER),
                                      .biWidth = W,
                                      .biHeight = -H,
                                      .biPlanes = 1,
                                      .biBitCount = 32,
                                      .biCompression = BI_RGB};
    RECT area;
    SystemParametersInfo(SPI_GETWORKAREA, 0, &area, 0);
    int aw = area.right - area.left, ah = area.bottom - area.top;
    int width = aw - 48;
    if (width > W)
        width = W;
    if (width * 9 / 16 > ah - 85)
        width = (ah - 85) * 16 / 9;
    RECT r = {0, 0, width, width * 9 / 16};
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    int w = r.right - r.left, hg = r.bottom - r.top;
    HWND h = CreateWindow(wc.lpszClassName, L"Midnight Cashier    /    117     •     Paris, 2047",
                          WS_OVERLAPPEDWINDOW, area.left + (aw - w) / 2, area.top + (ah - hg) / 2, w, hg,
                          NULL, NULL, inst, NULL);
    if (!h)
        return 2;
    if (check) {
        // Exercise the same window procedure and bitmap upload without stealing focus.
        HDC dc = GetDC(h);
        if (!dc) return 3;
        draw(h, dc);
        SendMessage(h, WM_KEYDOWN, VK_RETURN, 0);
        step(snapshot(), 1.f / 60);
        SendMessage(h, WM_KEYUP, VK_RETURN, 0);
        for (int j = 0; j < 160; j++) step(snapshot(), 1.f / 60);
        render();
        draw(h, dc);
        ReleaseDC(h, dc);
        DestroyWindow(h);
        return g.time > 2.5f && g.age < 1.f ? 0 : 4;
    }
    ShowWindow(h, SW_SHOW);
    UpdateWindow(h);
    timeBeginPeriod(1);
    soundStart();
    QueryPerformanceCounter(&last);
    bool running = true;
    while (running) {
        MSG m;
        while (PeekMessage(&m, NULL, 0, 0, PM_REMOVE)) {
            if (m.message == WM_QUIT) {
                running = false;
                break;
            }
            TranslateMessage(&m);
            DispatchMessage(&m);
        }
        if (!running)
            break;
        QueryPerformanceCounter(&now);
        double dt = (double)(now.QuadPart - last.QuadPart) / freq.QuadPart;
        if (dt < 1. / 60.0) {
            Sleep(1);
            continue;
        }
        last = now;
        if (active && !IsIconic(h)) {
            step(snapshot(), (float)dt);
            render();
            HDC dc = GetDC(h);
            draw(h, dc);
            ReleaseDC(h, dc);
        }
        soundFeed();
    }
    soundStop();
    timeEndPeriod(1);
    return 0;
}
