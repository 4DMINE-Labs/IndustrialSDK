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
/* Preview 7. Existing Unicode SysListView32 report, stored text, owning UI
   thread. Logical indices start at zero. All columns start read-only.
   Shift selection extends from anchor to active cell. Row mode spans all columns. */
typedef struct MineGridRangeV1 {
    uint32_t anchorRow, anchorColumn, row, column, rowMode;
} MineGridRangeV1;
MINE_API int MineGridAttachV1(void* grid, uint32_t rowMode);
MINE_API int MineGridDetachV1(void* grid);
MINE_API int MineGridSetRowModeV1(void* grid, uint32_t rowMode);
MINE_API int MineGridSetEditableV1(void* grid, uint32_t column, uint32_t editable);
MINE_API int MineGridSelectV1(void* grid, uint32_t anchorRow, uint32_t anchorColumn, uint32_t row, uint32_t column);
MINE_API int MineGridGetSelectionV1(void* grid, MineGridRangeV1* out);
MINE_API int MineGridBeginEditV1(void* grid);
MINE_API int MineGridEndEditV1(void* grid, uint32_t commit);
/* Export returns required UTF-16 units including NUL. NULL queries size.
   Paste starts at the active cell, or column zero in row mode. No growth. */
MINE_API uint32_t MineGridExportV1(void* grid, wchar_t* buffer, uint32_t capacity);
MINE_API int MineGridPasteV1(void* grid, const wchar_t* tsv);
#ifdef __cplusplus
}
#endif
#undef MINE_API
#endif
