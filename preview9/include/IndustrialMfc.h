/* Copyright (c) 2026 4DMINE. See LICENSE.txt.
   Windows x64 Unicode, MSVC v143 Release, static MFC and /MT. UI thread only.
   Include before windows.h. Link IndustrialMfc.lib. No global manager is installed implicitly. */
#pragma once
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxribbonbar.h>
#include <afxribbonpanel.h>
#include <afxribboncategory.h>

namespace IndustrialMfc {
enum class Drag { Live, Outline, Tint };
enum class Icon { None, Open, Save, Fit, Chart, Eye, Camera, Motion, Inspect, Settings, Alarm, Start, Stop };
enum class Level { Info, Warning, Alarm };
enum class Field { Edit, Combo, Check, Slider, Progress, Scroll, Log };
struct MenuItem { UINT id; LPCWSTR label; bool checked; bool enabled; };
using Event = void (*)(CWnd*,UINT,int,void*);
// Install once in InitInstance. Frame and Dialog are caller owned. DestroyWindow before DeleteFrame or dialog delete.
// Returned child pointers are borrowed. Event callbacks must return before closing their owner.
void Install();
CFrameWndEx* NewFrame(UINT theme,Event callback=nullptr,void* context=nullptr);
void DeleteFrame(CFrameWndEx* frame);
bool InitDocking(CFrameWndEx& frame,bool autoHide=true);
bool DragPolicy(CFrameWndEx& frame,Drag mode,UINT intervalMs);
CDockablePane* AddPane(CFrameWndEx& frame,UINT id,LPCWSTR title,DWORD side,CSize sizeDip);
bool BindContent(CDockablePane& pane,CWnd& child);
CMFCRibbonBar* AddRibbon(CFrameWndEx& frame);
bool AddCommand(CMFCRibbonPanel& panel,UINT id,LPCWSTR label,Icon glyph,bool large=true);
bool ApplyTheme(CWnd& host,UINT theme);
bool NativeTitle(HWND window,UINT theme,bool reset=false);
bool Scrollbars(HWND control,UINT theme,bool enable=true);
bool Popup(CWnd& owner,const MenuItem* items,UINT count,CPoint screen,UINT theme,UINT* selected);
CDialog* NewDialog(UINT resource,CWnd* parent,UINT theme,Event callback=nullptr,void* context=nullptr);
CWnd* Bind(CDialog& dialog,UINT id,Field field);
bool SetRange(CWnd& control,int minimum,int maximum,int value,int step=1,int page=10);
bool Append(CListBox& log,Level level,LPCWSTR time,LPCWSTR source,LPCWSTR message);
bool StyleButton(CDialog& dialog,UINT id,Icon glyph,int radiusDip,bool toggle=false);
bool SetInvalid(CEdit& edit,bool invalid);
struct Page { LPCWSTR label; const int* controls; UINT count; };
struct Column { LPCWSTR label; int weight; bool numeric; };
CTabCtrl* Tabs(CDialog& dialog,UINT id,const Page* pages,UINT count);
bool SelectPage(CTabCtrl& tabs,int index);
CTreeCtrl* Tree(CDialog& dialog,UINT id);
bool AddNode(CTreeCtrl& tree,UINT id,UINT parent,LPCWSTR label,Icon glyph=Icon::None);
CListCtrl* VirtualGrid(CDialog& dialog,UINT id,const Column* columns,UINT count);
bool SetRows(CListCtrl& grid,LPCWSTR const* values,UINT rows,UINT columns);
bool Sort(CListCtrl& grid,int column,bool ascending);
bool SelectCell(CListCtrl& grid,int sourceRow,int column,bool extend=false);
}
