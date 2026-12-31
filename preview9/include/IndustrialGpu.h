#ifndef INDUSTRIAL_GPU_H
#define INDUSTRIAL_GPU_H
#include <IndustrialRuntime.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IGP_API __declspec(dllexport)
#else
#define IGP_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef uint64_t IGP_Handle;
enum { IGP_HARDWARE=0, IGP_WARP=1, IGP_UNAVAILABLE=4 };
enum { IGP_RELU=0, IGP_THRESHOLD=1, IGP_SIGMOID=2 };
typedef struct IGP_Info {
    wchar_t name[128];
    uint64_t dedicatedBytes, allocatedBytes, uploads, downloads, dispatches;
    uint32_t software, vendor;
} IGP_Info;
/* All calls return IR_OK on success. No implicit software fallback. */
IGP_API int IGP_Create(int backend, IGP_Handle* device);
IGP_API int IGP_Query(IGP_Handle device, IGP_Info* info);
IGP_API int IGP_Close(IGP_Handle device);
/* Buffer sizes and transfers are in bytes. Write replaces the full contents.
   Read waits for completion. Close releases all remaining device buffers. */
IGP_API int IGP_Allocate(IGP_Handle device, uint64_t bytes, IGP_Handle* buffer);
IGP_API int IGP_Write(IGP_Handle device, IGP_Handle buffer, const void* data, uint64_t bytes);
IGP_API int IGP_Read(IGP_Handle device, IGP_Handle buffer, void* data, uint64_t capacity);
IGP_API int IGP_Free(IGP_Handle device, IGP_Handle buffer);
/* Exact sizes, distinct output. Packed RGB/BGR bytes to RGB Float32 CHW.
   Optional mean and positive stddev are arrays of three values in RGB order. */
IGP_API int IGP_Prepare(IGP_Handle device, IGP_Handle pixels, int width, int height,
    int bgr, const float* mean, const float* stddev, IGP_Handle output);
/* Row-major Float32 matrices. */
IGP_API int IGP_MatMul(IGP_Handle device, IGP_Handle a, IGP_Handle b,
    int rows, int inner, int columns, IGP_Handle output);
/* Float32 elementwise operation. Threshold returns 1 if x >= cutoff, else 0. */
IGP_API int IGP_Activate(IGP_Handle device, IGP_Handle input, int operation,
    float cutoff, IGP_Handle output);
#ifdef __cplusplus
}
#endif
#undef IGP_API
#endif
