#ifndef INDUSTRIAL_PROCESSING_H
#define INDUSTRIAL_PROCESSING_H
#include <IndustrialRuntime.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IX_API __declspec(dllexport)
#else
#define IX_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* CPU, synchronous. IR_OK on success. Capacities count elements. */
typedef uint64_t IX_Handle;
enum { IX_IDLE, IX_RUNNING, IX_PAUSING, IX_PAUSED, IX_COMPLETED, IX_STOPPED, IX_FAULTED };
enum { IX_START, IX_PAUSE, IX_RESUME, IX_STOP, IX_TRIP, IX_RESET };
enum { IX_WAIT, IX_ADVANCE, IX_RETRY, IX_FAIL };
typedef struct IX_Status {
    uint64_t run, visit;
    uint32_t state, step, attempt, cause;
} IX_Status;
/* Sequential program. One timeout per step in ms. Poll even when waiting. */
IX_API int IX_Create(const uint32_t* timeouts, uint32_t count, uint32_t retries, IX_Handle* out);
IX_API int IX_Command(IX_Handle sequence, int command);
IX_API int IX_Tick(IX_Handle sequence, int action, IX_Status* out);
IX_API int IX_Get(IX_Handle sequence, IX_Status* out);
IX_API int IX_Close(IX_Handle sequence);
/* Packed RGB/BGR bytes to normalized RGB CHW. Optional mean and stddev each have 3 entries. */
IX_API int IX_Prepare(const uint8_t* src, uint64_t bytes, int width, int height, int bgr,
    const float* mean, const float* stddev, float* output, uint64_t capacity);
IX_API int IX_MatMul(const float* a, uint64_t na, const float* b, uint64_t nb,
    int rows, int inner, int cols, float* output, uint64_t capacity);
typedef struct IX_Score { uint32_t label; float probability; } IX_Score;
IX_API int IX_TopK(const float* logits, uint32_t classes, IX_Score* output, uint32_t k);
/* Trusted native MobileNet v2 state dictionary. NCHW RGB input, raw logits per image. */
IX_API int IX_OpenModel(const wchar_t* file, uint32_t classes, uint32_t side, IX_Handle* out);
IX_API int IX_Reload(IX_Handle model, const wchar_t* file);
IX_API int IX_Predict(IX_Handle model, const float* input, uint64_t elements, uint32_t batch,
    float* output, uint64_t capacity);
IX_API int IX_CloseModel(IX_Handle model);
#ifdef __cplusplus
}
#endif
#undef IX_API
#endif
