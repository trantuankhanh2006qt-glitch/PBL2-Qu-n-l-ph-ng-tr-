#include "WindowTools.h"
#include <commdlg.h>
std::string WindowTools::read(HWND edit) {
    char text[161] = {};
    GetWindowTextA(edit, text, 161);
    return text;
}
bool WindowTools::confirm(HWND parent, const std::string &text) {
    return MessageBoxA(parent, text.c_str(), "Xac nhan", MB_YESNO | MB_ICONQUESTION) == IDYES;
}
void WindowTools::result(HWND parent, bool ok, const std::string &text) {
    MessageBoxA(parent, text.c_str(), ok ? "Thanh cong" : "Khong thuc hien duoc",
                MB_OK | (ok ? MB_ICONINFORMATION : MB_ICONWARNING));
}
std::string WindowTools::chooseFile(HWND parent, bool save, const char *suggested) {
    char path[32768] = {};
    int i = 0;
    while (suggested[i] && i < 32766) {
        path[i] = suggested[i];
        i++;
    }
    OPENFILENAMEA f = {};
    f.lStructSize = sizeof(f);
    f.hwndOwner = parent;
    f.lpstrFile = path;
    f.nMaxFile = 32768;
    f.lpstrFilter = "Text files (*.txt)\0*.txt\0All files\0*.*\0";
    f.lpstrDefExt = "txt";
    f.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR |
              (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    f.lpstrTitle = save ? "Chon noi luu TXT" : "Chon rooms.txt trong bo du lieu can nhap";
    BOOL ok = save ? GetSaveFileNameA(&f) : GetOpenFileNameA(&f);
    return ok ? path : "";
}
std::string WindowTools::folderOf(const std::string &path) {
    std::string::size_type p = path.find_last_of("\\/");
    return p == std::string::npos ? "" : path.substr(0, p);
}
bool WindowTools::sameFolder(const std::string &a, const std::string &b) {
    char x[32768] = {}, y[32768] = {};
    if (!GetFullPathNameA(a.c_str(), 32768, x, 0) || !GetFullPathNameA(b.c_str(), 32768, y, 0))
        return false;
    return lstrcmpiA(x, y) == 0;
}
