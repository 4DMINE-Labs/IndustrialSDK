#pragma once
#include <stdint.h>
#if defined(INDUSTRIAL_QUALITY_BUILD)
#define INDUSTRIAL_QUALITY_API __declspec(dllexport)
#else
#define INDUSTRIAL_QUALITY_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
typedef struct IndustrialCapabilityV1 {
    double mean, cp, cpk, pp, ppk;
    uint32_t outside;
} IndustrialCapabilityV1;
/* Ordered measurements, 2..1000000 samples. Returns 0 if the indices are
   undefined, input is invalid or allocation fails. Output unchanged on failure. */
INDUSTRIAL_QUALITY_API int IndustrialCapabilityStudyV1(const double* samples, uint32_t count,
    double lower, double upper, IndustrialCapabilityV1* result);
#ifdef __cplusplus
}
#endif
#undef INDUSTRIAL_QUALITY_API
