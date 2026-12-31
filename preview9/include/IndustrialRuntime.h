#ifndef INDUSTRIAL_RUNTIME_H
#define INDUSTRIAL_RUNTIME_H
#include <stdint.h>
#include <stddef.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IR_API __declspec(dllexport)
#else
#define IR_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Windows x64. Synchronous, caller-owned buffers, capacities in elements. */
enum { IR_OK=0, IR_ARGUMENT=1, IR_BUFFER=2, IR_ERROR=3 };
IR_API uint32_t IR_Version(void);
/* Packed Mono8. Returns the Otsu mask and 256 bins of the original image. */
IR_API int IR_Inspect(const uint8_t* src, uint64_t bytes, int width, int height,
    uint8_t* mask, uint64_t capacity, uint64_t bins[256]);
IR_API int IR_ImageSize(const wchar_t* file, uint32_t* width, uint32_t* height);
/* STL in mm or embedded glTF/GLB to top-down BGRA8. */
IR_API int IR_Render(const wchar_t* file, int width, int height, uint32_t* pixels, uint64_t capacity);
/* Native MobileNet v2 state dictionary, normalized CHW RGB 224x224, raw logits. */
IR_API int IR_Classify(const wchar_t* weights, const float* input, uint64_t elements,
    float* logits, int classes);
/* Native ResNet18 classification model (UTF-8 path), gray8 image file.
   Returns the highest scoring label and its probability. */
IR_API int IR_PredictImage(const char* model, const wchar_t* file, uint32_t* label, double* probability);
/* Heat map to BGRA8. Anomaly score range [0,peak]. */
IR_API int IR_Heatmap(const float* heat, int width, int height, uint64_t elements,
    float peak, uint32_t* pixels, uint64_t capacity);
/* D2D render target inside BeginDraw, caller's DWrite factory and text format.
   First row contains titles. Cells are row-major UTF-16. */
IR_API int IR_DrawGrid(void* target, void* factory, void* format, int width, int height,
    const wchar_t* const* cells, int rows, int columns, uint32_t theme);
#ifdef __cplusplus
}
#endif
#undef IR_API
#endif
