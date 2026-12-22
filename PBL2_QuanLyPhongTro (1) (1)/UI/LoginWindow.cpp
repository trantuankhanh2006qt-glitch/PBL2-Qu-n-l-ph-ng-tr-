#include "LoginWindow.h"
#include "FormWindow.h"
#include "WindowTools.h"

const char TEN_LOP_LOGIN[] = "RentLoginWindow";
const int ID_DANGNHAP = 101;

LoginWindow::LoginWindow(HINSTANCE hChuongTrinh)
    : hChuongTrinh(hChuongTrinh), hCuaSo(0), hMaNguoiDung(0), hMatKhau(0), hFont(0), duLieu("Data"),
      nguoiBLL(duLieu), cuaSoChinh(hChuongTrinh, duLieu) {}

bool LoginWindow::datThuMuc() {
    // Chi dat thu muc chay canh exe; viec doc/ghi du lieu van nam o DAL.
    wchar_t duongDan[32768] = {};
    DWORD doDai = GetModuleFileNameW(0, duongDan, 32768);
    if (doDai == 0 || doDai >= 32768)
        return false;
    for (int i = static_cast<int>(doDai) - 1; i >= 0; i--) {
        if (duongDan[i] == L'\\') {
            duongDan[i] = 0;
            return SetCurrentDirectoryW(duongDan) != 0;
        }
    }
    return false;
}
bool LoginWindow::taoCuaSo() {
    WNDCLASSA lop = {};
    lop.lpfnWndProc = xuLySuKien;
    lop.hInstance = hChuongTrinh;
    lop.hCursor = LoadCursor(0, IDC_ARROW);
    lop.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    lop.lpszClassName = TEN_LOP_LOGIN;
    if (!RegisterClassA(&lop) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    DWORD kieu = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT r = {0, 0, 480, 275};
    if (!AdjustWindowRectEx(&r, kieu, FALSE, 0))
        return false;
    int rong = r.right - r.left, cao = r.bottom - r.top;
    HWND hMoi =
        CreateWindowExA(0, TEN_LOP_LOGIN, "PBL2 - Quan Ly Phong Tro - Dang Nhap", kieu,
                        (GetSystemMetrics(SM_CXSCREEN) - rong) / 2,
                        (GetSystemMetrics(SM_CYSCREEN) - cao) / 2, rong, cao, 0, 0, hChuongTrinh, this);
    return hMoi != 0;
}
bool LoginWindow::taoDieuKhien() {
    hFont =
        CreateFontA(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                    CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");
    if (!hFont)
        return false;
    HWND dieuKhien[6] = {};
    dieuKhien[0] =
        CreateWindowExA(0, "STATIC", "DANG NHAP HE THONG QUAN LY PHONG TRO",
                        WS_CHILD | WS_VISIBLE | SS_CENTER, 24, 24, 432, 26, hCuaSo, 0, hChuongTrinh, 0);
    dieuKhien[1] = CreateWindowExA(0, "STATIC", "Ma nguoi dung:", WS_CHILD | WS_VISIBLE, 28, 83, 125, 24,
                                   hCuaSo, 0, hChuongTrinh, 0);
    dieuKhien[2] = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                                   WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 165, 76, 280, 30,
                                   hCuaSo, reinterpret_cast<HMENU>(102), hChuongTrinh, 0);
    dieuKhien[3] = CreateWindowExA(0, "STATIC", "Mat khau:", WS_CHILD | WS_VISIBLE, 28, 132, 125, 24,
                                   hCuaSo, 0, hChuongTrinh, 0);
    dieuKhien[4] = CreateWindowExA(
        WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | ES_PASSWORD,
        165, 125, 280, 30, hCuaSo, reinterpret_cast<HMENU>(103), hChuongTrinh, 0);
    dieuKhien[5] = CreateWindowExA(0, "BUTTON", "Dang nhap",
                                   WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 165, 190, 150,
                                   38, hCuaSo, reinterpret_cast<HMENU>(ID_DANGNHAP), hChuongTrinh, 0);
    for (int i = 0; i < 6; i++) {
        if (!dieuKhien[i])
            return false;
        SendMessageA(dieuKhien[i], WM_SETFONT, reinterpret_cast<WPARAM>(hFont), TRUE);
    }
    hMaNguoiDung = dieuKhien[2];
    hMatKhau = dieuKhien[4];
    SendMessageA(hMaNguoiDung, EM_LIMITTEXT, 20, 0);
    SendMessageA(hMatKhau, EM_LIMITTEXT, 100, 0);
    return true;
}
void LoginWindow::xuLyDangNhap() {
    char ma[21] = {}, matKhau[101] = {};
    GetWindowTextA(hMaNguoiDung, ma, 21);
    GetWindowTextA(hMatKhau, matKhau, 101);
    std::string ketQua;
    const Person *nguoi = nguoiBLL.login(ma, matKhau, ketQua);
    if (!nguoi) {
        MessageBoxA(hCuaSo, ketQua.c_str(), "Dang nhap that bai", MB_OK | MB_ICONWARNING);
        SetWindowTextA(hMatKhau, "");
        SetFocus(hMatKhau);
        return;
    }
    if (!cuaSoChinh.mo(nguoi->getMa(), nguoi->getRole(), hCuaSo)) {
        MessageBoxA(hCuaSo, "Khong the mo cua so chinh.", "Loi", MB_OK | MB_ICONERROR);
        return;
    }
    SetWindowTextA(hMatKhau, "");
    ShowWindow(hCuaSo, SW_HIDE);
}
int LoginWindow::chay(int cachHienThi) {
    std::string loi;
    if (!datThuMuc()) {
        MessageBoxA(0, "Khong xac dinh duoc thu muc chay chuong trinh.", "Loi", MB_OK | MB_ICONERROR);
        return 1;
    }
    duLieu.setToday(MainWindow::ngayHienTai());
    bool loaded = duLieu.load(loi);
    if (!loaded && duLieu.canInitialize() &&
        WindowTools::confirm(0,
                             "Chua co bo TXT. Khoi tao chu tro dau tien? (Thu muc Data can ton tai)")) {
        const char *names[8] = {"Ma chu tro",
                                "Ho ten",
                                "So dien thoai",
                                "Ngay sinh YYYY-MM-DD",
                                "Gioi tinh Nam/Nu/Khac",
                                "CCCD 12 so",
                                "Dia chi",
                                "Mat khau (6-100 ky tu)"};
        std::string fields[8] = {"CT01", "", "", "", "Nam", "", "", ""};
        FormWindow form(0, hChuongTrinh, "Khoi tao chu tro va 5 file TXT", names, fields, 8);
        form.mask(7);
        while (form.run()) {
            loaded = duLieu.initialize(fields, loi);
            WindowTools::result(0, loaded, loi);
            if (loaded)
                break;
        }
    }
    if (!loaded && !duLieu.canInitialize() &&
        WindowTools::confirm(0, loi + "\r\nPhuc hoi bo .bak gan nhat?"))
        loaded = duLieu.recoverOnStartup(loi);
    if (!loaded) {
        WindowTools::result(
            0, false,
            loi + "\r\nKiem tra thu muc Data canh exe. Khong tu tao rong de len du lieu dang co.");
        return 1;
    }
    if (!loi.empty())
        MessageBoxA(0, loi.c_str(), "Thong tin du lieu", MB_OK | MB_ICONINFORMATION);
    if (!taoCuaSo()) {
        MessageBoxA(0, "Khong tao duoc cua so dang nhap.", "Loi", MB_OK | MB_ICONERROR);
        return 1;
    }
    ShowWindow(hCuaSo, cachHienThi);
    UpdateWindow(hCuaSo);
    SetFocus(hMaNguoiDung);
    MSG thongDiep = {};
    int ketQua;
    while ((ketQua = GetMessageA(&thongDiep, 0, 0, 0)) > 0) {
        bool dangDangNhap = IsWindowVisible(hCuaSo) != 0;
        HWND hDich = dangDangNhap ? hCuaSo : cuaSoChinh.getHandle();
        if (dangDangNhap && thongDiep.message == WM_KEYDOWN && thongDiep.wParam == VK_RETURN)
            xuLyDangNhap();
        else if (dangDangNhap && thongDiep.message == WM_KEYDOWN && thongDiep.wParam == VK_ESCAPE)
            DestroyWindow(hCuaSo);
        else if (!IsDialogMessageA(hDich, &thongDiep)) {
            TranslateMessage(&thongDiep);
            DispatchMessageA(&thongDiep);
        }
    }
    if (ketQua == -1) {
        DestroyWindow(cuaSoChinh.getHandle());
        DestroyWindow(hCuaSo);
        return 1;
    }
    return static_cast<int>(thongDiep.wParam);
}
LRESULT CALLBACK LoginWindow::xuLySuKien(HWND hWnd, UINT thongDiep, WPARAM wParam, LPARAM lParam) {
    LoginWindow *cuaSo = reinterpret_cast<LoginWindow *>(GetWindowLongPtrA(hWnd, GWLP_USERDATA));
    if (thongDiep == WM_NCCREATE) {
        CREATESTRUCTA *thongTin = reinterpret_cast<CREATESTRUCTA *>(lParam);
        cuaSo = static_cast<LoginWindow *>(thongTin->lpCreateParams);
        cuaSo->hCuaSo = hWnd;
        SetWindowLongPtrA(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cuaSo));
    }
    if (!cuaSo)
        return DefWindowProcA(hWnd, thongDiep, wParam, lParam);
    switch (thongDiep) {
    case WM_CREATE:
        return cuaSo->taoDieuKhien() ? 0 : -1;
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_DANGNHAP && HIWORD(wParam) == BN_CLICKED)
            cuaSo->xuLyDangNhap();
        return 0;
    case WM_APP + 1:
        SetWindowTextA(cuaSo->hMatKhau, "");
        SetFocus(cuaSo->hMaNguoiDung);
        return 0;
    case WM_CLOSE:
        DestroyWindow(hWnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    case WM_NCDESTROY:
        if (cuaSo->hFont) {
            DeleteObject(cuaSo->hFont);
            cuaSo->hFont = 0;
        }
        cuaSo->hCuaSo = 0;
        SetWindowLongPtrA(hWnd, GWLP_USERDATA, 0);
        break;
    }
    return DefWindowProcA(hWnd, thongDiep, wParam, lParam);
}
