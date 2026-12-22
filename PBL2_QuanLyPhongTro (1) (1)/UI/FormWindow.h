#ifndef FORM_WINDOW_H
#define FORM_WINDOW_H
#include <windows.h>
#include <string>
// Form nhieu trang, moi trang toi da 6 o; chi nhan/tra chuoi cho UI goi BLL.
class FormWindow {
  private:
    HWND parent, window, labels[6], edits[6], prev, next, save, cancel;
    HINSTANCE instance;
    HFONT font;
    std::string title, names[24], values[24];
    std::string *destination;
    bool locks[24], secrets[24], accepted;
    int count, page;
    void remember();
    void render();
    bool controls();
    static LRESULT CALLBACK proc(HWND, UINT, WPARAM, LPARAM);

  public:
    FormWindow(HWND owner, HINSTANCE app, const char *title, const char *labels[], std::string values[],
               int count);
    void lock(int index);
    void mask(int index);
    bool run();
};
#endif
