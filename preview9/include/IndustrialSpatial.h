#ifndef INDUSTRIAL_SPATIAL_H
#define INDUSTRIAL_SPATIAL_H
#include <IndustrialGpu.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IGS_API __declspec(dllexport)
#else
#define IGS_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct IGS_Spec { uint32_t width,height,features,classes; } IGS_Spec;
typedef struct IGS_Info {
    IGS_Spec spec;
    uint32_t synthetic,tiles;
    uint64_t weightCount,headCount,images;
} IGS_Info;
typedef struct IGS_Box {
    float left,top,right,bottom,score;
    uint32_t label;
} IGS_Box;
/* Float32 weights are copied. Classes exclude background. */
IGS_API int IGS_Layout(const IGS_Spec* spec, IGS_Info* info);
IGS_API int IGS_Open(IGP_Handle device,const IGS_Spec* spec,const float* weights,
    uint64_t count,IGP_Handle* model);
IGS_API int IGS_Demo(IGP_Handle device,uint32_t width,uint32_t height,IGP_Handle* model);
IGS_API int IGS_Reload(IGP_Handle device,IGP_Handle model,const float* weights,uint64_t count);
IGS_API int IGS_Query(IGP_Handle device,IGP_Handle model,IGS_Info* info);
/* Exact-sized buffers. RGB Float32 NCHW, Float32 candidate rows and UInt32 masks. */
IGS_API int IGS_Run(IGP_Handle device,IGP_Handle model,IGP_Handle input,uint32_t batch,
    IGP_Handle head,IGP_Handle mask);
/* One frame, input pixel coordinates. Background is zero, classes start at one.
   On IR_BUFFER for boxes, required receives the number of boxes. */
IGS_API int IGS_Decode(const IGS_Spec* spec,const float* head,uint64_t count,
    float confidence,float iou,IGS_Box* boxes,uint32_t capacity,uint32_t* required);
IGS_API int IGS_Predict(IGP_Handle device,IGP_Handle model,const float* input,uint64_t count,
    float confidence,float iou,IGS_Box* boxes,uint32_t capacity,uint32_t* required,
    uint32_t* mask,uint64_t pixels);
IGS_API int IGS_Close(IGP_Handle device,IGP_Handle model);
#ifdef __cplusplus
}
#endif
#undef IGS_API
#endif
