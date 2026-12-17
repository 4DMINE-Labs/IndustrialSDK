// 4DMINE | MIT example. Standard MFC dialog and resource controls.
#include <afxwin.h>
#include <cmath>
#include <initializer_list>
#include <MineUI.h>

class Inspection : public CDialog {
    CFont font;
    bool inspected = false;

    bool verify() {
        HWND h = GetSafeHwnd();
        if (MineApplyDialogThemeV1(nullptr, 0) || MineApplyDialogThemeV1(h, MineThemeCountV1()) ||
            MineApplyDialogThemeV1(GetDlgItem(113)->GetSafeHwnd(), 0)) return false;
        CClientDC screen(this);
        CDC dc;
        CBitmap bitmap;
        if (!dc.CreateCompatibleDC(&screen) || !bitmap.CreateCompatibleBitmap(&screen, 640, 480)) return false;
        auto old = dc.SelectObject(&bitmap);
        bool ok = true;
        for (uint32_t i = 0; i < MineThemeCountV1(); ++i) {
            SendDlgItemMessage(115, CB_SETCURSEL, i);
            SendMessage(WM_COMMAND, MAKEWPARAM(115, CBN_SELCHANGE), (LPARAM)GetDlgItem(115)->m_hWnd);
            MineThemeV1 p{};
            ok = ok && MineGetThemeV1(i, &p);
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
               MineApplyDialogThemeV1(h, 0) && IsDlgButtonChecked(116);
    }

    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        for (uint32_t i = 0; i < MineThemeCountV1(); ++i) {
            MineThemeV1 p{};
            if (!MineGetThemeV1(i, &p)) { EndDialog(-1); return TRUE; }
            SendDlgItemMessage(115, CB_ADDSTRING, 0, (LPARAM)p.name);
        }
        SendDlgItemMessage(115, CB_SETCURSEL, 0);
        SetDlgItemText(113, L"12.04");
        font.CreatePointFont(160, L"Segoe UI");
        GetDlgItem(111)->SetFont(&font);
        if (!MineApplyDialogThemeV1(GetSafeHwnd(), 0)) { EndDialog(-1); return TRUE; }
        if (test) EndDialog(verify() ? IDOK : -1);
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
        inspected = true;
    }
    BOOL OnCommand(WPARAM w, LPARAM l) override {
        if (LOWORD(w) == 115 && HIWORD(w) == CBN_SELCHANGE) {
            auto index = SendDlgItemMessage(115, CB_GETCURSEL);
            if (!MineApplyDialogThemeV1(GetSafeHwnd(), (uint32_t)index)) EndDialog(-1);
            return TRUE;
        }
        if (LOWORD(w) == 120 && HIWORD(w) == BN_CLICKED) { OnOK(); return TRUE; }
        return CDialog::OnCommand(w, l);
    }
public:
    bool test;
    explicit Inspection(bool testing) : CDialog(101), test(testing) {}
};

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
