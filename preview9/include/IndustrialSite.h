#pragma once
#include "IndustrialQuality.h"
#ifdef __cplusplus
extern "C" {
#endif
#ifdef INDUSTRIAL_QUALITY_BUILD
__declspec(dllexport)
#else
__declspec(dllimport)
#endif
/* Row-major [lines][count] measurements. Supply one output per line.
   Maximum 4096 lines and 1000000 samples total. No partial results. */
int IndustrialSiteStudyV1(const double* samples, uint32_t lines, uint32_t count,
    double lower, double upper, IndustrialCapabilityV1* results);
#ifdef __cplusplus
}
#endif
