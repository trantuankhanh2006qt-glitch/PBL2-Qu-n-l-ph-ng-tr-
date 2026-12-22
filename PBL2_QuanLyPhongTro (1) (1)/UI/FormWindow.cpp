#include "FormWindow.h"
FormWindow::FormWindow(HWND owner, HINSTANCE app, const char *caption, const char *labels[],
                       std::string data[], int size)
    : parent(owner), window(0), prev(0), next(0), save(0), cancel(0), instance(app), font(0),
      title(caption), destination(data), accepted(false), count(size), page(0) {
    for (int i = 0; i < 24; i++) {
        locks[i] = false;
        secrets[i] = false;
        if (i < count) {
            names[i] = labels[i];
            values[i] = data[i];
        }
    }
    for (int i = 0; i < 6; i++) {
        this->labels[i] = 0;
        edits[i] = 0;
    }
}
void FormWindow::lock(int index) {
    if (index >= 0 && index < count)
        locks[index] = true;
}
void FormWindow::mask(int index) {
    if (index >= 0 && index < count)
        secrets[index] = true;
}
bool FormWindow::controls() {
    font = CreateFontA(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    if (!font)
        return false;
    for (int i = 0; i < 6; i++) {
        int x = 20 + (i % 3) * 230, y = 24 + (i / 3) * 90;
        labels[i] = CreateWindowExA(0, "STATIC", "", WS_CHILD, x, y, 215, 24, window, 0, instance, 0);
        edits[i] = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
                                   x, y + 28, 215, 30, window,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(200 + i)), instance, 0);
        if (!labels[i] || !edits[i])
            return false;
        SendMessageA(labels[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        SendMessageA(edits[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        SendMessageA(edits[i], EM_LIMITTEXT, 160, 0);
    }
    prev = CreateWindowExA(0, "BUTTON", "< Truoc", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 20, 218, 110, 34,
                           window, reinterpret_cast<HMENU>(301), instance, 0);
    next = CreateWindowExA(0, "BUTTON", "Tiep >", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 140, 218, 110, 34,
                           window, reinterpret_cast<HMENU>(302), instance, 0);
    save = CreateWindowExA(0, "BUTTON", "Luu / Tiep tuc",
                           WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_DEFPUSHBUTTON, 430, 218, 140, 34,
                           window, reinterpret_cast<HMENU>(303), instance, 0);
    cancel = CreateWindowExA(0, "BUTTON", "Huy", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 580, 218, 110, 34,
                             window, reinterpret_cast<HMENU>(304), instance, 0);
    HWND buttons[4] = {prev, next, save, cancel};
    for (int i = 0; i < 4; i++) {
        if (!buttons[i])
            return false;
        SendMessageA(buttons[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    }
    render();
    return true;
}
void FormWindow::remember() {
    for (int i = 0; i < 6; i++) {
        int j = page * 6 + i;
        if (j < count) {
            char text[161] = {};
            GetWindowTextA(edits[i], text, 161);
            values[j] = text;
        }
    }
}
void FormWindow::render() {
    for (int i = 0; i < 6; i++) {
        int j = page * 6 + i;
        bool visible = j < count;
        ShowWindow(labels[i], visible ? SW_SHOW : SW_HIDE);
        ShowWindow(edits[i], visible ? SW_SHOW : SW_HIDE);
        if (visible) {
            SetWindowTextA(labels[i], names[j].c_str());
            SetWindowTextA(edits[i], values[j].c_str());
            SendMessageA(edits[i], EM_SETREADONLY, locks[j], 0);
            SendMessageA(edits[i], EM_SETPASSWORDCHAR, secrets[j] ? '*' : 0, 0);
            InvalidateRect(edits[i], 0, TRUE);
        }
    }
    EnableWindow(prev, page > 0);
    EnableWindow(next, (page + 1) * 6 < count);
    std::string caption =
        title + " - Trang " + std::to_string(page + 1) + "/" + std::to_string((count + 5) / 6);
    SetWindowTextA(window, caption.c_str());
    SetFocus(edits[0]);
}
bool FormWindow::run() {
    accepted = false;
    page = 0;
    WNDCLASSA cls = {};
    cls.lpfnWndProc = proc;
    cls.hInstance = instance;
    cls.hCursor = LoadCursor(0, IDC_ARROW);
    cls.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    cls.lpszClassName = "RentFormWindow";
    if (!RegisterClassA(&cls) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    RECT r = {0, 0, 710, 275};
    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU;
    AdjustWindowRect(&r, style, FALSE);
    RECT owner = {};
    GetWindowRect(parent, &owner);
    int x = parent ? owner.left + 40 : 100, y = parent ? owner.top + 80 : 100;
    HWND created = CreateWindowExA(WS_EX_DLGMODALFRAME, "RentFormWindow", title.c_str(), style, x, y,
                                   r.right - r.left, r.bottom - r.top, parent, 0, instance, this);
    if (!created) {
        MessageBoxA(parent, "Khong tao duoc form.", "Loi", MB_OK | MB_ICONERROR);
        return false;
    }
    EnableWindow(parent, FALSE);
    ShowWindow(window, SW_SHOW);
    SetFocus(edits[0]);
    MSG msg = {};
    int code = 1;
    bool quit = false;
    while (IsWindow(window) && (code = GetMessageA(&msg, 0, 0, 0)) > 0) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)
            SendMessageA(window, WM_CLOSE, 0, 0);
        else if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN)
            SendMessageA(window, WM_COMMAND, page + 1 < (count + 5) / 6 ? 302 : 303, 0);
        else if (!IsDialogMessageA(window, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
    }
    if (code == 0)
        quit = true;
    if (IsWindow(window))
        DestroyWindow(window);
    EnableWindow(parent, TRUE);
    if (IsWindow(parent)) {
        SetForegroundWindow(parent);
        SetFocus(parent);
    }
    if (quit)
        PostQuitMessage(static_cast<int>(msg.wParam));
    if (accepted)
        for (int i = 0; i < count; i++)
            destination[i] = values[i];
    return accepted;
}
LRESULT CALLBACK FormWindow::proc(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    FormWindow *f = reinterpret_cast<FormWindow *>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        CREATESTRUCTA *info = reinterpret_cast<CREATESTRUCTA *>(l);
        f = static_cast<FormWindow *>(info->lpCreateParams);
        f->window = hwnd;
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(f));
    }
    if (!f)
        return DefWindowProcA(hwnd, message, w, l);
    switch (message) {
    case WM_CREATE:
        if (!f->controls())
            return -1;
        return 0;
    case WM_COMMAND:
        if (LOWORD(w) == 301 || LOWORD(w) == 302) {
            f->remember();
            f->page += LOWORD(w) == 301 ? -1 : 1;
            f->render();
            return 0;
        }
        if (LOWORD(w) == 303) {
            f->remember();
            f->accepted = true;
            DestroyWindow(hwnd);
            return 0;
        }
        if (LOWORD(w) == 304) {
            DestroyWindow(hwnd);
            return 0;
        }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_NCDESTROY:
        if (f->font)
            DeleteObject(f->font);
        f->font = 0;
        f->window = 0;
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, 0);
        break;
    }
    return DefWindowProcA(hwnd, message, w, l);
}
