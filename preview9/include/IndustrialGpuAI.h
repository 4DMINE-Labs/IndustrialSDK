#ifndef INDUSTRIAL_GPU_AI_H
#define INDUSTRIAL_GPU_AI_H
#include <IndustrialGpu.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IGA_API __declspec(dllexport)
#else
#define IGA_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct IGA_Info {
    uint32_t classes, side, stages, synthetic;
    uint64_t weightBytes, scratchBytes, images;
} IGA_Info;
/* Use a live IGP device. Trusted native MobileNet v2 state dictionary. */
IGA_API int IGA_Open(IGP_Handle device, const wchar_t* file, uint32_t classes, uint32_t side, IGP_Handle* model);
/* Two-class 32x32 synthetic model for pipeline checks only. */
IGA_API int IGA_Demo(IGP_Handle device, IGP_Handle* model);
IGA_API int IGA_Query(IGP_Handle device, IGP_Handle model, IGA_Info* info);
IGA_API int IGA_Reload(IGP_Handle device, IGP_Handle model, const wchar_t* file);
/* Float32 NCHW RGB input, row-major raw logits. Host counts are in floats. */
IGA_API int IGA_Predict(IGP_Handle device, IGP_Handle model, const float* input, uint64_t count,
    uint32_t batch, float* logits, uint64_t capacity);
/* Exact-sized device buffers. Read or chain the output on the same device. */
IGA_API int IGA_Run(IGP_Handle device, IGP_Handle model, IGP_Handle input, uint32_t batch, IGP_Handle logits);
IGA_API int IGA_Close(IGP_Handle device, IGP_Handle model);
#ifdef __cplusplus
}
#endif
#undef IGA_API
#endif
