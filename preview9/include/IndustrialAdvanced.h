#pragma once
#include <IndustrialControls.h>
#ifdef IU_BUILD
#define IG_API __declspec(dllexport)
#else
#define IG_API __declspec(dllimport)
#endif
#ifdef IP_BUILD
#define IA_API __declspec(dllexport)
#else
#define IA_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* SDK 19, Windows x64. Existing IU_Version remains 18.
   All strings are UTF-16 and copied on input. Nonzero means success.
   IDs, dimensions, capacities and input buffers must be valid for the call. */
enum IG_Type { IG_READONLY, IG_TEXT, IG_INTEGER, IG_DECIMAL, IG_CHOICE, IG_CHECK };
enum IA_Result { IA_PASS, IA_REJECT, IA_ERROR };
enum IA_CommandFlags { IA_TOGGLE=1, IA_QUICK=2, IA_SMALL=4, IA_DISABLED=8 };
typedef uint64_t IA_Handle;
#pragma pack(push,8)
typedef struct IG_Column {
    const wchar_t* title;
    int widthDip;
    uint32_t type;
    double minimum,maximum;
    const wchar_t* const* choices;
    uint32_t count;
} IG_Column;
typedef struct IA_Command {
    uint32_t tab, group, id, icon, flags;
    const wchar_t *tabName,*groupName,*label;
} IA_Command;
typedef struct IA_Frame {
    uint32_t size,verdict;
    uint64_t id;
    double fps, milliseconds;
    uint32_t width,height;
    const uint8_t *bgr,*mask;
    uint64_t bgrBytes,maskBytes;
    uint32_t metrics; /* bit 0 CPU, bit 1 GPU, bit 2 RAM. Unset fields are ignored. */
    double cpuPercent,gpuPercent,memoryPercent;
} IA_Frame;
typedef struct IA_Summary {
    uint64_t passed,rejected,errors,selected;
    uint32_t retained,live;
} IA_Summary;
#pragma pack(pop)
/* Bind to an existing empty panel. No header row in row-major data.
   Source rows and columns are zero-based. Poll IU_EDITED for committed cells.
   Check values: L"0" or L"1". IG_Read and IG_Copy return required units including NUL. */
IG_API int IG_Bind(IU_Handle ui,uint32_t panel,const IG_Column* schema,uint32_t columns,
    const wchar_t* const* data,uint32_t rows);
IG_API int IG_Write(IU_Handle ui,uint32_t panel,int sourceRow,int column,const wchar_t* value);
IG_API uint32_t IG_Read(IU_Handle ui,uint32_t panel,int sourceRow,int column,wchar_t* dst,uint32_t capacity);
IG_API int IG_Paste(IU_Handle ui,uint32_t panel,const wchar_t* tsv);
IG_API uint32_t IG_Copy(IU_Handle ui,uint32_t panel,wchar_t* dst,uint32_t capacity);
/* Custom ribbon. UI thread only. Each command ID and group ID is unique to its owner.
   Group commands contiguously by tab and group. Close before destroying the owner. */
IA_API IA_Handle IA_Ribbon(void* parent,uint32_t childId,uint32_t theme,const IA_Command* commands,uint32_t count);
IA_API int IA_Resize(IA_Handle ribbon,int x,int y,int width);
IA_API int IA_Height(IA_Handle ribbon);
IA_API int IA_Tab(IA_Handle ribbon,uint32_t tab);
IA_API int IA_Fold(IA_Handle ribbon,int folded);
IA_API int IA_Enable(IA_Handle ribbon,uint32_t command,int enabled);
IA_API int IA_Invoke(IA_Handle ribbon,uint32_t command);
IA_API int IA_Next(IA_Handle ribbon,uint32_t* command,int* checked);
IA_API int IA_Close(IA_Handle ribbon);
/* Thread-safe inspection history. Increasing nonzero frame IDs. Optional packed
   top-down BGR24 and Mono8 mask. Join workers before unloading the library.
   Draw on the DC owner thread. Select ID zero to return to live mode. */
IA_API IA_Handle IA_Dashboard(uint32_t capacity,uint64_t byteLimit);
IA_API int IA_Submit(IA_Handle board,const IA_Frame* frame);
IA_API int IA_Select(IA_Handle board,uint64_t id);
IA_API int IA_Browse(IA_Handle board,int older,int rejectsOnly);
IA_API int IA_Get(IA_Handle board,IA_Summary* summary);
IA_API int IA_Draw(IA_Handle board,void* dc,IU_Rect bounds,uint32_t theme,int showMask,int showTrend);
IA_API int IA_Reset(IA_Handle board);
IA_API int IA_Release(IA_Handle board);
#ifdef __cplusplus
}
#endif
#undef IG_API
#undef IA_API
