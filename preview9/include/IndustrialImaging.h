#pragma once
#include <industrial/vision_viewer.h>
#ifdef INDUSTRIAL_RUNTIME_BUILD
#define IV_API __declspec(dllexport)
#else
#define IV_API __declspec(dllimport)
#endif
#ifdef IV2D_BUILD
#define IV_VIEW __declspec(dllexport)
#else
#define IV_VIEW __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* All functions return IV2D_OK (0) on success, IV2D_LIMIT for insufficient
   capacity and another IV2D status on failure. Pointers are borrowed per call.
   Rectangles use half-open pixel bounds. Profile endpoints are pixel indices. */
enum IV_Operation { IV_GRAY, IV_INVERT, IV_BOX, IV_GAUSSIAN, IV_MEDIAN, IV_SOBEL,
    IV_ERODE, IV_DILATE, IV_THRESHOLD, IV_OTSU };
enum IV_Tool { IV_ROI, IV_PROFILE, IV_POLYGON, IV_FINISH, IV_UNDO, IV_CLEAR };
enum IV_Mode { IV_GPU, IV_SOFTWARE };
typedef uint64_t IV3_Handle;
#pragma pack(push,8)
typedef struct IV_Box { int left,top,right,bottom; } IV_Box;
typedef struct IV_Line { int x0,y0,x1,y1; } IV_Line;
typedef struct IV_Distribution {
    uint64_t count;
    int minimum,maximum;
    double mean,deviation;
} IV_Distribution;
typedef struct IV_Blob {
    IV_Box bounds;
    uint64_t area,perimeter;
    double centerX,centerY,circularity;
} IV_Blob;
typedef struct IV_Point { double x,y,z; } IV_Point;
typedef struct IV_Hit { uint32_t id; IV_Point position; } IV_Hit;
#pragma pack(pop)
/* Vision: Mono8, RGB24, BGR24 or BGRA32. Output is tightly packed top-down Mono8.
   Use NULL and zero to query the count for variable outputs before allocating. */
IV_API int IV_LoadGray(const wchar_t* path,uint8_t* output,uint64_t capacity,uint32_t* width,uint32_t* height);
IV_API int IV_Filter(const IV2D_Frame* frame,uint32_t op,int low,int high,uint8_t* output,uint64_t capacity);
IV_API int IV_Stats(const IV2D_Frame* frame,const IV_Box* roi,IV_Distribution* result,uint64_t bins[256]);
IV_API int IV_Profile(const IV2D_Frame* frame,IV_Line line,uint16_t* samples,uint32_t capacity,uint32_t* count);
IV_API int IV_Blobs(const IV2D_Frame* frame,int low,int high,uint32_t minArea,IV_Blob* blobs,uint32_t capacity,uint32_t* count);
/* 2D viewer extensions. UI thread only. Apply to the last presented frame.
   IV2D_Analyze displays detections; passing minArea=0 clears them. */
IV_VIEW int IV2D_Background(IV2D_Handle view,uint32_t rgb);
IV_VIEW int IV2D_Tool(IV2D_Handle view,uint32_t tool);
IV_VIEW int IV2D_Regions(IV2D_Handle view,IV_Box* boxes,uint32_t capacity,uint32_t* count);
IV_VIEW int IV2D_SelectRegion(IV2D_Handle view,uint32_t index,const IV_Box* newBounds);
IV_VIEW int IV2D_Line(IV2D_Handle view,IV_Line* line);
IV_VIEW int IV2D_Analyze(IV2D_Handle view,int low,int high,uint32_t minArea,uint32_t* count);
/* Persistent D3D11 scene. All calls on the creator thread. Coordinates in metres.
   Camera input uses pixels in the most recent rendered size. Render capacity in
   uint32_t pixels, BGRA8, top down. Owner must close before unloading the DLL. */
IV_API int IV3_Create(int width,int height,uint32_t mode,IV3_Handle* handle);
IV_API int IV3_Open(IV3_Handle h,const wchar_t* path,double stlUnitMetres);
IV_API int IV3_Mesh(IV3_Handle h,const IV_Point* triangles,uint32_t vertexCount,uint32_t rgb);
IV_API int IV3_Cloud(IV3_Handle h,const IV_Point* points,uint32_t count);
IV_API int IV3_Fit(IV3_Handle h);
IV_API int IV3_Orbit(IV3_Handle h,double dx,double dy);
IV_API int IV3_Pan(IV3_Handle h,double dx,double dy);
IV_API int IV3_Zoom(IV3_Handle h,double x,double y,double factor);
IV_API int IV3_Projection(IV3_Handle h,int perspective);
/* Keep the positive half-space. Zero normal clears clipping. Caps are for closed meshes. */
IV_API int IV3_Section(IV3_Handle h,IV_Point origin,IV_Point normal,int cap,uint32_t rgb);
IV_API int IV3_Background(IV3_Handle h,uint32_t rgb);
IV_API int IV3_Pick(IV3_Handle h,double x,double y,IV_Hit* hit);
IV_API int IV3_Render(IV3_Handle h,int width,int height,int wire,uint32_t* output,uint64_t capacity);
IV_API int IV3_Close(IV3_Handle h);
#ifdef __cplusplus
}
#endif
#undef IV_VIEW
#undef IV_API
