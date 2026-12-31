#pragma once
#include <stdint.h>
#ifdef IP_BUILD
#define IP_API __declspec(dllexport)
#else
#define IP_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Windows HDC. Bounds start at (0,0), in pixels. Nonzero on success.
   Samples are interleaved by channel. Matrix cells and map bins are row-major. */
enum IP_Style { IP_AUTO, IP_LINE, IP_BAR, IP_AREA, IP_SCATTER, IP_STEP, IP_SPLINE };
IP_API int IP_Chart(void* dc,int width,int height,uint32_t theme,const double* samples,
    int frames,int channels,const uint32_t* colorsRGB,uint32_t style);
IP_API int IP_Matrix(void* dc,int width,int height,uint32_t theme,const double* data,
    int columns,int rows,int surface);
/* 0 = pass, positive = defect bin, -1 = uninspected. Wafer requires a square. */
IP_API int IP_Map(void* dc,int width,int height,uint32_t theme,const int* bins,
    int columns,int rows,int wafer);
#ifdef __cplusplus
}
#endif
#undef IP_API
