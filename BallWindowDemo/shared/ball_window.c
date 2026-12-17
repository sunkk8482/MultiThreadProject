#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "ball_window.h"

enum { WINDOW_WIDTH = 400, WINDOW_HEIGHT = 600, BALL_RADIUS = 20,
       TIMER_ID = 1, TIMER_INTERVAL_MS = 25, WINDOW_COUNT = 3 };

typedef struct BallState {
    int x, y, vx, vy;
} BallState;

static const wchar_t *const window_classes[WINDOW_COUNT] = {
    L"BallWindowDemo.Source", L"BallWindowDemo.View2", L"BallWindowDemo.View3"
};
static const wchar_t *const window_titles[WINDOW_COUNT] = {
    L"Ball Source", L"Ball View 2", L"Ball View 3"
};
static int role;
static int running;
static BallState ball = { 80, 250, 6, 6 };

static void broadcast_state(HWND sender)
{
    int i;
    COPYDATASTRUCT data;
    data.dwData = 1;
    data.cbData = sizeof(ball);
    data.lpData = &ball;
    for (i = 1; i < WINDOW_COUNT; ++i) {
        HWND target = FindWindowW(window_classes[i], NULL);
        if (target != NULL) {
            DWORD_PTR result;
            SendMessageTimeoutW(target, WM_COPYDATA, (WPARAM)sender, (LPARAM)&data,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 50, &result);
        }
    }
}

static void advance_ball(HWND hwnd)
{
    RECT rect;
    int max_x;
    GetClientRect(hwnd, &rect);
    max_x = WINDOW_COUNT * rect.right - BALL_RADIUS;
    ball.x += ball.vx;
    ball.y += ball.vy;
    if (ball.x <= BALL_RADIUS) { ball.x = BALL_RADIUS; ball.vx = abs(ball.vx); }
    if (ball.x >= max_x) { ball.x = max_x; ball.vx = -abs(ball.vx); }
    if (ball.y <= BALL_RADIUS) { ball.y = BALL_RADIUS; ball.vy = abs(ball.vy); }
    if (ball.y >= rect.bottom - BALL_RADIUS) {
        ball.y = rect.bottom - BALL_RADIUS;
        ball.vy = -abs(ball.vy);
    }
    broadcast_state(hwnd);
    InvalidateRect(hwnd, NULL, FALSE);
}

static void paint_window(HWND hwnd)
{
    PAINTSTRUCT paint;
    RECT rect;
    wchar_t text[100];
    int local_x;
    HDC dc = BeginPaint(hwnd, &paint);
    HBRUSH brush, old_brush;
    GetClientRect(hwnd, &rect);
    FillRect(dc, &rect, (HBRUSH)(COLOR_WINDOW + 1));
    local_x = ball.x - role * rect.right;
    if (running && local_x + BALL_RADIUS >= 0 && local_x - BALL_RADIUS < rect.right) {
        brush = CreateSolidBrush(RGB(255, 120, 0));
        if (brush != NULL) {
            old_brush = (HBRUSH)SelectObject(dc, brush);
            Ellipse(dc, local_x - BALL_RADIUS, ball.y - BALL_RADIUS,
                    local_x + BALL_RADIUS, ball.y + BALL_RADIUS);
            SelectObject(dc, old_brush);
            DeleteObject(brush);
        }
    }
    if (running)
        swprintf_s(text, 100, L"x=%d y=%d vx=%d vy=%d", local_x, ball.y, ball.vx, ball.vy);
    else
        swprintf_s(text, 100, role == 0 ? L"Click to start" : L"Waiting for source");
    TextOutW(dc, 20, 20, text, (int)lstrlenW(text));
    EndPaint(hwnd, &paint);
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    switch (message) {
    case WM_LBUTTONDOWN:
        if (role == 0 && !running && SetTimer(hwnd, TIMER_ID, TIMER_INTERVAL_MS, NULL)) {
            running = 1;
            broadcast_state(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    case WM_TIMER:
        if (role == 0 && wparam == TIMER_ID) advance_ball(hwnd);
        return 0;
    case WM_COPYDATA:
        if (role != 0 && lparam != 0) {
            const COPYDATASTRUCT *data = (const COPYDATASTRUCT *)lparam;
            if (data->dwData == 1 && data->cbData == sizeof(ball) && data->lpData != NULL) {
                ball = *(const BallState *)data->lpData;
                running = 1;
                InvalidateRect(hwnd, NULL, FALSE);
                return TRUE;
            }
        }
        return FALSE;
    case WM_PAINT:
        paint_window(hwnd);
        return 0;
    case WM_DESTROY:
        if (role == 0) KillTimer(hwnd, TIMER_ID);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, message, wparam, lparam);
}

int run_ball_window(int window_index, void *instance, int show_command)
{
    WNDCLASSW wc = { 0 };
    HWND hwnd;
    MSG msg;
    int status;
    role = window_index;
    wc.lpfnWndProc = window_proc;
    wc.hInstance = (HINSTANCE)instance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = window_classes[role];
    if (!RegisterClassW(&wc)) return 1;
    hwnd = CreateWindowW(wc.lpszClassName, window_titles[role],
                         WS_BORDER | WS_CAPTION | WS_SYSMENU,
                         CW_USEDEFAULT, CW_USEDEFAULT, WINDOW_WIDTH, WINDOW_HEIGHT,
                         NULL, NULL, wc.hInstance, NULL);
    if (!hwnd) return 1;
    ShowWindow(hwnd, show_command);
    while ((status = GetMessageW(&msg, NULL, 0, 0)) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return status == -1 ? 1 : (int)msg.wParam;
}
