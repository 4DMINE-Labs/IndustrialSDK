// 4DMINE | MIT example. Static MFC, Unicode, Windows x64.
#include <IndustrialMfc.h>
#include <memory>
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

namespace sdk=IndustrialMfc;
#ifdef INDUSTRIAL_USE_WINAPPEX
using AppBase=CWinAppEx;
#else
using AppBase=CWinApp;
#endif
class NativeApp final : public AppBase {
    std::unique_ptr<CFrameWndEx,decltype(&sdk::DeleteFrame)> frame{nullptr,sdk::DeleteFrame};
    CEdit content;
    CStatic center;
    UINT theme=0;
    bool test=false, verified=false;
    int status=1;
    static bool populate(CDialog& d) {
        using sdk::Field;
        auto edit=dynamic_cast<CEdit*>(sdk::Bind(d,202,Field::Edit));
        auto combo=dynamic_cast<CComboBox*>(sdk::Bind(d,203,Field::Combo));
        auto check=sdk::Bind(d,204,Field::Check);
        auto slider=sdk::Bind(d,205,Field::Slider);
        auto progress=sdk::Bind(d,206,Field::Progress);
        auto scroll=sdk::Bind(d,207,Field::Scroll);
        auto log=dynamic_cast<CListBox*>(sdk::Bind(d,208,Field::Log));
        if(!edit || !combo || !check || !slider || !progress || !scroll || !log) return false;
        edit->SetWindowText(L"Ring 01");
        combo->AddString(L"Station 01"); combo->AddString(L"Station 02"); combo->SetCurSel(0);
        d.CheckDlgButton(204,BST_CHECKED);
        if(!sdk::SetInvalid(*edit,false) || !sdk::StyleButton(d,IDOK,sdk::Icon::None,6) ||
           !sdk::SetRange(*slider,0,100,65) || !sdk::SetRange(*progress,0,100,65) ||
           !sdk::SetRange(*scroll,0,100,42) ||
           !sdk::Append(*log,sdk::Level::Info,L"08:00",L"Line 1",L"Ready") ||
           !sdk::Append(*log,sdk::Level::Warning,L"08:01",L"Line 1",L"Check limits")) return false;
        auto tree=sdk::Tree(d,209);
        if(!tree || !sdk::AddNode(*tree,1,0,L"Line 1",sdk::Icon::Inspect) ||
           !sdk::AddNode(*tree,2,1,L"Station 01",sdk::Icon::Camera)) return false;
        const sdk::Column columns[]={{L"Feature",3,false},{L"mm",2,true}};
        auto report=sdk::VirtualGrid(d,211,columns,2);
        LPCWSTR data[]={L"Bore",L"12.04",L"Depth",L"2.01"};
        if(!report || !sdk::SetRows(*report,data,2,2) || !sdk::Sort(*report,1,true) ||
           !sdk::SelectCell(*report,0,1)) return false;
        const int visible[]={211}, help[]={212};
        const sdk::Page pages[]={{L"Measurements",visible,1},{L"Notes",help,1}};
        auto tabs=sdk::Tabs(d,210,pages,2);
        return tabs && sdk::SelectPage(*tabs,1) && sdk::SelectPage(*tabs,0) &&
               log->GetCount()==2 && report->GetItemCount()==2;
    }
    static void event(CWnd* host,UINT id,int code,void* context) {
        auto& app=*static_cast<NativeApp*>(context);
        if(id==0 && code==WM_INITDIALOG) {
            app.verified=populate(*static_cast<CDialog*>(host));
            if(app.test || !app.verified) host->PostMessage(WM_COMMAND,IDCANCEL);
        } else if(host==app.frame.get()) {
            if(id==301) {
                std::unique_ptr<CDialog> dialog(sdk::NewDialog(200,host,app.theme,event,&app));
                if(dialog) dialog->DoModal();
            } else if(id==302) {
                app.theme=(app.theme+1)%9;
                sdk::ApplyTheme(*host,app.theme);
                sdk::Scrollbars(app.content.m_hWnd,app.theme);
            } else if(id==303 && !app.test) {
                CPoint pos; GetCursorPos(&pos);
                const sdk::MenuItem items[]={{301,L"Inspection setup",false,true},{302,L"Next theme",false,true}};
                UINT selected=0;
                if(sdk::Popup(*host,items,2,pos,app.theme,&selected) && selected) host->PostMessage(WM_COMMAND,selected);
            }
        }
    }
    bool create() {
        sdk::Install();
        frame.reset(sdk::NewFrame(theme,event,this));
        if(!frame || !frame->Create(nullptr,L"Industrial UI   /   Native MFC workspace",
            WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CRect(60,60,1060,720))) return false;
        m_pMainWnd=frame.get();
        sdk::NativeTitle(frame->m_hWnd,theme);
        if(!sdk::InitDocking(*frame) || !sdk::DragPolicy(*frame,sdk::Drag::Outline,8)) return false;
        auto ribbon=sdk::AddRibbon(*frame);
        auto tab=ribbon?ribbon->AddCategory(L"Inspection",0,0):nullptr;
        auto panel=tab?tab->AddPanel(L"Workspace"):nullptr;
        if(!panel || !sdk::AddCommand(*panel,301,L"Setup",sdk::Icon::Settings) ||
           !sdk::AddCommand(*panel,302,L"Theme",sdk::Icon::Eye) ||
           !sdk::AddCommand(*panel,303,L"Menu",sdk::Icon::Open)) return false;
        ribbon->ForceRecalcLayout();
        if(!center.Create(L"Open Setup to edit the simulated inspection.",WS_CHILD|WS_VISIBLE|SS_CENTER|SS_CENTERIMAGE,
            CRect(0,0,1,1),frame.get(),AFX_IDW_PANE_FIRST)) return false;
        auto pane=sdk::AddPane(*frame,320,L"Stations",CBRS_ALIGN_LEFT,CSize(230,300));
        if(!pane || !content.Create(WS_VISIBLE|WS_CHILD|WS_VSCROLL|ES_MULTILINE|ES_READONLY,
            CRect(0,0,1,1),pane,321) || !sdk::BindContent(*pane,content)) return false;
        content.SetWindowText(L"Station 01\r\nStation 02\r\nStation 03");
        frame->RecalcLayout();
        return sdk::Scrollbars(content.m_hWnd,theme);
    }
    BOOL InitInstance() override {
        AppBase::InitInstance();
        INITCOMMONCONTROLSEX init{sizeof(init),ICC_WIN95_CLASSES};
        CString args=CString(m_lpCmdLine).Trim();
        test=args==L"--test";
        if(args.GetLength()==9 && args.Left(8)==L"--theme=" && args[8]>=L'1' && args[8]<=L'9')
            theme=UINT(args[8]-L'1');
        if(!InitCommonControlsEx(&init) || !create()) return FALSE;
        if(test) {
            frame->SendMessage(WM_COMMAND,302);
            frame->SendMessage(WM_COMMAND,301);
            status=verified && theme==1 && sdk::Scrollbars(content.m_hWnd,theme,false)?0:2;
            frame->SendMessage(WM_CLOSE);
            if(frame->GetSafeHwnd()) status=3;
            return FALSE;
        }
        frame->ShowWindow(SW_SHOW);
        status=0;
        return TRUE;
    }
    int ExitInstance() override {
        if(frame && frame->GetSafeHwnd()) frame->DestroyWindow();
        m_pMainWnd=nullptr; frame.reset();
        AppBase::ExitInstance();
        return status;
    }
} app;
