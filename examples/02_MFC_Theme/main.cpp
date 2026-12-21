// 4DMINE | MIT example. Standard MFC dialog and resource controls.
#include <afxwin.h>
#include <afxcmn.h>
#include <cmath>
#include <initializer_list>
#include <MineUI.h>

#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

class Inspection : public CDialog {
    CFont font;
    bool inspected = false;
    CTreeCtrl stations;
    CListCtrl readings;
    CTabCtrl pages;
    CSliderCtrl cycle;
    CProgressCtrl progress;
    void updateCycle() {
        int value = cycle.GetPos();
        if (IsDlgButtonChecked(142)) value = 100 - value;
        progress.SetPos(value);
        CString label;
        label.Format(L"%d%%", value);
        SetDlgItemText(143, label);
    }
    LRESULT WindowProc(UINT msg, WPARAM w, LPARAM l) override {
        if (msg == WM_HSCROLL && ready && l && (HWND)l == cycle.GetSafeHwnd()) updateCycle();
        return CDialog::WindowProc(msg, w, l);
    }
    HTREEITEM station[2]{};
    bool ready = false;
    int treeChanges = 0, listChanges = 0, tabChanges = 0;

    void updateReadings() {
        bool second = stations.GetSelectedItem() == station[1];
        bool limits = pages.GetCurSel() == 1;
        readings.SetItemText(0, 1, limits ? L"12.00 +/- 0.05" : second ? L"12.01" : L"12.04");
        readings.SetItemText(1, 1, limits ? L"2.00 +/- 0.10" : second ? L"1.98" : L"2.03");
    }
    bool initControls() {
        if (!stations.SubclassDlgItem(131, this) || !readings.SubclassDlgItem(132, this) ||
            !pages.SubclassDlgItem(130, this) || !cycle.SubclassDlgItem(144, this) ||
            !progress.SubclassDlgItem(145, this)) return false;
        CheckRadioButton(141, 142, 141);
        cycle.SetRange(0, 100);
        progress.SetRange32(0, 100);
        cycle.SetPos(65);
        updateCycle();
        pages.InsertItem(0, L"Measurements");
        pages.InsertItem(1, L"Limits");
        auto root = stations.InsertItem(L"Inspection line");
        station[0] = stations.InsertItem(L"Station 01", root);
        station[1] = stations.InsertItem(L"Station 02", root);
        stations.Expand(root, TVE_EXPAND);
        stations.SelectItem(station[0]);
        CRect area;
        readings.GetClientRect(&area);
        readings.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
        readings.InsertColumn(0, L"Feature", LVCFMT_LEFT, area.Width()*2/5);
        readings.InsertColumn(1, L"Value (mm)", LVCFMT_RIGHT, area.Width()-area.Width()*2/5);
        readings.InsertItem(0, L"Diameter");
        readings.InsertItem(1, L"Depth");
        readings.SetItemState(0, LVIS_SELECTED, LVIS_SELECTED);
        ready = true;
        updateReadings();
        return true;
    }
    BOOL OnNotify(WPARAM w, LPARAM l, LRESULT* result) override {
        auto n = reinterpret_cast<NMHDR*>(l);
        if (ready && n) {
            if (w == 131 && n->code == TVN_SELCHANGED) { ++treeChanges; updateReadings(); }
            if (w == 130 && n->code == TCN_SELCHANGE) { ++tabChanges; updateReadings(); }
            if (w == 132 && n->code == LVN_ITEMCHANGED) ++listChanges;
        }
        return CDialog::OnNotify(w,l,result);
    }

