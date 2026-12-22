#include <windows.h>
#include <commctrl.h>
#include "UI/LoginWindow.h"

int WINAPI WinMain(HINSTANCE hChuongTrinh, HINSTANCE, LPSTR, int cachHienThi) {
    InitCommonControls();
    LoginWindow cuaSoDangNhap(hChuongTrinh);
    return cuaSoDangNhap.chay(cachHienThi);
}
