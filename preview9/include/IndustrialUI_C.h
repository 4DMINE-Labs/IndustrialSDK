/* Copyright (c) 2026 4DMINE. See LICENSE.txt. */
#ifndef INDUSTRIAL_UI_V1_H
#define INDUSTRIAL_UI_V1_H
#include <stdint.h>
#include <stddef.h>
#ifdef INDUSTRIAL_UI_C_BUILD
#define INDUSTRIAL_UI_C_API __declspec(dllexport)
#else
#define INDUSTRIAL_UI_C_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Win32 x64. Colors are 0x00RRGGBB, not COLORREF. No ownership transfer. */
typedef struct IndustrialThemeV1 {
    wchar_t name[64];
    uint32_t window, surface, text, secondary, border, accent, success, warning, error;
} IndustrialThemeV1;
typedef struct IndustrialButtonV1 { uint32_t fill, ink, border; } IndustrialButtonV1;
enum IndustrialFlags {
    INDUSTRIAL_PRIMARY=1, INDUSTRIAL_HOVER=2, INDUSTRIAL_PRESSED=4, INDUSTRIAL_FOCUS=8,
    INDUSTRIAL_DISABLED=16, INDUSTRIAL_CHECKED=32
};
INDUSTRIAL_UI_C_API uint32_t IndustrialThemeCountV1(void);
/* Both getters return 1 on success and 0 for invalid input. Index is zero-based. */
INDUSTRIAL_UI_C_API int IndustrialGetThemeV1(uint32_t index, IndustrialThemeV1* out);
INDUSTRIAL_UI_C_API int IndustrialGetButtonV1(uint32_t index, uint32_t flags, IndustrialButtonV1* out);
/* Pass a live Unicode dialog HWND from its UI thread. Apply again to change
   theme or discover new direct children. Detach before unloading the DLL.
   Destruction detaches automatically. Returns 1 on success, 0 on failure. */
INDUSTRIAL_UI_C_API int IndustrialApplyDialogThemeV1(void* dialog, uint32_t index);
INDUSTRIAL_UI_C_API int IndustrialDetachDialogThemeV1(void* dialog);
#ifdef __cplusplus
}
#endif
#undef INDUSTRIAL_UI_C_API
#endif