    bool verifyCycle(CDC& dc, const MineThemeV1& p) {
        if (!IsDlgButtonChecked(142) || IsDlgButtonChecked(141) ||
            cycle.GetPos()!=66 || progress.GetPos()!=34) return false;
        COLORREF accent = RGB(p.accent >> 16, p.accent >> 8, p.accent);
        COLORREF surface = RGB(p.surface >> 16, p.surface >> 8, p.surface);
        CRect r;
        progress.GetClientRect(&r);
        progress.SendMessage(WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
        if (dc.GetPixel(r.Width()/5, 2)!=accent || dc.GetPixel(r.Width()/2, 2)!=surface) return false;
        progress.SetRange32(200, 600);
        progress.SetPos(200);
        progress.SendMessage(WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
        if (dc.GetPixel(1,2)!=surface) return false;
        progress.SetPos(400);
        progress.SendMessage(WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
        if (dc.GetPixel(r.Width()/4,2)!=accent || dc.GetPixel(3*r.Width()/4,2)!=surface) return false;
        progress.SetPos(600);
        for (int state : {PBST_PAUSED, PBST_ERROR, PBST_NORMAL}) {
            progress.SendMessage(PBM_SETSTATE, state);
            auto actual = progress.SendMessage(PBM_GETSTATE);
            if (actual!=state) return false;
            auto color = actual==PBST_ERROR ? p.error : actual==PBST_PAUSED ? p.warning : p.accent;
            progress.SendMessage(WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
            if (dc.GetPixel(r.right-2,2)!=RGB(color >> 16,color >> 8,color)) return false;
        }
        progress.SetRange32(0,100);
        updateCycle();
        cycle.GetThumbRect(&r);
        cycle.SendMessage(WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
        if (dc.GetPixel(r.CenterPoint())!=accent) return false;
        GetDlgItem(140)->GetClientRect(&r);
        SendDlgItemMessage(140, WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
        if (dc.GetPixel(0,r.Height()/2)!=RGB(p.border >> 16,p.border >> 8,p.border)) return false;
        GetDlgItem(142)->GetClientRect(&r);
        CRect unit(0,0,8,8);
        MapDialogRect(&unit);
        SendDlgItemMessage(142, WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
        return dc.GetPixel(1+unit.Height()/2,r.Height()/2)==accent;
    }
    bool attachGrid() {
        HWND grid=readings.GetSafeHwnd();
        return MineGridAttachV1(grid,0) && MineGridSetEditableV1(grid,1,1) &&
               MineGridSelectV1(grid,0,1,0,1);
    }
    bool verifyHighlight(bool wholeRow) {
        CClientDC screen(&readings);
        CDC dc;
        CBitmap bitmap;
        CRect client, item;
        MineThemeV1 p{};
        readings.GetClientRect(&client);
        if (!MineGetControlPaletteV1(readings.m_hWnd,&p) ||
            !readings.GetItemRect(0,&item,LVIR_BOUNDS) ||
            !dc.CreateCompatibleDC(&screen) ||
            !bitmap.CreateCompatibleBitmap(&screen,client.Width(),client.Height())) return false;
        auto old=dc.SelectObject(&bitmap);
        readings.SendMessage(WM_PRINTCLIENT,(WPARAM)dc.m_hDC,PRF_CLIENT);
        COLORREF accent=RGB(p.accent>>16,p.accent>>8,p.accent);
        int split=readings.GetColumnWidth(0), y=item.top+3;
        bool first=dc.GetPixel(split-10,y)==accent;
        bool second=dc.GetPixel(split+10,y)==accent;
        dc.SelectObject(old);
        return first==wholeRow && second;
    }
    bool verifyGrid() {
        HWND grid=readings.GetSafeHwnd();
        MineGridRangeV1 range{};
        if (MineGridAttachV1(m_hWnd,0) || MineGridAttachV1(grid,2) || !attachGrid() ||
            MineGridAttachV1(grid,0) || MineGridSelectV1(grid,0,1,2,1) ||
            MineGridSetEditableV1(grid,2,1)) return false;
        if (!verifyHighlight(false) || !MineGridSetRowModeV1(grid,1) ||
            !verifyHighlight(true) || !MineGridSetRowModeV1(grid,0)) return false;
        if (!MineGridPasteV1(grid,L"12.05\r\n2.01\r\n") ||
            readings.GetItemText(1,1)!=L"2.01" || MineGridPasteV1(grid,L"13\t14") ||
            MineGridPasteV1(grid,L"13\n14\n15") || readings.GetItemText(0,1)!=L"12.05")
            return false;
        if (!MineGridSelectV1(grid,1,1,0,1) ||
            !MineApplyDialogThemeV1(m_hWnd,initial) ||
            !MineGridGetSelectionV1(grid,&range) || range.anchorRow!=1 || range.row!=0 ||
            range.column!=1 || range.rowMode) return false;
        wchar_t text[128]={L'!'};
        auto units=MineGridExportV1(grid,nullptr,0);
        if (!units || units>=128 || MineGridExportV1(grid,text,units-1)!=units || text[0]!=L'!' ||
            MineGridExportV1(grid,text,units)!=units || wcscmp(text,L"12.05\r\n2.01") ||
            !MineGridSetRowModeV1(grid,1) || !MineGridExportV1(grid,text,128) ||
            wcscmp(text,L"Diameter\t12.05\r\nDepth\t2.01") ||
            MineGridPasteV1(grid,L"Change\t3") || !MineGridSetRowModeV1(grid,0)) return false;
        readings.SendMessage(WM_KEYDOWN,VK_LEFT);
        if (!MineGridGetSelectionV1(grid,&range) || range.column || MineGridBeginEditV1(grid) ||
            MineGridPasteV1(grid,L"Change") || readings.GetItemText(0,0)!=L"Diameter") return false;
        readings.SendMessage(WM_KEYDOWN,VK_RIGHT);
        readings.SendMessage(WM_KEYDOWN,VK_F2);
        HWND e=::FindWindowExW(grid,nullptr,L"Edit",nullptr);
        if (!e || !::SetWindowTextW(e,L"999")) return false;
        ::SendMessageW(e,WM_KEYDOWN,VK_ESCAPE,0);
        if (readings.GetItemText(0,1)!=L"12.05" || !MineGridBeginEditV1(grid)) return false;
        e=::FindWindowExW(grid,nullptr,L"Edit",nullptr);
        if (!e || !::SetWindowTextW(e,L"12.06")) return false;
        ::SendMessageW(e,WM_KEYDOWN,VK_RETURN,0);
        if (readings.GetItemText(0,1)!=L"12.06" || !MineGridSetEditableV1(grid,0,1) ||
            !MineGridSelectV1(grid,0,0,0,0) || MineGridPasteV1(grid,L"Bad\t7\nShort") ||
            readings.GetItemText(0,0)!=L"Diameter" ||
            !MineGridPasteV1(grid,L"\uCE21\uC815\t7\nB\t8") ||
            readings.GetItemText(0,0)!=L"\uCE21\uC815" || readings.GetItemText(1,1)!=L"8")
            return false;
        if (!MineGridBeginEditV1(grid) || !MineGridSetEditableV1(grid,0,0) ||
            ::FindWindowExW(grid,nullptr,L"Edit",nullptr)) return false;
        if (!MineGridSelectV1(grid,0,1,0,1) || !MineGridBeginEditV1(grid)) return false;
        e=::FindWindowExW(grid,nullptr,L"Edit",nullptr);
        if (!e || !::SetWindowTextW(e,L"9.8")) return false;
        readings.SetColumnWidth(1,readings.GetColumnWidth(1)-5);
        if (::IsWindow(e) || readings.GetItemText(0,1)!=L"9.8") return false;
        readings.SendMessage(WM_KEYDOWN,VK_NEXT);
        if (!MineGridGetSelectionV1(grid,&range) || range.row!=1) return false;
        readings.DeleteItem(1);
        if (MineGridGetSelectionV1(grid,&range) || !MineGridDetachV1(grid) ||
            MineGridDetachV1(grid) || readings.GetItemText(0,1)!=L"9.8") return false;
        return attachGrid(); // verify automatic cleanup on dialog destruction
    }
    bool verifyOverrides() {
        HWND dialog=GetSafeHwnd();
        HWND edit=GetDlgItem(113)->GetSafeHwnd();
        auto dpi=MineGetWindowDpiV1(dialog);
        if (!dpi || MineScaleDipV1(dialog,96)!=dpi || MineGetWindowDpiV1(nullptr) ||
            MineApplyControlThemeV1(dialog,0) || MineApplyControlThemeV1(edit,MineThemeCountV1()) ||
            MineSetControlFontV1(edit,font.GetSafeHandle())) return false;
        MineThemeV1 palette{}, actual{};
        if (!MineGetThemeV1(0,&palette)) return false;
        for (int id : {110,113,115,116,120,130,131,132,140,141,144,145}) {
            HWND child=GetDlgItem(id)->GetSafeHwnd();
            if (!MineApplyControlThemeV1(child,0) || !MineGetControlPaletteV1(child,&actual) ||
                actual.accent!=palette.accent || !MineDetachControlThemeV1(child) ||
                MineDetachControlThemeV1(child)) return false;
        }
        auto original=SendDlgItemMessage(113,WM_GETFONT);
        palette.surface=0x123456;
        if (!MineSetControlPaletteV1(edit,&palette) || !MineSetControlFontV1(edit,font.GetSafeHandle()) ||
            SendDlgItemMessage(113,WM_GETFONT)!=(LRESULT)font.GetSafeHandle() ||
            !MineSetControlPaletteV1(readings.m_hWnd,&palette)) return false;
        palette.surface=0xff123456;
        if (MineSetControlPaletteV1(edit,&palette) || !MineApplyDialogThemeV1(dialog,1) ||
            !MineGetControlPaletteV1(edit,&actual) || actual.surface!=0x123456 ||
            readings.GetBkColor()!=RGB(18,52,86)) return false;
        CClientDC dc(this);
        if (!SendMessage(WM_CTLCOLOREDIT,(WPARAM)dc.m_hDC,(LPARAM)edit) ||
            dc.GetBkColor()!=RGB(18,52,86) || !MineDetachDialogThemeV1(dialog) ||
            readings.GetBkColor()!=RGB(18,52,86) || !MineDetachControlThemeV1(readings.m_hWnd) ||
            readings.GetBkColor()!=RGB(33,44,55) || !MineDetachControlThemeV1(edit) ||
            SendDlgItemMessage(113,WM_GETFONT)!=original || MineGetControlPaletteV1(edit,&actual))
            return false;
        // Attach to a dynamically created control under an ordinary CWnd.
        CWnd host;
        CEdit dynamicEdit;
        if (!host.CreateEx(0,AfxRegisterWndClass(0),L"",WS_CHILD,CRect(0,0,80,30),this,500) ||
            !dynamicEdit.Create(WS_CHILD,CRect(0,0,80,30),&host,501) ||
            !MineApplyControlThemeV1(dynamicEdit.m_hWnd,0) ||
            !MineGetControlPaletteV1(dynamicEdit.m_hWnd,&actual)) return false;
        dynamicEdit.DestroyWindow();
        host.DestroyWindow();
        return MineApplyDialogThemeV1(dialog,initial)!=0;
    }
    bool verify() {
        if (!verifyOverrides()) return false;
        HWND h = GetSafeHwnd();
        if (MineApplyDialogThemeV1(nullptr, 0) || MineApplyDialogThemeV1(h, MineThemeCountV1()) ||
            MineApplyDialogThemeV1(GetDlgItem(113)->GetSafeHwnd(), 0)) return false;
        CClientDC screen(this);
        CDC dc;
        CBitmap bitmap;
        CRect client;
        GetClientRect(&client);
        if (!dc.CreateCompatibleDC(&screen) ||
            !bitmap.CreateCompatibleBitmap(&screen, client.Width(), client.Height())) return false;
        auto old = dc.SelectObject(&bitmap);
        bool ok = true;
        stations.SelectItem(station[1]);
        readings.SetItemState(1, LVIS_SELECTED, LVIS_SELECTED);
        pages.SetCurFocus(1);
        ok = treeChanges && listChanges && tabChanges && readings.GetItemText(0,1) == L"12.00 +/- 0.05";
        int width = readings.GetColumnWidth(0) - 10;
        readings.SetColumnWidth(0, width);
        int notifications = treeChanges + listChanges + tabChanges;
        SendDlgItemMessage(142, BM_CLICK);
        if (progress.GetPos()!=35) ok=false;
        cycle.SendMessage(WM_KEYDOWN,VK_RIGHT);
        cycle.SendMessage(WM_KEYUP,VK_RIGHT);
        for (uint32_t i = 0; i < MineThemeCountV1(); ++i) {
            SendDlgItemMessage(115, CB_SETCURSEL, i);
            SendMessage(WM_COMMAND, MAKEWPARAM(115, CBN_SELCHANGE), (LPARAM)GetDlgItem(115)->m_hWnd);
            MineThemeV1 p{};
            ok = ok && MineGetThemeV1(i, &p);
            ok = ok && verifyCycle(dc,p);
            COLORREF bg = RGB(p.surface >> 16, p.surface >> 8, p.surface);
            COLORREF ink = RGB(p.text >> 16, p.text >> 8, p.text);
            ok = ok && stations.GetBkColor() == bg && stations.GetTextColor() == ink &&
                 readings.GetBkColor() == bg && readings.GetTextBkColor() == bg &&
                 readings.GetTextColor() == ink && stations.GetSelectedItem() == station[1] &&
                 readings.GetNextItem(-1, LVNI_SELECTED) == 1 && pages.GetCurSel() == 1 &&
                 readings.GetColumnWidth(0) == width && treeChanges + listChanges + tabChanges == notifications;
            CRect selected;
            pages.GetItemRect(1, &selected);
            pages.SendMessage(WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
            ok = ok && dc.GetPixel(selected.CenterPoint().x, selected.bottom-1) ==
                 RGB(p.accent >> 16, p.accent >> 8, p.accent);
            SendMessage(WM_ERASEBKGND, (WPARAM)dc.m_hDC);
            ok = ok && dc.GetPixel(0,0) == RGB(p.window >> 16, p.window >> 8, p.window);
            SendMessage(WM_CTLCOLOREDIT, (WPARAM)dc.m_hDC, (LPARAM)GetDlgItem(113)->m_hWnd);
            ok = ok && dc.GetBkColor() == RGB(p.surface >> 16, p.surface >> 8, p.surface);
            for (int id : {115, 116, 120}) {
                dc.SetPixel(2,2,RGB(1,2,3));
                SendDlgItemMessage(id, WM_PRINTCLIENT, (WPARAM)dc.m_hDC, PRF_CLIENT);
                ok = ok && dc.GetPixel(2,2) != RGB(1,2,3);
            }
        }
        dc.SelectObject(old);
        SendDlgItemMessage(120, BM_CLICK);
        CString result;
        GetDlgItemText(111, result);
        if (result != L"PASS") return false;
        SendDlgItemMessage(116, BM_CLICK);
        SendDlgItemMessage(120, BM_CLICK);
        GetDlgItemText(111, result);
        return ok && inspected && result == L"FAIL" && IsDlgButtonChecked(116) &&
               MineDetachDialogThemeV1(h) && !MineDetachDialogThemeV1(h) &&
               stations.GetBkColor() == RGB(23,41,62) && stations.GetTextColor() == RGB(41,62,23) &&
               readings.GetBkColor() == RGB(33,44,55) && readings.GetTextBkColor() == RGB(11,22,33) &&
               readings.GetTextColor() == RGB(77,88,99) &&
               IsDlgButtonChecked(142) && progress.GetPos()==34 && cycle.GetPos()==66 &&
               MineApplyDialogThemeV1(h, 0) && IsDlgButtonChecked(116);
    }

    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        if (!initControls()) { EndDialog(-1); return TRUE; }
        if (test) {
            stations.SetBkColor(RGB(23,41,62));
            stations.SetTextColor(RGB(41,62,23));
            readings.SetBkColor(RGB(33,44,55));
            readings.SetTextBkColor(RGB(11,22,33));
            readings.SetTextColor(RGB(77,88,99));
        }
        for (uint32_t i = 0; i < MineThemeCountV1(); ++i) {
            MineThemeV1 p{};
            if (!MineGetThemeV1(i, &p)) { EndDialog(-1); return TRUE; }
            SendDlgItemMessage(115, CB_ADDSTRING, 0, (LPARAM)p.name);
        }
        SendDlgItemMessage(115, CB_SETCURSEL, initial);
        SetDlgItemText(113, L"12.04");
        font.CreatePointFont(160, L"Segoe UI");
        GetDlgItem(111)->SetFont(&font);
        if (!MineApplyDialogThemeV1(GetSafeHwnd(), initial)) { EndDialog(-1); return TRUE; }
        if (test) EndDialog(SendDlgItemMessage(115,CB_GETCURSEL)==initial && verify() && verifyGrid() ? IDOK : -1);
        else if (!attachGrid()) EndDialog(-1);
        return TRUE;
    }
    void OnOK() override {
        CString value;
        GetDlgItemText(113, value);
        value.Trim();
        wchar_t* end = nullptr;
        double mm = wcstod(value, &end);
        const double tolerance = IsDlgButtonChecked(116) ? 0.02 : 0.05;
        bool valid = !value.IsEmpty() && !*end && std::isfinite(mm);
        SetDlgItemText(111, !valid ? L"Enter a number" :
                       std::abs(mm - 12.0) <= tolerance + 1e-10 ? L"PASS" : L"FAIL");
        // Use a per-control palette to keep the result legible in every theme.
        HWND label=GetDlgItem(111)->GetSafeHwnd();
        MineThemeV1 colors{};
        MineDetachControlThemeV1(label);
        if (MineGetControlPaletteV1(label,&colors)) {
            colors.text=!valid?colors.warning:
                std::abs(mm-12.0)<=tolerance+1e-10?colors.success:colors.error;
            MineSetControlPaletteV1(label,&colors);
        }
        inspected = true;
    }
    BOOL OnCommand(WPARAM w, LPARAM l) override {
        if ((LOWORD(w)==141 || LOWORD(w)==142) && HIWORD(w)==BN_CLICKED) {
            updateCycle();
            return TRUE;
        }
        if (LOWORD(w)==146 && HIWORD(w)==BN_CLICKED) {
            MineGridSetRowModeV1(readings.m_hWnd,IsDlgButtonChecked(146)==BST_CHECKED);
            return TRUE;
        }
        if (LOWORD(w) == 115 && HIWORD(w) == CBN_SELCHANGE) {
            MineDetachControlThemeV1(GetDlgItem(111)->GetSafeHwnd());
            auto index = SendDlgItemMessage(115, CB_GETCURSEL);
            if (!MineApplyDialogThemeV1(GetSafeHwnd(), (uint32_t)index)) EndDialog(-1);
            return TRUE;
        }
        if (LOWORD(w) == 120 && HIWORD(w) == BN_CLICKED) { OnOK(); return TRUE; }
        return CDialog::OnCommand(w, l);
    }
public:
    bool test;
    const uint32_t initial;
    Inspection(bool testing,uint32_t theme) : CDialog(101), test(testing), initial(theme) {}
};

class InspectionApp : public CWinApp {
    int code = 1;
    BOOL InitInstance() override {
        CWinApp::InitInstance();
        INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_TREEVIEW_CLASSES | ICC_LISTVIEW_CLASSES |
                                     ICC_TAB_CLASSES | ICC_PROGRESS_CLASS | ICC_BAR_CLASSES};
        if (!InitCommonControlsEx(&controls)) return FALSE;
        CString args=CString(m_lpCmdLine).Trim();
        uint32_t theme=0;
        if (args.Left(8)==L"--theme=") {
            if (args.GetLength()<9 || args[8]<L'1' || args[8]>L'9' ||
                (args.GetLength()>9 && args[9]!=L' ')) return FALSE;
            theme=uint32_t(args[8]-L'1');
            args=args.Mid(9).Trim();
        }
        Inspection dialog(args==L"--test",theme);
        m_pMainWnd = &dialog;
        auto result = dialog.DoModal();
        m_pMainWnd = nullptr;
        code = (result == IDOK || (!dialog.test && result == IDCANCEL)) ? 0 : 1;
        return FALSE;
    }
    int ExitInstance() override { CWinApp::ExitInstance(); return code; }
} app;
