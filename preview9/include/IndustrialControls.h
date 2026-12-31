#ifndef INDUSTRIAL_CONTROLS_H
#define INDUSTRIAL_CONTROLS_H
#include <stdint.h>
#include <stddef.h>
#ifdef IU_BUILD
#define IU_API __declspec(dllexport)
#else
#define IU_API __declspec(dllimport)
#endif
#ifdef __cplusplus
extern "C" {
#endif
/* Windows x64. UI thread only. All input strings and arrays are copied.
   Return 1 on success, 0 on failure unless documented. Never unload with live sessions. */
typedef uint64_t IU_Handle;
typedef struct IU_Rect { int x,y,w,h; } IU_Rect;
enum IU_Kind { IU_BUTTON, IU_TOGGLE, IU_LABEL, IU_EDIT, IU_COMBO, IU_CHECK,
    IU_GROUP, IU_SCROLL, IU_SLIDER, IU_PROGRESS };
enum IU_Icon { IU_ICON_NONE, IU_ICON_OPEN, IU_ICON_SAVE, IU_ICON_FIT, IU_ICON_CHART,
    IU_ICON_EYE, IU_ICON_CAMERA, IU_ICON_MOTION, IU_ICON_INSPECT, IU_ICON_SETTINGS,
    IU_ICON_ALARM, IU_ICON_START, IU_ICON_STOP, IU_ICON_PAUSE, IU_ICON_RESET,
    IU_ICON_LIGHT, IU_ICON_TRIGGER, IU_ICON_IO, IU_ICON_RECIPE, IU_ICON_PASS, IU_ICON_FAIL,
    IU_ICON_ZOOM_IN, IU_ICON_ZOOM_OUT, IU_ICON_POLYGON, IU_ICON_PROFILE, IU_ICON_PIN,
    IU_ICON_UNPIN, IU_ICON_MAXIMIZE, IU_ICON_RESTORE, IU_ICON_CLOSE, IU_ICON_DOCK,
    IU_ICON_FLOAT, IU_ICON_LEFT, IU_ICON_RIGHT, IU_ICON_UP, IU_ICON_DOWN, IU_ICON_GROUP,
    IU_ICON_NEW_FILE, IU_ICON_ADD_FOLDER, IU_ICON_SAVE_ALL, IU_ICON_FIND_FOLDER,
    IU_ICON_ADD_CAMERA, IU_ICON_RUN_FILE };
enum IU_Flag { IU_DISABLED=1, IU_HIDDEN=2, IU_CHECKED=4, IU_VERTICAL=8, IU_PASS_THROUGH=16 };
enum IU_PropertyKind { IU_SECTION, IU_TEXT, IU_INTEGER, IU_DECIMAL, IU_CHOICE, IU_BOOLEAN, IU_READONLY };
enum IU_Action { IU_CLICK, IU_CHANGE, IU_EDITED, IU_SELECT, IU_TAB, IU_SPLIT, IU_EXPAND,
    IU_SORT, IU_PASTE, IU_STRUCTURE, IU_APPEARANCE, IU_VALUE, IU_TREE };
enum IU_DockSide { IU_FLOATING, IU_LEFT, IU_RIGHT, IU_TOP, IU_BOTTOM };
enum IU_SelectMode { IU_CELL, IU_ROW, IU_COLUMN };
#pragma pack(push,8)
typedef struct IU_Item {
    uint32_t size,id,kind,flags;
    IU_Rect rect;
    const wchar_t* text;
    int minimum,maximum,value;
    uint32_t icon,opacity;
    const wchar_t* const* choices;
    uint32_t count;
} IU_Item;
typedef struct IU_Property {
    uint32_t id,kind;
    const wchar_t *name,*value,*unit;
    double minimum,maximum;
    int decimals;
    const wchar_t* const* choices;
    uint32_t count;
} IU_Property;
typedef struct IU_Page { const wchar_t* name; const uint32_t* items; uint32_t count; } IU_Page;
typedef struct IU_Event { uint32_t action,panel,id; int value,column; } IU_Event;
#pragma pack(pop)
IU_API uint32_t IU_Version(void);
/* Child rectangle is physical pixels. Other rectangles are DIP. Theme is zero-based. */
IU_API IU_Handle IU_Create(void* parent, uint32_t childId, IU_Rect pixels, uint32_t theme);
IU_API IU_Handle IU_AttachOverlay(void* canvas, uint32_t theme);
IU_API void* IU_Window(IU_Handle handle);
IU_API int IU_Close(IU_Handle handle);
/* Overlay only. Draw inside BeginDraw at 96 DPI. Forward input before default handling.
   Message and Translate return 1 if consumed. Pass MSG* before TranslateMessage. */
IU_API int IU_Draw(IU_Handle handle, void* d2dRenderTarget);
IU_API int IU_Message(IU_Handle handle, uint32_t message, uintptr_t wp, intptr_t lp);
IU_API int IU_Translate(IU_Handle handle, void* message);
IU_API int IU_Discard(IU_Handle handle);
IU_API int IU_Poll(IU_Handle handle, IU_Event* eventOut);
IU_API int IU_Theme(IU_Handle handle, uint32_t theme);
/* Panel 0 denotes root. Set uses an existing ID to replace a control. Opacity 0..255. */
IU_API int IU_Set(IU_Handle handle, uint32_t panel, const IU_Item* item);
IU_API int IU_Remove(IU_Handle handle, uint32_t panel, uint32_t id);
IU_API int IU_Colors(IU_Handle handle, uint32_t panel, uint32_t id,
    uint32_t fieldRGB, uint32_t textRGB, uint32_t accentRGB);
/* Returns required UTF-16 count including NUL. Query with buffer=NULL. */
IU_API uint32_t IU_Read(IU_Handle handle, uint32_t panel, uint32_t id,
    wchar_t* buffer, uint32_t capacity, int* value);
IU_API int IU_Panel(IU_Handle handle, uint32_t id, const wchar_t* title, IU_Rect rect);
IU_API int IU_ShowPanel(IU_Handle handle, uint32_t panel, int visible);
IU_API int IU_RemovePanel(IU_Handle handle, uint32_t panel);
IU_API int IU_Dock(IU_Handle handle, uint32_t panel, uint32_t side);
IU_API int IU_Tabs(IU_Handle handle, uint32_t panel, const IU_Page* pages, uint32_t count, int selected);
IU_API int IU_SelectTab(IU_Handle handle, uint32_t panel, int index);
IU_API int IU_Split(IU_Handle handle, uint32_t panel, int topBottom, int trailingDip,
    const uint32_t* trailingIds, uint32_t count);
IU_API int IU_Properties(IU_Handle handle, uint32_t panel, const IU_Property* rows, uint32_t count);
IU_API int IU_Commit(IU_Handle handle, uint32_t panel, uint32_t id, const wchar_t* text);
/* UTF-16 cells in row order, row 0 contains headers. Data indices are zero-based. */
IU_API int IU_Grid(IU_Handle handle, uint32_t panel, const wchar_t* const* cells,
    uint32_t rowsIncludingHeader, uint32_t columns, const int* widthsDip);
IU_API int IU_Select(IU_Handle handle, uint32_t panel, int sourceRow, int column, uint32_t mode);
IU_API int IU_Selection(IU_Handle handle, uint32_t panel, int* sourceRow, int* column);
IU_API int IU_Sort(IU_Handle handle, uint32_t panel, int column, int ascending);
IU_API int IU_Tree(IU_Handle handle, IU_Rect rect);
IU_API int IU_Node(IU_Handle handle, uint32_t parent, uint32_t id, const wchar_t* label, int expanded);
IU_API int IU_SelectNode(IU_Handle handle, uint32_t id);
IU_API int IU_Toolbar(IU_Handle handle, const uint32_t* rootIds, const int* widthsDip, uint32_t count);
IU_API int IU_Status(IU_Handle handle, const wchar_t* text);
#ifdef __cplusplus
}
#endif
#undef IU_API
#endif
