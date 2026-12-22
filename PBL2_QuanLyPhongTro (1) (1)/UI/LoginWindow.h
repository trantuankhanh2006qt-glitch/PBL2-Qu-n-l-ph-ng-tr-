#ifndef LOGIN_WINDOW_H
#define LOGIN_WINDOW_H
#include <windows.h>
#include "MainWindow.h"

class LoginWindow {
  private:
    HINSTANCE hChuongTrinh;
    HWND hCuaSo, hMaNguoiDung, hMatKhau;
    HFONT hFont;
    DataStore duLieu;
    PersonBLL nguoiBLL;
    MainWindow cuaSoChinh;
    bool taoCuaSo();
    bool taoDieuKhien();
    bool datThuMuc();
    void xuLyDangNhap();
    static LRESULT CALLBACK xuLySuKien(HWND hWnd, UINT thongDiep, WPARAM wParam, LPARAM lParam);

  public:
    LoginWindow(HINSTANCE hChuongTrinh);
    int chay(int cachHienThi);
};
#endif
