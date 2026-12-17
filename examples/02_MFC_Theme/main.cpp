// 4DMINE | MIT example. Consumer code only.
#include <afxwin.h>
#include <MineUI.h>

static COLORREF color(uint32_t c) { return RGB(c >> 16, c >> 8, c); }

class Inspection : public CDialog {
    MineThemeV1 palette{};
    uint32_t theme = 0;
    bool fail = false;
    CBrush background;
    CFont valueFont;

    bool apply(uint32_t index) {
        MineThemeV1 next{};
        if (!MineGetThemeV1(index, &next)) return false;
        theme = index;
        palette = next;
        background.DeleteObject();
        if (!background.CreateSolidBrush(color(palette.window))) return false;
        SetDlgItemText(113, palette.name);
        RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_ERASE);
        return true;
    }
    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        if (!apply(0)) { EndDialog(-1); return TRUE; }
        valueFont.CreatePointFont(180, L"Segoe UI");
        GetDlgItem(111)->SetFont(&valueFont);
        SetDlgItemText(111, L"12.02 mm     PASS");
        if (test) {
            SendDlgItemMessage(120, BM_CLICK);
            for (uint32_t i = 1; i < MineThemeCountV1(); ++i) {
                SendDlgItemMessage(121, BM_CLICK);
                if (theme != i) { EndDialog(-1); return TRUE; }
            }
            EndDialog(fail && theme == 8 ? IDOK : -1);
        }
        return TRUE;
    }
    BOOL OnCommand(WPARAM w, LPARAM l) override {
        if (LOWORD(w) == 120) {
            fail = !fail;
            SetDlgItemText(111, fail ? L"12.08 mm     FAIL" : L"12.02 mm     PASS");
            return TRUE;
        }
        if (LOWORD(w) == 121) {
            if (!apply((theme + 1) % MineThemeCountV1())) EndDialog(-1);
            return TRUE;
        }
        return CDialog::OnCommand(w, l);
    }
    afx_msg HBRUSH OnCtlColor(CDC* dc, CWnd* wnd, UINT kind) {
        if (kind != CTLCOLOR_DLG && kind != CTLCOLOR_STATIC)
            return CDialog::OnCtlColor(dc, wnd, kind);
        const int id = wnd->GetDlgCtrlID();
        auto ink = id == 111 ? (fail ? palette.error : palette.success)
                            : id == 112 ? palette.secondary : palette.text;
        dc->SetTextColor(color(ink));
        dc->SetBkColor(color(palette.window));
        return (HBRUSH)background.GetSafeHandle();
    }
    afx_msg void OnDrawItem(int id, LPDRAWITEMSTRUCT item) {
        MineButtonV1 b{};
        uint32_t flags = id == 120 ? MINE_PRIMARY : 0;
        if (item->itemState & ODS_SELECTED) flags |= MINE_PRESSED;
        if (item->itemState & ODS_DISABLED) flags |= MINE_DISABLED;
        if (item->itemState & ODS_FOCUS) flags |= MINE_FOCUS;
        if (!MineGetButtonV1(theme, flags, &b)) return;
        CDC* dc = CDC::FromHandle(item->hDC);
        int saved = dc->SaveDC();
        CRect area(item->rcItem);
        dc->FillSolidRect(area, color(b.fill));
        dc->Draw3dRect(area, color(b.border), color(b.border));
        dc->SetBkMode(TRANSPARENT);
        dc->SetTextColor(color(b.ink));
        CString label;
        GetDlgItemText(id, label);
        dc->DrawText(label, area, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
        if (flags & MINE_FOCUS) { area.DeflateRect(4, 4); dc->DrawFocusRect(area); }
        dc->RestoreDC(saved);
    }
    DECLARE_MESSAGE_MAP()
public:
    bool test;
    explicit Inspection(bool testing) : CDialog(101), test(testing) {}
};

BEGIN_MESSAGE_MAP(Inspection, CDialog)
    ON_WM_CTLCOLOR()
    ON_WM_DRAWITEM()
END_MESSAGE_MAP()

class InspectionApp : public CWinApp {
    int code = 1;
    BOOL InitInstance() override {
        CWinApp::InitInstance();
        Inspection dialog(CString(m_lpCmdLine).Trim() == L"--test");
        m_pMainWnd = &dialog;
        auto result = dialog.DoModal();
        m_pMainWnd = nullptr;
        code = (result == IDOK || (!dialog.test && result == IDCANCEL)) ? 0 : 1;
        return FALSE;
    }
    int ExitInstance() override { CWinApp::ExitInstance(); return code; }
} app;
