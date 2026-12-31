#ifndef INDUSTRIAL_ONNX_H
#define INDUSTRIAL_ONNX_H
#include <IndustrialSpatial.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IOX_API __declspec(dllexport)
#else
#define IOX_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef uint64_t IOX_Handle;
enum { IOX_CPU, IOX_GPU };
enum { IOX_RAW, IOX_YOLO8, IOX_YOLO5, IOX_UNET, IOX_BINARY_PROBABILITY };
enum { IOX_UNSUPPORTED=5, IOX_DEVICE=6 };
typedef struct IOX_Config {
    uint32_t backend,task,width,height;
} IOX_Config;
typedef struct IOX_Info {
    IOX_Config config;
    uint32_t rank,shape[4],classes;
    uint64_t inputCount,outputCount;
    wchar_t adapter[128];
} IOX_Info;
/* Trusted ONNX only. One RGB NCHW Float32 input and one Float32 output.
   Use and close on the opening thread. Zero dimensions use static model sizes. */
IOX_API int IOX_Open(const wchar_t* file,const IOX_Config* config,IOX_Handle* model);
IOX_API int IOX_Query(IOX_Handle model,IOX_Info* info);
IOX_API int IOX_Reload(IOX_Handle model,const wchar_t* file);
IOX_API int IOX_Close(IOX_Handle model);
IOX_API int32_t IOX_LastError(void);
/* Normalized CHW input. Counts are Float32 elements. */
IOX_API int IOX_Run(IOX_Handle model,const float* input,uint64_t count,float* output,uint64_t capacity);
/* Query with dest=NULL, bytes=0. First frame, RGB24. */
IOX_API int IOX_LoadRGB(const wchar_t* file,uint8_t* dest,uint64_t bytes,uint32_t* width,uint32_t* height);
/* Packed RGB8. Returned coordinates and labels refer to the source image. */
IOX_API int IOX_Detect(IOX_Handle model,const uint8_t* rgb,uint64_t bytes,uint32_t width,uint32_t height,
    float confidence,float iou,IGS_Box* boxes,uint32_t capacity,uint32_t* required);
IOX_API int IOX_Segment(IOX_Handle model,const uint8_t* rgb,uint64_t bytes,uint32_t width,uint32_t height,
    uint32_t* labels,uint64_t pixels);
#ifdef __cplusplus
}
#endif
#undef IOX_API
#endif
