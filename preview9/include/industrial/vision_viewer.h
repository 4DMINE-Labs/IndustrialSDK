#ifndef INDUSTRIAL_VISION_VIEWER_H
#define INDUSTRIAL_VISION_VIEWER_H
#include <stdint.h>
#ifdef IV2D_BUILD
#define IV2D_API __declspec(dllexport)
#else
#define IV2D_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct IV2D_Instance* IV2D_Handle;
enum { IV2D_OK, IV2D_INVALID, IV2D_THREAD, IV2D_BUSY, IV2D_CLOSED, IV2D_LIMIT, IV2D_ERROR };
enum { IV2D_MONO8, IV2D_MONO16LE, IV2D_RGB24, IV2D_BGR24, IV2D_BGRA32 };
#pragma pack(push,8)
typedef struct IV2D_Frame {
    uint32_t size, width, height, format, bottomUp, reserved;
    uint64_t stride, bytes, id;
    const void* data;
} IV2D_Frame;
typedef struct IV2D_Stats {
    uint32_t size, pending;
    uint64_t accepted, replaced, presented, lastId, maxDelayUs, painted, renderErrors;
} IV2D_Stats;
#pragma pack(pop)
IV2D_API uint32_t __cdecl IV2D_Version(void);
/* UI thread. staticHwnd is an HWND. maxFrameBytes limits one packed frame. */
IV2D_API int __cdecl IV2D_Attach(void* staticHwnd, uint64_t maxFrameBytes, IV2D_Handle* out);
/* Any producer thread. Copies before returning. Only the newest pending frame is retained. */
IV2D_API int __cdecl IV2D_Submit(IV2D_Handle viewer, const IV2D_Frame* frame);
/* UI thread. Initialize stats.size before calling. */
IV2D_API int __cdecl IV2D_GetStats(IV2D_Handle viewer, IV2D_Stats* stats);
IV2D_API int __cdecl IV2D_Fit(IV2D_Handle viewer);
IV2D_API int __cdecl IV2D_Levels(IV2D_Handle viewer, int low, int high);
/* UI thread. Join all producers first. Required even after host destruction. */
IV2D_API int __cdecl IV2D_Detach(IV2D_Handle viewer);
#ifdef __cplusplus
}
#endif
#endif
