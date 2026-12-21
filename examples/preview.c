/* Copyright (c) 2026 4DMINE. MIT, see examples/LICENSE. */
#define UNICODE
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "MineUI.h"

static uint32_t current;
static COLORREF color(uint32_t rgb) { return RGB(rgb >> 16, rgb >> 8, rgb); }
static void block(HDC dc, RECT r, uint32_t rgb) {
    SetDCBrushColor(dc, color(rgb));
    FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
}
static void label(HDC dc, RECT r, uint32_t rgb, const wchar_t* text) {
    SetTextColor(dc, color(rgb));
    DrawTextW(dc, text, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
static LRESULT CALLBACK window(HWND w, UINT msg, WPARAM key, LPARAM data) {
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    if (msg == WM_KEYDOWN && key == VK_ESCAPE) { DestroyWindow(w); return 0; }
    if (msg == WM_LBUTTONUP || (msg == WM_KEYDOWN && (key == VK_RIGHT || key == VK_LEFT))) {
        uint32_t n = MineThemeCountV1();
        current = (current + ((msg == WM_KEYDOWN && key == VK_LEFT) ? n - 1 : 1)) % n;
        InvalidateRect(w, NULL, FALSE);
        return 0;
    }
    if (msg == WM_PAINT) {
        MineThemeV1 t;
        PAINTSTRUCT ps;
        RECT r;
        HDC dc = BeginPaint(w, &ps);
        GetClientRect(w, &r);
        if (MineGetThemeV1(current, &t)) {
            const wchar_t* captions[] = {L"Start", L"Hover", L"Pressed", L"Disabled"};
            const uint32_t flags[] = {0, MINE_HOVER, MINE_PRESSED, MINE_DISABLED};
            int i;
            SelectObject(dc, GetStockObject(DEFAULT_GUI_FONT));
            SetBkMode(dc, TRANSPARENT);
            block(dc, r, t.window);
            label(dc, (RECT){0,16,r.right,54}, t.text, t.name);
            for (i=0; i<4; ++i) {
                MineButtonV1 b;
                RECT item = {24 + i*132, 72, 144 + i*132, 114};
                if (MineGetButtonV1(current, MINE_PRIMARY | flags[i], &b)) {
                    block(dc, item, b.fill);
                    label(dc, item, b.ink, captions[i]);
                }
            }
            label(dc, (RECT){0,140,r.right,176}, t.secondary, L"Click or use arrow keys to change themes");
        }
        EndPaint(w, &ps);
        return 0;
    }
    return DefWindowProcW(w, msg, key, data);
}
int main(int argc, char** argv) {
    uint32_t i, f, n = MineThemeCountV1();
    MineThemeV1 t;
    MineButtonV1 b;
    MSG msg;
    WNDCLASSW wc = {0};
    HWND w;
    if (!n || MineGetThemeV1(n,&t) || MineGetThemeV1(0,NULL) ||
        MineGetButtonV1(n,0,&b) || MineGetButtonV1(0,64,&b) || MineGetButtonV1(0,0,NULL)) return 1;
    for (i=0; i<n; ++i) {
        if (!MineGetThemeV1(i,&t) || !t.name[0] || t.window == t.text) return 2;
        for (f=0; f<64; ++f)
            if (!MineGetButtonV1(i,f,&b) || (b.fill|b.ink|b.border)>0xffffffu) return 3;
    }
    if (argc >= 2 && !strncmp(argv[1],"--theme=",8)) {
        if (strlen(argv[1])!=9 || argv[1][8]<'1' || argv[1][8]>'9') return 6;
        current=(uint32_t)(argv[1][8]-'1');
        if (current>=n) return 6;
        if (argc==3 && !lstrcmpA(argv[2],"--test")) printf("Theme %u\n",current+1);
        --argc; ++argv;
    }
    if (argc == 2 && !lstrcmpA(argv[1],"--test")) {
        printf("%u themes, %u button combinations OK\n", n, n*64);
        return 0;
    }
    wc.lpfnWndProc = window;
    wc.hInstance = GetModuleHandle(NULL);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.lpszClassName = L"MinePreview";
    if (!RegisterClassW(&wc)) return 4;
    w = CreateWindowW(wc.lpszClassName, L"4DMINE  /  Industrial UI", WS_CAPTION | WS_SYSMENU,
                      CW_USEDEFAULT,CW_USEDEFAULT,580,232,NULL,NULL,wc.hInstance,NULL);
    if (!w) return 5;
    ShowWindow(w, SW_SHOW);
    while (GetMessageW(&msg,NULL,0,0)>0) DispatchMessageW(&msg);
    return 0;
}
