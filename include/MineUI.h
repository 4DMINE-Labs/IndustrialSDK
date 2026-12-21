/* Copyright (c) 2026 4DMINE. See LICENSE.txt. */
#ifndef MINE_UI_V1_H
#define MINE_UI_V1_H
#include <stdint.h>
#include <stddef.h>
#ifdef MINEUI_BUILD
#define MINE_API __declspec(dllexport)
#else
#define MINE_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Win32 x64. Colors are 0x00RRGGBB, not COLORREF. No ownership transfer. */
typedef struct MineThemeV1 {
    wchar_t name[64];
    uint32_t window, surface, text, secondary, border, accent, success, warning, error;
} MineThemeV1;
typedef struct MineButtonV1 { uint32_t fill, ink, border; } MineButtonV1;
enum MineFlags {
    MINE_PRIMARY=1, MINE_HOVER=2, MINE_PRESSED=4, MINE_FOCUS=8,
    MINE_DISABLED=16, MINE_CHECKED=32
};
MINE_API uint32_t MineThemeCountV1(void);
/* Both getters return 1 on success and 0 for invalid input. Index is zero-based. */
MINE_API int MineGetThemeV1(uint32_t index, MineThemeV1* out);
MINE_API int MineGetButtonV1(uint32_t index, uint32_t flags, MineButtonV1* out);
/* Pass a live Unicode dialog HWND from its UI thread. Apply again to change
   theme or discover new direct children. Detach before unloading the DLL.
   Destruction detaches automatically. Returns 1 on success, 0 on failure. */
MINE_API int MineApplyDialogThemeV1(void* dialog, uint32_t index);
MINE_API int MineDetachDialogThemeV1(void* dialog);
/* Preview 6. Pass a Unicode child HWND on its UI thread. No dialog attachment required.
   Overrides survive parent theme changes. Detach before reparenting or DLL unload.
   Palette is copied. Set a preset first or supply a complete palette directly. */
MINE_API int MineApplyControlThemeV1(void* control, uint32_t index);
MINE_API int MineSetControlPaletteV1(void* control, MineThemeV1* palette);
MINE_API int MineGetControlPaletteV1(void* control, MineThemeV1* out);
MINE_API int MineDetachControlThemeV1(void* control);
/* Requires an individual override. Borrowed HFONT must remain alive until reset
   (NULL), detach or window destruction. The application owns layout and resizing. */
MINE_API int MineSetControlFontV1(void* control, void* font);
/* Return zero on invalid window. Scale nonnegative device-independent pixels. */
MINE_API uint32_t MineGetWindowDpiV1(void* window);
MINE_API uint32_t MineScaleDipV1(void* window, uint32_t dip);
#ifdef __cplusplus
}
#endif
#undef MINE_API
#endif
