#include "MainWindow.h"
#include "FormWindow.h"
#include "WindowTools.h"
#include "../BLL/Check.h"
const int ROOM = 1, PERSON = 2, LEASE = 3, BILL = 4, MANAGER = 5, MINE = 6, HISTORY = 7;
const int TAB_ID = 1000, BUTTON_ID = 1100, LIST_ID = 1200, LOGOUT_ID = 1300, FIND_ID = 1500,
          SORT_ID = 1501, ARCHIVE_ID = 1502, CAP_ID = 1700;
const int IMPORT_ID = 10001, PACK_ID = 10002, EXPORT_ID = 10003, PERIOD_ID = 10004, HISTORY_ID = 10005,
          SELF_ID = 10006, PASSWORD_ID = 10007, GRANT_ID = 10008, RESET_ID = 10009, LOCK_ID = 10010,
          UNLOCK_ID = 10011, DELETE_ACCOUNT_ID = 10012, SETTLE_ID = 10013, CHECKOUT_ID = 10014,
          EXIT_ID = 10015, EXPIRY_ID = 10016, RECOVER_ID = 10017, YEAR_ID = 10018, MONTH_ID = 10019;
MainWindow::MainWindow(HINSTANCE instance, DataStore &store)
    : app(instance), window(0), login(0), list(0), report(0), title(0), logout(0), search(0), find(0),
      sortBox(0), archiveBox(0), capTaiKhoan(0), font(0), data(store), rooms(store), people(store),
      leases(store), bills(store), current(1), tabCount(0), fieldCount(0), buttonCount(0),
      readOnly(false), withReport(false), reportYear(false) {
    for (int i = 0; i < 5; i++) {
        tabs[i] = 0;
        buttons[i] = 0;
        tabIds[i] = 0;
    }
    for (int i = 0; i < 6; i++) {
        labels[i] = 0;
        edits[i] = 0;
    }
}
HWND MainWindow::getHandle() const {
    return window;
}
std::string MainWindow::ngayHienTai() {
    SYSTEMTIME s;
    GetLocalTime(&s);
    return std::to_string(s.wYear) + "-" + (s.wMonth < 10 ? "0" : "") + std::to_string(s.wMonth) + "-" +
           (s.wDay < 10 ? "0" : "") + std::to_string(s.wDay);
}
bool MainWindow::mo(const std::string &id, const std::string &type, HWND owner) {
    actor = id;
    role = type;
    reportYear = false;
    login = owner;
    tabCount = role == "TENANT" ? 3 : role == "MANAGER" ? 4 : 5;
    for (int i = 0; i < tabCount; i++)
        tabIds[i] = i + 1;
    if (role == "TENANT") {
        tabIds[0] = ROOM;
        tabIds[1] = MINE;
        tabIds[2] = BILL;
    }
    WNDCLASSA c = {};
    c.lpfnWndProc = proc;
    c.hInstance = app;
    c.hCursor = LoadCursor(0, IDC_ARROW);
    c.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    c.lpszClassName = "RentMainWindowV2";
    if (!RegisterClassA(&c) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return false;
    HWND h = CreateWindowExA(0, c.lpszClassName, "PBL2 - Quan Ly Phong Tro", WS_OVERLAPPEDWINDOW,
                             CW_USEDEFAULT, CW_USEDEFAULT, 960, 620, 0, 0, app, this);
    if (!h)
        return false;
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);
    return true;
}
bool MainWindow::controls() {
    font = CreateFontA(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, "Segoe UI");
    if (!font)
        return false;
    HMENU bar = CreateMenu(), files = CreatePopupMenu(), accounts = CreatePopupMenu(),
          operations = CreatePopupMenu();
    AppendMenuA(files, MF_STRING, IMPORT_ID, "Nhap bo du lieu TXT...");
    AppendMenuA(files, MF_STRING, PACK_ID, "Xuat bo du lieu TXT...");
    AppendMenuA(files, MF_STRING, RECOVER_ID, "Phuc hoi ban sao luu gan nhat...");
    AppendMenuA(files, MF_STRING, EXPORT_ID, "Xuat bang dang xem ra TXT...");
    AppendMenuA(files, MF_SEPARATOR, 0, 0);
    AppendMenuA(files, MF_STRING, EXIT_ID, "Thoat");
    AppendMenuA(accounts, MF_STRING, SELF_ID, "Thong tin cua toi...");
    AppendMenuA(accounts, MF_STRING, PASSWORD_ID, "Doi mat khau...");
    AppendMenuA(accounts, MF_SEPARATOR, 0, 0);
    AppendMenuA(accounts, MF_STRING, GRANT_ID, "Cap tai khoan cho nguoi dang chon...");
    AppendMenuA(accounts, MF_STRING, RESET_ID, "Dat lai mat khau...");
    AppendMenuA(accounts, MF_STRING, LOCK_ID, "Khoa tai khoan");
    AppendMenuA(accounts, MF_STRING, UNLOCK_ID, "Mo lai tai khoan");
    AppendMenuA(accounts, MF_STRING, DELETE_ACCOUNT_ID, "Xoa tai khoan dang nhap");
    AppendMenuA(operations, MF_STRING, PERIOD_ID, "Lap ky hoa don moi...");
    AppendMenuA(operations, MF_STRING, SETTLE_ID, "Lap/Cap nhat hoa don quyet toan...");
    AppendMenuA(operations, MF_STRING, CHECKOUT_ID, "Tra phong va hoan coc...");
    AppendMenuA(operations, MF_STRING, HISTORY_ID, "Lich su luu tru");
    AppendMenuA(operations, MF_STRING, EXPIRY_ID, "Hop dong sap/da het han");
    AppendMenuA(operations, MF_STRING, MONTH_ID, "Doanh thu theo thang");
    AppendMenuA(operations, MF_STRING, YEAR_ID, "Doanh thu theo nam");
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(files), "Du lieu TXT");
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(accounts), "Ho so / Tai khoan");
    AppendMenuA(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(operations), "Nghiep vu");
    SetMenu(window, bar);
    if (role != "LANDLORD") {
        EnableMenuItem(bar, IMPORT_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, PACK_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, RECOVER_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, MONTH_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, YEAR_ID, MF_BYCOMMAND | MF_GRAYED);
        for (int i = GRANT_ID; i <= DELETE_ACCOUNT_ID; i++)
            EnableMenuItem(bar, i, MF_BYCOMMAND | MF_GRAYED);
    }
    if (role == "TENANT") {
        EnableMenuItem(bar, PERIOD_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, SETTLE_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, CHECKOUT_ID, MF_BYCOMMAND | MF_GRAYED);
        EnableMenuItem(bar, EXPIRY_ID, MF_BYCOMMAND | MF_GRAYED);
    }
    const char *regular[5] = {"[1] Phong Tro", "[2] Khach Thue", "[3] Hop Dong", "[4] Hoa Don",
                              "[5] Nguoi Quan Ly"};
    const char *tenant[3] = {"[1] Phong Trong", "[2] Phong Cua Toi", "[3] Hoa Don Cua Toi"};
    for (int i = 0; i < tabCount; i++) {
        const char *text = role == "TENANT" ? tenant[i] : regular[i];
        if (role == "LANDLORD" && i == 3)
            text = "[4] Hoa Don && Doanh Thu";
        tabs[i] =
            CreateWindowExA(0, "BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP, 0, 0, 0, 0, window,
                            reinterpret_cast<HMENU>(static_cast<INT_PTR>(TAB_ID + i)), app, 0);
        if (!tabs[i])
            return false;
        SendMessageA(tabs[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    }
    title = CreateWindowExA(0, "STATIC", "", WS_CHILD | WS_VISIBLE, 0, 0, 0, 0, window, 0, app, 0);
    logout = CreateWindowExA(0, "BUTTON", "Dang xuat", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 0, 0, 0, 0,
                             window, reinterpret_cast<HMENU>(LOGOUT_ID), app, 0);
    capTaiKhoan = CreateWindowExA(0, "BUTTON", "Cap tai khoan", WS_CHILD | WS_TABSTOP, 0, 0, 0, 0,
                                  window, reinterpret_cast<HMENU>(CAP_ID), app, 0);
    search = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
                             WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL, 0, 0, 0, 0, window,
                             reinterpret_cast<HMENU>(1499), app, 0);
    find = CreateWindowExA(0, "BUTTON", "Tim / Loc", WS_CHILD | WS_VISIBLE | WS_TABSTOP, 0, 0, 0, 0,
                           window, reinterpret_cast<HMENU>(FIND_ID), app, 0);
    sortBox = CreateWindowExA(0, "COMBOBOX", "",
                              WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL, 0, 0,
                              0, 0, window, reinterpret_cast<HMENU>(SORT_ID), app, 0);
    archiveBox = CreateWindowExA(0, "BUTTON", "Hien ca ho so luu tru",
                                 WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, 0, 0, 0, 0,
                                 window, reinterpret_cast<HMENU>(ARCHIVE_ID), app, 0);
    list = CreateWindowExA(WS_EX_CLIENTEDGE, WC_LISTVIEWA, "",
                           WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL |
                               LVS_SHOWSELALWAYS,
                           0, 0, 0, 0, window, reinterpret_cast<HMENU>(LIST_ID), app, 0);
    report = CreateWindowExA(WS_EX_CLIENTEDGE, WC_LISTVIEWA, "", WS_CHILD | LVS_REPORT | LVS_SINGLESEL,
                             0, 0, 0, 0, window, 0, app, 0);
    HWND all[9] = {title, logout, search, find, sortBox, archiveBox, list, report, capTaiKhoan};
    for (int i = 0; i < 9; i++) {
        if (!all[i])
            return false;
        SendMessageA(all[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    }
    SendMessageA(search, EM_LIMITTEXT, 160, 0);
    ListView_SetExtendedListViewStyle(list, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    ListView_SetExtendedListViewStyle(report, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
    for (int i = 0; i < 6; i++) {
        labels[i] = CreateWindowExA(0, "STATIC", "", WS_CHILD, 0, 0, 0, 0, window, 0, app, 0);
        edits[i] = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "", WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
                                   0, 0, 0, 0, window,
                                   reinterpret_cast<HMENU>(static_cast<INT_PTR>(1600 + i)), app, 0);
        if (!labels[i] || !edits[i])
            return false;
        SendMessageA(labels[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        SendMessageA(edits[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        SendMessageA(edits[i], EM_LIMITTEXT, 160, 0);
        SendMessageA(edits[i], EM_SETREADONLY, FALSE, 0);
    }
    for (int i = 0; i < 5; i++) {
        buttons[i] =
            CreateWindowExA(0, "BUTTON", "", WS_CHILD | WS_TABSTOP, 0, 0, 0, 0, window,
                            reinterpret_cast<HMENU>(static_cast<INT_PTR>(BUTTON_ID + i)), app, 0);
        if (!buttons[i])
            return false;
        SendMessageA(buttons[i], WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
    }
    changeTab(ROOM);
    return true;
}
void MainWindow::layout() {
    RECT r;
    GetClientRect(window, &r);
    int width = r.right, height = r.bottom;
    int tw = (width - 32 - (tabCount - 1) * 8) / tabCount;
    for (int i = 0; i < tabCount; i++)
        MoveWindow(tabs[i], 16 + i * (tw + 8), 12, tw, 36, TRUE);
    bool hienCap = role == "LANDLORD" && (current == PERSON || current == MANAGER);
    MoveWindow(title, 16, 62, width - (hienCap ? 310 : 150), 24, TRUE);
    MoveWindow(capTaiKhoan, width - 270, 56, 144, 30, TRUE);
    MoveWindow(logout, width - 116, 56, 100, 30, TRUE);
    MoveWindow(search, 16, 94, 300, 28, TRUE);
    MoveWindow(find, 326, 94, 90, 28, TRUE);
    MoveWindow(sortBox, 426, 94, 190, 180, TRUE);
    MoveWindow(archiveBox, 632, 94, width - 648, 28, TRUE);
    int full = width - 32, h = readOnly ? height - 152 : height - 326;
    if (withReport) {
        int left = (full - 12) * 65 / 100;
        MoveWindow(list, 16, 136, left, h, TRUE);
        MoveWindow(report, 28 + left, 136, full - 12 - left, h, TRUE);
    } else
        MoveWindow(list, 16, 136, full, h, TRUE);
    int col = full / 3;
    for (int i = 0; i < 6; i++) {
        int x = 16 + (i % 3) * col, y = height - 174 + (i / 3) * 52;
        MoveWindow(labels[i], x, y + 6, 94, 24, TRUE);
        MoveWindow(edits[i], x + 94, y, col - 106, 30, TRUE);
    }
    int bw = (full - (buttonCount - 1) * 10) / (buttonCount ? buttonCount : 1);
    for (int i = 0; i < buttonCount; i++)
        MoveWindow(buttons[i], 16 + i * (bw + 10), height - 48, bw, 34, TRUE);
}
std::string MainWindow::key() const {
    return WindowTools::read(search);
}
int MainWindow::sorting() const {
    return static_cast<int>(SendMessageA(sortBox, CB_GETCURSEL, 0, 0));
}
bool MainWindow::archived() const {
    return SendMessageA(archiveBox, BM_GETCHECK, 0, 0) == BST_CHECKED;
}
void MainWindow::setFields(const char *names[], int count) {
    fieldCount = count;
    for (int i = 0; i < 6; i++) {
        if (i < count)
            SetWindowTextA(labels[i], names[i]);
        ShowWindow(labels[i], i < count ? SW_SHOW : SW_HIDE);
        ShowWindow(edits[i], i < count ? SW_SHOW : SW_HIDE);
    }
}
void MainWindow::setButtons(const char *names[], int count) {
    buttonCount = count;
    for (int i = 0; i < 5; i++) {
        if (i < count)
            SetWindowTextA(buttons[i], names[i]);
        ShowWindow(buttons[i], i < count ? SW_SHOW : SW_HIDE);
    }
}
void MainWindow::changeTab(int id) {
    current = id;
    ShowWindow(capTaiKhoan, role == "LANDLORD" && (id == PERSON || id == MANAGER) ? SW_SHOW : SW_HIDE);
    readOnly = role == "TENANT" || (id == HISTORY && role != "LANDLORD");
    withReport = role == "LANDLORD" && id == BILL;
    ShowWindow(report, withReport ? SW_SHOW : SW_HIDE);
    for (int i = 0; i < tabCount; i++)
        EnableWindow(tabs[i], tabIds[i] != id);
    SetWindowTextA(search, "");
    SendMessageA(sortBox, CB_RESETCONTENT, 0, 0);
    const char *options[4] = {"Sap xep theo ma", "Theo ten / gia", "Theo CCCD / dien tich",
                              "Theo suc chua"};
    if (id == LEASE) {
        options[1] = "Theo ngay nhan phong";
        options[2] = "Theo ma phong";
    }
    if (id == BILL) {
        options[1] = "Theo ky hoa don";
        options[2] = "Theo tong tien";
    }
    int count = id == ROOM ? 4 : (id == PERSON || id == MANAGER || id == LEASE || id == BILL) ? 3 : 1;
    for (int i = 0; i < count; i++)
        SendMessageA(sortBox, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(options[i]));
    SendMessageA(sortBox, CB_SETCURSEL, 0, 0);
    ShowWindow(archiveBox,
               (id == ROOM || id == PERSON || id == MANAGER) && role != "TENANT" ? SW_SHOW : SW_HIDE);
    if (readOnly) {
        setFields(0, 0);
        setButtons(0, 0);
    } else if (id == ROOM) {
        const char *f[6] = {"Ma phong:", "Tang:", "Gia (VND):", "Trang thai:", "Khu vuc:", "Dia chi:"};
        setFields(f, 6);
        if (role == "LANDLORD") {
            const char *b[5] = {"Them phong", "Sua / Chi tiet", "Xoa / Khoi phuc", "Tra phong",
                                "Lam moi"};
            setButtons(b, 5);
        } else {
            const char *b[4] = {"Sua trang thai", "Cho thue phong", "Tra phong", "Lam moi"};
            setButtons(b, 4);
        }
    } else if (id == PERSON || id == MANAGER) {
        const char *f[6] = {"Ma nguoi:", "Ho ten:",  "So DT:",
                            "CCCD:",     "Dia chi:", id == MANAGER ? "Khu vuc:" : "Quan ly:"};
        const char *b[5] = {"Them ho so", "Sua ho so", "Xoa / Khoi phuc",
                            id == MANAGER ? "Ban giao" : "Nhan/Chuyen phong", "Lam moi"};
        setFields(f, 6);
        setButtons(b, 5);
    } else if (id == LEASE) {
        const char *f[6] = {"Ma HD:", "Dai dien:", "Ma phong:", "Bat dau:", "Het han:", "Tien coc:"};
        const char *b[5] = {"Cho thue / Lap HD", "Sua / Gia han", "Huy hop dong", "Doi dai dien",
                            "Lam moi"};
        setFields(f, 6);
        setButtons(b, 5);
    } else if (id == BILL) {
        const char *f[6] = {"Ma hoa don:", "Ma phong:", "Ky:", "Dien moi:", "Nuoc moi:", "Phi dich vu:"};
        const char *b[5] = {"Tao / Sua HD", "Thanh toan", "Xoa hoa don", "Quyet toan", "Lam moi"};
        setFields(f, 6);
        setButtons(b, 5);
    } else {
        const char *f[6] = {"Ma LS:", "Ma khach:", "Ma phong:", "Ma HD:", "Ngay vao:", "Ngay ra:"};
        const char *b[3] = {"Sua ngay", "Xoa nhap nham", "Lam moi"};
        setFields(f, 6);
        setButtons(b, 3);
    }
    clear();
    refresh();
    layout();
}
void MainWindow::clear() {
    for (int i = 0; i < 6; i++) {
        SetWindowTextA(edits[i], "");
        bool fixed =
            (current == HISTORY && i < 4) || (current == ROOM && role == "MANAGER" && i > 0 && i != 3);
        SendMessageA(edits[i], EM_SETREADONLY, fixed, 0);
    }
    ListView_SetItemState(list, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
}
void MainWindow::columns(HWND table, const char *names[], const int widths[], int count) {
    ListView_DeleteAllItems(table);
    while (ListView_DeleteColumn(table, 0)) {
    }
    for (int i = 0; i < count; i++) {
        LVCOLUMNA c = {};
        c.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
        c.pszText = const_cast<char *>(names[i]);
        c.cx = widths[i];
        c.iSubItem = i;
        SendMessageA(table, LVM_INSERTCOLUMNA, i, reinterpret_cast<LPARAM>(&c));
    }
}
void MainWindow::row(HWND table, int index, const std::string values[], int count) {
    for (int i = 0; i < count; i++) {
        LVITEMA item = {};
        item.mask = LVIF_TEXT;
        item.iItem = index;
        item.iSubItem = i;
        item.pszText = const_cast<char *>(values[i].c_str());
        if (i == 0)
            SendMessageA(table, LVM_INSERTITEMA, 0, reinterpret_cast<LPARAM>(&item));
        else
            SendMessageA(table, LVM_SETITEMTEXTA, index, reinterpret_cast<LPARAM>(&item));
    }
}
void MainWindow::refresh() {
    data.setToday(ngayHienTai());
    const char *text = "DANH SACH PHONG TRO";
    if (current == ROOM)
        loadRooms();
    else if (current == PERSON || current == MANAGER) {
        loadPeople();
        if (role == "LANDLORD")
            text = current == PERSON ? "KHACH THUE - Chon ho so roi bam Cap tai khoan"
                                     : "NGUOI QUAN LY - Chon ho so roi bam Cap tai khoan";
        else
            text = current == PERSON ? "DANH SACH KHACH THUE" : "DANH SACH NGUOI QUAN LY";
    } else if (current == LEASE) {
        loadLeases();
        text = "DANH SACH HOP DONG";
    } else if (current == BILL) {
        loadInvoices();
        text = "DANH SACH HOA DON - Nhan dup de xem chi tiet";
    } else if (current == MINE) {
        loadMine();
        text = "PHONG, HOP DONG VA THANH VIEN CUA TOI";
    } else {
        loadStays();
        text = "LICH SU LUU TRU";
    }
    SetWindowTextA(title, text);
    if (withReport)
        loadReport();
}
void MainWindow::loadRooms() {
    const char *c[10] = {"Ma phong", "Tang",   "Gia (VND)",    "Trang thai", "Khu vuc",
                         "Suc chua", "Dang o", "Dien tich m2", "Dia chi",    "Su dung"};
    int w[10] = {90, 55, 110, 100, 80, 80, 65, 100, 240, 90};
    columns(list, c, w, 10);
    LinkedList<Room> ds = rooms.getList(actor, role == "TENANT", key(), sorting(), archived());
    LinkedList<Room>::Node *n = ds.getHead();
    int i = 0;
    while (n) {
        const Room &r = n->data;
        std::string a[10] = {r.getMaPhong(),
                             std::to_string(r.getTang()),
                             std::to_string(r.getGia()),
                             r.getTrangThai(),
                             r.getKhuVuc(),
                             r.getSucChua() ? std::to_string(r.getSucChua()) : "Can bo sung",
                             std::to_string(rooms.count(actor, r.getMaPhong())),
                             r.getDienTich100() ? Check::areaText(r.getDienTich100()) : "Can bo sung",
                             r.getDiaChi(),
                             r.getSuDung() ? "Co" : "Luu tru"};
        row(list, i++, a, 10);
        n = n->next;
    }
}
void MainWindow::loadPeople() {
    const char *c[11] = {"Ma nguoi", "Ho ten",          "SDT",   "Ngay sinh", "Gioi tinh", "CCCD",
                         "Dia chi",  "Quan ly/Khu vuc", "Phong", "Tai khoan", "Ho so"};
    int w[11] = {90, 160, 110, 105, 75, 135, 220, 115, 90, 100, 90};
    columns(list, c, w, 11);
    LinkedList<const Person *> ds =
        people.getList(actor, current == MANAGER, key(), sorting(), archived());
    LinkedList<const Person *>::Node *n = ds.getHead();
    int i = 0;
    while (n) {
        const Person *p = n->data;
        std::string extra = current == MANAGER ? static_cast<const Manager *>(p)->getKhuVuc()
                                               : static_cast<const Tenant *>(p)->getMaQuanLy();
        std::string a[11] = {p->getMa(),
                             p->getHoTen(),
                             p->getSoDienThoai(),
                             p->getNgaySinh(),
                             p->getGioiTinh(),
                             p->getCccd(),
                             p->getDiaChi(),
                             extra,
                             people.roomOf(actor, p->getMa()),
                             p->getTaiKhoan(),
                             p->getHoatDong() ? "Hoat dong" : "Luu tru"};
        row(list, i++, a, 11);
        n = n->next;
    }
}
void MainWindow::loadLeases() {
    const char *c[13] = {"Ma HD",     "Dai dien", "Nguoi ky goc", "Phong",    "Ngay lap",
                         "Bat dau",   "Het han",  "Gia thue",     "Tien coc", "Trang thai",
                         "Nguoi lap", "Ngay tra", "Hoan coc/thue"};
    int w[13] = {85, 90, 100, 85, 105, 105, 105, 115, 115, 120, 90, 105, 170};
    columns(list, c, w, 13);
    LinkedList<Contract> ds = leases.getList(actor, key(), sorting());
    LinkedList<Contract>::Node *n = ds.getHead();
    int i = 0;
    while (n) {
        const Contract &h = n->data;
        std::string a[13] = {h.getMaHopDong(),
                             h.getMaKhach(),
                             h.getMaKhachGoc(),
                             h.getMaPhong(),
                             h.getNgayLap(),
                             h.getNgayBatDau(),
                             h.getNgayHetHan(),
                             std::to_string(h.getGiaThue()),
                             std::to_string(h.getTienCoc()),
                             leases.status(h),
                             h.getMaNguoiLap(),
                             h.getNgayTra(),
                             std::to_string(h.getTienHoanCoc()) + " / " +
                                 std::to_string(h.getTienHoanThue())};
        row(list, i++, a, 13);
        n = n->next;
    }
}
void MainWindow::loadInvoices() {
    const char *c[12] = {"Ma HD",    "Phong",   "Ky",       "Hop dong", "Loai",       "Dien cu",
                         "Dien moi", "Nuoc cu", "Nuoc moi", "Tong VND", "Trang thai", "Han thu"};
    int w[12] = {90, 85, 85, 90, 80, 80, 80, 80, 80, 125, 135, 110};
    columns(list, c, w, 12);
    LinkedList<Invoice> ds = bills.getList(actor, key(), sorting());
    LinkedList<Invoice>::Node *n = ds.getHead();
    int i = 0;
    while (n) {
        const Invoice &b = n->data;
        std::string a[12] = {b.getMaHoaDon(),
                             bills.getRoomCode(actor, b.getMaHoaDon()),
                             b.getKy(),
                             b.getMaHopDong(),
                             b.getLoai(),
                             std::to_string(b.getDienCu()),
                             std::to_string(b.getDienMoi()),
                             std::to_string(b.getNuocCu()),
                             std::to_string(b.getNuocMoi()),
                             std::to_string(b.getTongTien()),
                             bills.state(b),
                             b.getHanThanhToan()};
        row(list, i++, a, 12);
        n = n->next;
    }
}
void MainWindow::loadReport() {
    const char *c[5] = {reportYear ? "Nam" : "Thang", "Thu rong VND", "No theo ky", "Hoan thue",
                        "Da thu VND"};
    int w[5] = {90, 135, 125, 120, 135};
    columns(report, c, w, 5);
    LinkedList<Report> ds = bills.getReport(actor, reportYear);
    LinkedList<Report>::Node *n = ds.getHead();
    int i = 0;
    while (n) {
        const Report &r = n->data;
        std::string a[5] = {r.getThang(), std::to_string(r.getThuRong()), std::to_string(r.getConNo()),
                            std::to_string(r.getHoanThue()), std::to_string(r.getDoanhThu())};
        row(report, i++, a, 5);
        n = n->next;
    }
}
void MainWindow::loadStays() {
    const char *c[6] = {"Ma LS", "Ma khach", "Ma phong", "Ma HD", "Ngay vao", "Ngay ra"};
    int w[6] = {110, 120, 120, 120, 140, 140};
    columns(list, c, w, 6);
    LinkedList<Stay> ds = leases.getStays(actor, key());
    LinkedList<Stay>::Node *n = ds.getHead();
    int i = 0;
    while (n) {
        const Stay &s = n->data;
        std::string a[6] = {s.getMaLuuTru(),  s.getMaKhach(), s.getMaPhong(),
                            s.getMaHopDong(), s.getNgayVao(), s.getNgayRa()};
        row(list, i++, a, 6);
        n = n->next;
    }
}
void MainWindow::loadMine() {
    const char *c[6] = {"Loai", "Ma", "Thong tin", "Bat dau", "Het han", "Tien coc"};
    int w[6] = {110, 100, 520, 110, 110, 115};
    columns(list, c, w, 6);
    int i = 0;
    std::string myRoom = people.roomOf(actor, actor);
    const Room *r = rooms.getRoom(actor, myRoom);
    if (r) {
        std::string a[6] = {"Phong",
                            r->getMaPhong(),
                            r->getDiaChi() + " | Dien tich: " + Check::areaText(r->getDienTich100()) +
                                " m2 | Suc chua: " + std::to_string(r->getSucChua()),
                            "",
                            "",
                            ""};
        row(list, i++, a, 6);
    }
    LinkedList<Contract> cs = leases.getList(actor, key());
    LinkedList<Contract>::Node *h = cs.getHead();
    while (h) {
        const Contract &x = h->data;
        std::string a[6] = {"Hop dong",
                            x.getMaHopDong(),
                            leases.status(x) + " | Phong: " + x.getMaPhong() + " | Gia: " +
                                std::to_string(x.getGiaThue()) + " | Dai dien: " + x.getMaKhach(),
                            x.getNgayBatDau(),
                            x.getNgayHetHan(),
                            std::to_string(x.getTienCoc())};
        row(list, i++, a, 6);
        h = h->next;
    }
    LinkedList<Member> ms = people.getMembers(actor, myRoom);
    LinkedList<Member>::Node *m = ms.getHead();
    while (m) {
        std::string a[6] = {"Thanh vien",
                            m->data.getMaKhach(),
                            m->data.getHoTen() + " | SDT: " + m->data.getSoDienThoai(),
                            "",
                            "",
                            ""};
        row(list, i++, a, 6);
        m = m->next;
    }
}
std::string MainWindow::selected() const {
    int index = ListView_GetNextItem(list, -1, LVNI_SELECTED);
    if (index < 0)
        return "";
    char text[64] = {};
    LVITEMA item = {};
    item.iSubItem = 0;
    item.pszText = text;
    item.cchTextMax = 64;
    SendMessageA(list, LVM_GETITEMTEXTA, index, reinterpret_cast<LPARAM>(&item));
    return text;
}
void MainWindow::chonMa(const std::string &ma) {
    for (int i = 0; i < ListView_GetItemCount(list); i++) {
        char giaTri[21] = {};
        LVITEMA o = {};
        o.iSubItem = 0;
        o.pszText = giaTri;
        o.cchTextMax = 21;
        SendMessageA(list, LVM_GETITEMTEXTA, i, reinterpret_cast<LPARAM>(&o));
        if (ma == giaTri) {
            ListView_SetItemState(list, i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(list, i, FALSE);
            fillSelected();
            return;
        }
    }
}
void MainWindow::fillSelected() {
    if (readOnly)
        return;
    std::string id = selected();
    if (id.empty())
        return;
    std::string a[6];
    if (current == ROOM) {
        const Room *r = rooms.getRoom(actor, id);
        if (!r)
            return;
        a[0] = r->getMaPhong();
        a[1] = std::to_string(r->getTang());
        a[2] = std::to_string(r->getGia());
        a[3] = r->getTrangThai();
        a[4] = r->getKhuVuc();
        a[5] = r->getDiaChi();
    } else if (current == PERSON || current == MANAGER) {
        const Person *p = people.getPerson(actor, id);
        if (!p)
            return;
        a[0] = p->getMa();
        a[1] = p->getHoTen();
        a[2] = p->getSoDienThoai();
        a[3] = p->getCccd();
        a[4] = p->getDiaChi();
        a[5] = current == MANAGER ? static_cast<const Manager *>(p)->getKhuVuc()
                                  : static_cast<const Tenant *>(p)->getMaQuanLy();
    } else if (current == LEASE) {
        const Contract *h = leases.getContract(actor, id);
        if (!h)
            return;
        a[0] = h->getMaHopDong();
        a[1] = h->getMaKhach();
        a[2] = h->getMaPhong();
        a[3] = h->getNgayBatDau();
        a[4] = h->getNgayHetHan();
        a[5] = std::to_string(h->getTienCoc());
    } else if (current == BILL) {
        const Invoice *b = bills.getInvoice(actor, id);
        if (!b)
            return;
        a[0] = b->getMaHoaDon();
        a[1] = bills.getRoomCode(actor, id);
        a[2] = b->getKy();
        a[3] = std::to_string(b->getDienMoi());
        a[4] = std::to_string(b->getNuocMoi());
        a[5] = std::to_string(b->getPhiDichVu());
    } else {
        LinkedList<Stay> ds = leases.getStays(actor);
        LinkedList<Stay>::Node *n = ds.getHead();
        while (n) {
            if (n->data.getMaLuuTru() == id) {
                const Stay &s = n->data;
                a[0] = s.getMaLuuTru();
                a[1] = s.getMaKhach();
                a[2] = s.getMaPhong();
                a[3] = s.getMaHopDong();
                a[4] = s.getNgayVao();
                a[5] = s.getNgayRa();
                break;
            }
            n = n->next;
        }
    }
    for (int i = 0; i < fieldCount; i++)
        SetWindowTextA(edits[i], a[i].c_str());
    for (int i = 0; i < fieldCount; i++) {
        bool fixed = i == 0 || (current == ROOM && role == "MANAGER" && i != 3) ||
                     (current == LEASE && i < 4) || (current == BILL && i < 3) ||
                     (current == HISTORY && i < 4);
        SendMessageA(edits[i], EM_SETREADONLY, fixed, 0);
    }
}
void MainWindow::details() {
    std::string id = selected();
    if (id.empty())
        return;
    if (current == BILL)
        MessageBoxA(window, bills.details(actor, id).c_str(), "Chi tiet hoa don",
                    MB_OK | MB_ICONINFORMATION);
    else if (current == ROOM) {
        const Room *r = rooms.getRoom(actor, id);
        if (!r)
            return;
        std::string text = "Phong " + id + "\r\nDia chi: " + r->getDiaChi() +
                           "\r\nKhu vuc: " + r->getKhuVuc() +
                           "\r\nGia niem yet: " + std::to_string(r->getGia()) +
                           " VND\r\nDien tich: " + Check::areaText(r->getDienTich100()) +
                           " m2\r\nSuc chua: " + std::to_string(r->getSucChua()) +
                           " | Dang o: " + std::to_string(rooms.count(actor, id)) +
                           "\r\nDon gia dien/nuoc: " + std::to_string(r->getGiaDien()) + " / " +
                           std::to_string(r->getGiaNuoc());
        MessageBoxA(window, text.c_str(), "Chi tiet phong", MB_OK | MB_ICONINFORMATION);
    } else if ((current == PERSON || current == MANAGER) && role != "TENANT") {
        std::string code;
        personForm(current == MANAGER, false, code);
    }
}
void MainWindow::roomForm(bool create) {
    std::string id = selected();
    const Room *r = create ? 0 : rooms.getRoom(actor, id);
    if (!create && !r) {
        WindowTools::result(window, false, "Hay chon phong.");
        return;
    }
    const char *names[12] = {"Ma phong",
                             "Tang",
                             "Gia niem yet VND",
                             "Trang thai (Trong/DaThue/BaoTri)",
                             "Khu vuc",
                             "Dia chi",
                             "Suc chua (1-30)",
                             "Dien tich m2 (VD 18.5)",
                             "Chi so dien goc",
                             "Chi so nuoc goc",
                             "Don gia dien VND/kWh",
                             "Don gia nuoc VND/m3"};
    std::string a[12] = {"", "1", "2500000", "Trong", "A", "", "2", "20", "0", "0", "3500", "15000"};
    if (r) {
        a[0] = r->getMaPhong();
        a[1] = std::to_string(r->getTang());
        a[2] = std::to_string(r->getGia());
        a[3] = r->getTrangThai();
        a[4] = r->getKhuVuc();
        a[5] = r->getDiaChi();
        a[6] = r->getSucChua() ? std::to_string(r->getSucChua()) : "";
        a[7] = Check::areaText(r->getDienTich100());
        a[8] = std::to_string(r->getDienGoc());
        a[9] = std::to_string(r->getNuocGoc());
        a[10] = std::to_string(r->getGiaDien());
        a[11] = std::to_string(r->getGiaNuoc());
    }
    if (!create || selected().empty())
        for (int i = 0; i < 6; i++) {
            std::string v = WindowTools::read(edits[i]);
            if (!v.empty())
                a[i] = v;
        }
    FormWindow form(window, app, create ? "Them phong" : "Chi tiet / Cap nhat phong", names, a, 12);
    if (!create)
        form.lock(0);
    if (role == "MANAGER")
        for (int i = 0; i < 12; i++)
            if (i != 3)
                form.lock(i);
    while (form.run()) {
        std::string msg;
        if (create && rooms.getRoom(actor, a[0])) {
            WindowTools::result(window, false, "Ma phong da ton tai. Dung Sua phong.");
            continue;
        }
        bool ok = rooms.save(actor, a, msg);
        WindowTools::result(window, ok, msg);
        if (ok) {
            clear();
            refresh();
            break;
        }
    }
}
bool MainWindow::personForm(bool managers, bool create, std::string &newId) {
    std::string id = create ? newId : selected();
    const Person *p = create ? 0 : people.getPerson(actor, id);
    if (!create && !p) {
        WindowTools::result(window, false, "Hay chon nguoi trong bang.");
        return false;
    }
    const char *names[8] = {
        "Ma nguoi dung",         "Ho ten",
        "So dien thoai",         "Ngay sinh YYYY-MM-DD",
        "Gioi tinh Nam/Nu/Khac", "CCCD (12 chu so)",
        "Dia chi thuong tru",    managers ? "Khu vuc phu trach" : "Ma quan ly (co the trong)"};
    std::string a[8] = {id, "", "", "", "Nam", "", "", managers ? "A" : role == "MANAGER" ? actor : ""};
    if (p) {
        a[0] = p->getMa();
        a[1] = p->getHoTen();
        a[2] = p->getSoDienThoai();
        a[3] = p->getNgaySinh();
        a[4] = p->getGioiTinh();
        a[5] = p->getCccd();
        a[6] = p->getDiaChi();
        a[7] = managers ? static_cast<const Manager *>(p)->getKhuVuc()
                        : static_cast<const Tenant *>(p)->getMaQuanLy();
    }
    if (!create || selected().empty()) {
        int map[6] = {0, 1, 2, 5, 6, 7};
        for (int i = 0; i < 6; i++) {
            std::string v = WindowTools::read(edits[i]);
            if (!v.empty())
                a[map[i]] = v;
        }
    }
    FormWindow form(window, app, create ? "Them ho so (tai khoan cap rieng)" : "Cap nhat ho so", names,
                    a, 8);
    if (!create)
        form.lock(0);
    if (!managers && role == "MANAGER")
        form.lock(7);
    while (form.run()) {
        std::string msg;
        if (create && people.getPerson(actor, a[0])) {
            WindowTools::result(window, false, "Ma da co ho so. Hay sua/khoi phuc ho so cu.");
            continue;
        }
        bool ok = managers ? people.saveManager(actor, a, msg) : people.saveTenant(actor, a, msg);
        WindowTools::result(window, ok, msg);
        if (ok) {
            newId = a[0];
            clear();
            refresh();
            return true;
        }
    }
    return false;
}
void MainWindow::contractForm(bool create, const std::string &presetRoom) {
    const Contract *h = create ? 0 : leases.getContract(actor, selected());
    if (!create && !h) {
        WindowTools::result(window, false, "Hay chon hop dong.");
        return;
    }
    const char *names[12] = {"Ma hop dong",
                             "Ma khach dai dien",
                             "Ma phong",
                             "Ngay lap YYYY-MM-DD",
                             "Ngay bat dau YYYY-MM-DD",
                             "Ngay het han YYYY-MM-DD",
                             "Tien coc VND",
                             "Gia thue thoa thuan VND",
                             "Ngay thu hang thang (1-28)",
                             "Ghi chu",
                             "Dien luc ban giao (kWh)",
                             "Nuoc luc ban giao (m3)"};
    std::string a[12] = {
        "", "", presetRoom, ngayHienTai(), ngayHienTai(), "",
        "0", "", "5", "", "", ""
    };    
    const Room *room = rooms.getRoom(actor, presetRoom);
    if (room)
        a[7] = std::to_string(room->getGia());
    if (h) {
        a[0] = h->getMaHopDong();
        a[1] = h->getMaKhach();
        a[2] = h->getMaPhong();
        a[3] = h->getNgayLap();
        a[4] = h->getNgayBatDau();
        a[5] = h->getNgayHetHan();
        a[6] = std::to_string(h->getTienCoc());
        a[7] = std::to_string(h->getGiaThue());
        a[8] = std::to_string(h->getHanThu());
        a[9] = h->getGhiChu();
        if (h->daGhiChiSoBanGiao()) {
        a[10] = std::to_string(h->getDienBanGiao());
        a[11] = std::to_string(h->getNuocBanGiao());
        }
    }
    FormWindow form(window, app, create ? "Cho thue phong - lap hop dong" : "Sua / Gia han hop dong",
                    names, a, 12);
    if (!create) {
        form.lock(0);
        form.lock(1);
        form.lock(2);
        form.lock(4);
    }
    while (form.run()) {
        if (create && leases.getContract(actor, a[0])) {
            WindowTools::result(window, false, "Ma hop dong da ton tai.");
            continue;
        }
        if (create && !people.getPerson(actor, a[1])) {
            if (!WindowTools::confirm(window,
                                      "Chua tim thay ho so khach. Tao ho so truoc khi lap hop dong?"))
                return;
            std::string person = a[1];
            if (!personForm(false, true, person))
                return;
            a[1] = person;
        }
        if (create &&
            !WindowTools::confirm(window, "Lap hop dong " + a[0] + " cho khach " + a[1] + ", phong " +
                                              a[2] + "?\r\nGia thue: " + a[7] + " VND; coc: " + a[6] +
                                              " VND.\r\nNgay: " + a[4] + " -> " + a[5]))
            return;
        std::string msg;
        bool ok = leases.save(actor, a, msg);
        WindowTools::result(window, ok, msg);
        if (ok) {
            clear();
            refresh();
            break;
        }
    }
}
void MainWindow::invoiceForm(bool create, const std::string &presetRoom, const std::string &period) {
    const Invoice *b = create ? 0 : bills.getInvoice(actor, selected());
    if (!create && !b) {
        WindowTools::result(window, false, "Hay chon hoa don.");
        return;
    }
    const char *names[7] = {"Ma hoa don",          "Ma phong",        "Ky YYYY-MM",
                            "Chi so dien MOI",     "Chi so nuoc MOI", "Phi dich vu VND",
                            "Ngay chot YYYY-MM-DD"};
    std::string a[7] = {
        "",  presetRoom,   period.empty() ? bills.suggestedPeriod(actor, presetRoom) : period, "", "",
        "0", ngayHienTai()};
    if (a[2].empty())
        a[2] = ngayHienTai().substr(0, 7);
    if (b) {
        a[0] = b->getMaHoaDon();
        a[1] = bills.getRoomCode(actor, b->getMaHoaDon());
        a[2] = b->getKy();
        a[3] = std::to_string(b->getDienMoi());
        a[4] = std::to_string(b->getNuocMoi());
        a[5] = std::to_string(b->getPhiDichVu());
        a[6] = b->getNgayChot();
    }
    if (current == BILL && presetRoom.empty()) {
        for (int i = 0; i < 6; i++) {
            std::string v = WindowTools::read(edits[i]);
            if (!v.empty())
                a[i] = v;
        }
    }
    FormWindow form(window, app,
                    create ? "Tao hoa don (nhap chi so thuc)" : "Sua hoa don chua thanh toan", names, a,
                    7);
    if (!create) {
        form.lock(0);
        form.lock(1);
        form.lock(2);
    }
    while (form.run()) {
        std::string msg;
        bool ok = bills.save(actor, a, !create, msg);
        WindowTools::result(window, ok, msg);
        if (ok) {
            clear();
            refresh();
            break;
        }
    }
}
void MainWindow::settlement(bool close) {
    std::string room, expected;
    if (current == ROOM)
        room = selected();
    else if (current == LEASE) {
        const Contract *h = leases.getContract(actor, selected());
        if (h) {
            room = h->getMaPhong();
            expected = h->getMaHopDong();
        }
    } else if (current == BILL) {
        room = bills.getRoomCode(actor, selected());
        const Invoice *bill = bills.getInvoice(actor, selected());
        if (bill)
            expected = bill->getMaHopDong();
    }
    if (close) {
        const char *names[6] = {
            "Ma phong",
            "Chi so dien cuoi",
            "Chi so nuoc cuoi",
            "Khau tru coc VND",
            "Ly do khau tru/ghi chu",
            "Ngay tra thuc te YYYY-MM-DD"
        };

        std::string a[6] = {room, "", "", "0", "", ngayHienTai()};

        FormWindow f(window, app, "Tra phong - doi chieu chi so va hoan coc",
                    names, a, 6);
        while (f.run()) {
            if (!WindowTools::confirm(window, "Xac nhan da chot/thanh toan het hoa don va se hoan "
                                              "coc/tien thue tra truoc theo quyet toan?"))
                return;
            std::string msg;
            bool ok = leases.checkout(actor, a, msg, expected);
            WindowTools::result(window, ok, msg);
            if (ok) {
                clear();
                refresh();
                break;
            }
        }
    } else {
        const char *names[5] = {
            "Ma phong",
            "Chi so dien cuoi",
            "Chi so nuoc cuoi",
            "Phi DV (bo sung neu HD da tra)",
            "Ngay tra thuc te YYYY-MM-DD"
        };

        std::string a[5] = {room, "", "", "0", ngayHienTai()};

        FormWindow f(window, app,
                    "Lap hoa don quyet toan - sau do Thanh toan va Tra phong",
                    names, a, 5);
        while (f.run()) {
            std::string msg;
            bool ok = bills.finalBill(actor, a, msg, expected);
            WindowTools::result(window, ok, msg);
            if (ok) {
                clear();
                refresh();
                break;
            }
        }
    }
}
void MainWindow::accountAction(const std::string &operation) {
    if (role != "LANDLORD") {
        WindowTools::result(window, false, "Chi chu tro duoc cap/quan ly tai khoan.");
        return;
    }
    if (current != PERSON && current != MANAGER) {
        WindowTools::result(window, false, "Hay chon nguoi o tab Khach Thue hoac Nguoi Quan Ly.");
        return;
    }
    std::string id = selected();
    if (id.empty()) {
        WindowTools::result(window, false, "Hay chon nguoi can cap/quan ly tai khoan.");
        return;
    }
    std::string pass;
    if (operation == "CAP" || operation == "RESET") {
        const char *names[3] = {"Ma nguoi (ten dang nhap)", "Mat khau moi (6-100 ky tu)",
                                "Nhap lai mat khau moi"};
        std::string a[3] = {id, "", ""};
        FormWindow f(window, app, operation == "CAP" ? "Chu tro cap tai khoan" : "Dat lai mat khau",
                     names, a, 3);
        f.lock(0);
        f.mask(1);
        f.mask(2);
        while (f.run()) {
            if (a[1] != a[2]) {
                WindowTools::result(window, false, "Hai mat khau khong trung.");
                continue;
            }
            std::string msg;
            bool ok = people.account(actor, id, operation, a[1], msg);
            WindowTools::result(window, ok, msg);
            if (ok) {
                refresh();
                break;
            }
        }
    } else {
        if (!WindowTools::confirm(window, operation + " tai khoan dang nhap cua " + id +
                                              "?\r\nHo so va lich su van duoc giu."))
            return;
        std::string msg;
        bool ok = people.account(actor, id, operation, "", msg);
        WindowTools::result(window, ok, msg);
        if (ok)
            refresh();
    }
}
void MainWindow::selfForm() {
    const Person *p = people.getUser(actor);
    if (!p)
        return;
    const char *names[6] = {
        "Ho ten",         "So dien thoai",     "Ngay sinh YYYY-MM-DD", "Gioi tinh Nam/Nu/Khac",
        "CCCD 12 chu so", "Dia chi thuong tru"};
    std::string a[6] = {p->getHoTen(),    p->getSoDienThoai(), p->getNgaySinh(),
                        p->getGioiTinh(), p->getCccd(),        p->getDiaChi()};
    std::string caption = "Thong tin cua toi - " + p->hienThiThongTin();
    FormWindow f(window, app, caption.c_str(), names, a, 6);
    while (f.run()) {
        std::string msg;
        bool ok = people.saveSelf(actor, a, msg);
        WindowTools::result(window, ok, msg);
        if (ok) {
            refresh();
            break;
        }
    }
}
void MainWindow::passwordForm() {
    const char *names[3] = {"Mat khau cu", "Mat khau moi", "Nhap lai mat khau moi"};
    std::string a[3];
    FormWindow f(window, app, "Doi mat khau", names, a, 3);
    for (int i = 0; i < 3; i++)
        f.mask(i);
    while (f.run()) {
        std::string msg;
        bool ok = people.changePassword(actor, a[0], a[1], a[2], msg);
        WindowTools::result(window, ok, msg);
        if (ok)
            break;
    }
}
void MainWindow::periodForm() {
    const char *names[1] = {"Ky can lap YYYY-MM"};
    std::string a[1] = {ngayHienTai().substr(0, 7)};
    FormWindow f(window, app, "Lap ky hoa don moi - giu nguyen lich su", names, a, 1);
    if (!f.run())
        return;
    LinkedList<Room> ds = bills.roomsForPeriod(actor, a[0]);
    if (ds.size() == 0) {
        WindowTools::result(window, false,
                            "Khong co phong du dieu kien lap ky nay. Kiem tra ky con thieu/hop dong.");
        return;
    }
    if (!WindowTools::confirm(
            window,
            "Co " + std::to_string(ds.size()) + " phong can lap ky " + a[0] +
                ".\r\nMoi phong se mo form de ban nhap chi so THUC. Khong xoa/reset hoa don cu."))
        return;
    LinkedList<Room>::Node *n = ds.getHead();
    while (n) {
        if (!WindowTools::confirm(window, "Nhap hoa don cho phong " + n->data.getMaPhong() +
                                              "? Chon No de dung dot lap ky."))
            break;
        invoiceForm(true, n->data.getMaPhong(), a[0]);
        n = n->next;
    }
}
void MainWindow::action(int index) {
    data.setToday(ngayHienTai());
    if (readOnly || index < 0 || index >= buttonCount)
        return;
    if (index == buttonCount - 1) {
        clear();
        SetWindowTextA(search, "");
        refresh();
        return;
    }
    std::string id = selected(), msg;
    bool ok = false;
    if (current == ROOM) {
        if (role == "LANDLORD") {
            if (index == 0)
                roomForm(true);
            else if (index == 1)
                roomForm(false);
            else if (index == 2) {
                const Room *r = rooms.getRoom(actor, id);
                if (!r) {
                    WindowTools::result(window, false, "Hay chon phong.");
                    return;
                }
                bool restore = !r->getSuDung();
                if (!WindowTools::confirm(
                        window, restore ? "Khoi phuc phong?"
                                        : "Xoa/Luu tru phong? Phong co lich su se duoc giu tham chieu."))
                    return;
                ok = rooms.remove(actor, id, restore, msg);
                WindowTools::result(window, ok, msg);
            } else
                settlement(true);
        } else {
            if (index == 0)
                roomForm(false);
            else if (index == 1)
                contractForm(true, id);
            else
                settlement(true);
        }
    } else if (current == PERSON || current == MANAGER) {
        std::string code;
        if (index == 0) {
            bool daThem = personForm(current == MANAGER, true, code);
            if (daThem && role == "LANDLORD") {
                chonMa(code);
                if (WindowTools::confirm(window,
                                         "Da them ho so " + code + ". Cap tai khoan dang nhap ngay?"))
                    accountAction("CAP");
            }
        } else if (index == 1)
            personForm(current == MANAGER, false, code);
        else if (index == 2) {
            const Person *p = people.getPerson(actor, id);
            if (!p) {
                WindowTools::result(window, false, "Hay chon nguoi.");
                return;
            }
            bool restore = !p->getHoatDong();
            if (!WindowTools::confirm(
                    window, restore ? "Khoi phuc ho so? Tai khoan se can chu tro mo lai."
                                    : "Xoa logic ho so va khoa dang nhap? Giu nguyen lich su."))
                return;
            ok = people.archive(actor, id, restore, msg);
            WindowTools::result(window, ok, msg);
        } else if (current == MANAGER) {
            const char *names[2] = {"Ma quan ly ban giao", "Ma quan ly nhan (cung khu vuc)"};
            std::string a[2] = {id, ""};
            FormWindow f(window, app, "Ban giao khach cho quan ly khac", names, a, 2);
            f.lock(0);
            while (f.run()) {
                ok = people.handover(actor, a[0], a[1], msg);
                WindowTools::result(window, ok, msg);
                if (ok)
                    break;
            }
        } else {
            const char *names[3] = {"Ma khach", "Ma phong nhan/chuyen den", "Ngay vao YYYY-MM-DD"};
            std::string a[3] = {id, "", ngayHienTai()};
            FormWindow f(window, app, "Nhan/Chuyen phong - giu ho so cu", names, a, 3);
            f.lock(0);
            while (f.run()) {
                ok = leases.moveTenant(actor, a[0], a[1], a[2], msg);
                WindowTools::result(window, ok, msg);
                if (ok)
                    break;
            }
        }
    } else if (current == LEASE) {
        if (index == 0)
            contractForm(true);
        else if (index == 1)
            contractForm(false);
        else if (index == 2) {
            if (!WindowTools::confirm(window, "Huy hop dong nhap nham? Chi ap dung hop dong chua phat "
                                              "sinh hoa don, du dieu kien huy."))
                return;
            ok = leases.cancel(actor, id, msg);
            WindowTools::result(window, ok, msg);
        } else {
            const char *names[2] = {"Ma hop dong", "Ma khach dai dien moi (cung phong)"};
            std::string a[2] = {id, ""};
            FormWindow f(window, app, "Doi dai dien - giu nguoi ky goc", names, a, 2);
            f.lock(0);
            while (f.run()) {
                ok = leases.changeRepresentative(actor, a[0], a[1], msg);
                WindowTools::result(window, ok, msg);
                if (ok)
                    break;
            }
        }
    } else if (current == BILL) {
        if (index == 0)
            invoiceForm(id.empty());
        else if (index == 1) {
            if (!WindowTools::confirm(window, "Xac nhan da nhan DU tien hoa don " + id + "?"))
                return;
            ok = bills.pay(actor, id, msg);
            WindowTools::result(window, ok, msg);
        } else if (index == 2) {
            if (!WindowTools::confirm(window, "Xoa hoa don chua thanh toan dang chon?"))
                return;
            ok = bills.remove(actor, id, msg);
            WindowTools::result(window, ok, msg);
        } else
            settlement(false);
    } else if (current == HISTORY) {
        if (index == 0) {
            const char *names[3] = {"Ma luu tru", "Ngay vao YYYY-MM-DD", "Ngay ra (trong neu dang o)"};
            std::string a[3] = {id, WindowTools::read(edits[4]), WindowTools::read(edits[5])};
            FormWindow f(window, app, "Sua ngay luu tru", names, a, 3);
            f.lock(0);
            while (f.run()) {
                ok = leases.editStay(actor, a, msg);
                WindowTools::result(window, ok, msg);
                if (ok)
                    break;
            }
        } else {
            if (!WindowTools::confirm(window, "Xoa luu tru nhap nham chua co hoa don?"))
                return;
            ok = leases.deleteStay(actor, id, msg);
            WindowTools::result(window, ok, msg);
        }
    }
    if (ok) {
        clear();
        refresh();
    }
}
void MainWindow::menuAction(int id) {
    if (id == EXIT_ID) {
        SendMessageA(window, WM_CLOSE, 0, 0);
        return;
    }
    data.setToday(ngayHienTai());
    if (id == YEAR_ID || id == MONTH_ID) {
        if (role != "LANDLORD")
            return;
        reportYear = id == YEAR_ID;
        changeTab(BILL);
        return;
    }
    if (id == RECOVER_ID) {
        if (!WindowTools::confirm(window, "Phuc hoi bo .bak gan nhat, thay du lieu hien tai?"))
            return;
        std::string msg;
        bool ok = data.restoreBackup(actor, msg);
        WindowTools::result(window, ok, msg);
        if (ok) {
            clear();
            refresh();
        }
        return;
    }

    if (id == SELF_ID) {
        selfForm();
        return;
    }
    if (id == PASSWORD_ID) {
        passwordForm();
        return;
    }
    if (id >= GRANT_ID && id <= DELETE_ACCOUNT_ID) {
        const char *actions[5] = {"CAP", "RESET", "KHOA", "MO", "XOA"};
        accountAction(actions[id - GRANT_ID]);
        return;
    }
    if (id == HISTORY_ID) {
        changeTab(HISTORY);
        return;
    }
    if (id == EXPIRY_ID) {
        changeTab(LEASE);
        SetWindowTextA(search, "het han");
        refresh();
        return;
    }
    if (id == PERIOD_ID) {
        periodForm();
        return;
    }
    if (id == SETTLE_ID) {
        settlement(false);
        return;
    }
    if (id == CHECKOUT_ID) {
        settlement(true);
        return;
    }
    if (id == IMPORT_ID || id == PACK_ID) {
        if (role != "LANDLORD") {
            WindowTools::result(window, false, "Chi chu tro duoc nhap/xuat bo du lieu he thong.");
            return;
        }
        std::string file = WindowTools::chooseFile(window, id == PACK_ID, "rooms.txt");
        if (file.empty())
            return;
        std::string folder = WindowTools::folderOf(file);
        if (WindowTools::sameFolder(folder, data.directory())) {
            WindowTools::result(window, false, "Hay chon thu muc khac thu muc Data dang su dung.");
            return;
        }
        std::string msg;
        bool ok = false;
        if (id == IMPORT_ID) {
            if (!data.inspectImport(actor, folder, msg)) {
                WindowTools::result(window, false, msg);
                return;
            }
            if (!WindowTools::confirm(window, msg))
                return;
            ok = data.importData(actor, folder, msg);
        } else {
            if (!WindowTools::confirm(
                    window, "Xuat/ghi de bo 5 file rooms, people, contracts, invoices, stays vao:\r\n" +
                                folder +
                                "\r\nBo he thong co mat khau tai khoan, chi chu tro duoc thuc hien."))
                return;
            ok = data.exportData(actor, folder, msg);
        }
        WindowTools::result(window, ok, msg);
        if (ok) {
            clear();
            refresh();
        }
        return;
    }
    if (id == EXPORT_ID) {
        std::string file = WindowTools::chooseFile(window, true, "report.txt");
        if (file.empty())
            return;
        if (WindowTools::sameFolder(WindowTools::folderOf(file), data.directory())) {
            WindowTools::result(window, false,
                                "Luu bao cao o thu muc khac Data de tranh de len file he thong.");
            return;
        }
        std::string msg;
        bool ok = false;
        if (current == ROOM)
            ok = rooms.exportList(actor, role == "TENANT", file, key(), archived(), msg);
        else if (current == PERSON || current == MANAGER)
            ok = people.exportList(actor, current == MANAGER, file, key(), archived(), msg);
        else if (current == BILL)
            ok = bills.exportList(actor, file, key(), msg);
        else
            ok = leases.exportList(actor, file, key(), current == HISTORY, msg);
        WindowTools::result(window, ok, msg);
    }
}
LRESULT CALLBACK MainWindow::proc(HWND hwnd, UINT message, WPARAM w, LPARAM l) {
    MainWindow *self = reinterpret_cast<MainWindow *>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        CREATESTRUCTA *info = reinterpret_cast<CREATESTRUCTA *>(l);
        self = static_cast<MainWindow *>(info->lpCreateParams);
        self->window = hwnd;
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    }
    if (!self)
        return DefWindowProcA(hwnd, message, w, l);
    switch (message) {
    case WM_CREATE:
        if (!self->controls())
            return -1;
        return 0;
    case WM_GETMINMAXINFO: {
        MINMAXINFO *m = reinterpret_cast<MINMAXINFO *>(l);
        m->ptMinTrackSize.x = 960;
        m->ptMinTrackSize.y = 620;
        return 0;
    }
    case WM_SIZE:
        self->layout();
        return 0;
    case WM_COMMAND: {
        int id = LOWORD(w);
        if (id >= TAB_ID && id < TAB_ID + self->tabCount)
            self->changeTab(self->tabIds[id - TAB_ID]);
        else if (id >= BUTTON_ID && id < BUTTON_ID + self->buttonCount)
            self->action(id - BUTTON_ID);
        else if (id == CAP_ID)
            self->accountAction("CAP");
        else if (id == LOGOUT_ID)
            DestroyWindow(hwnd);
        else if (id == FIND_ID || id == ARCHIVE_ID || (id == SORT_ID && HIWORD(w) == CBN_SELCHANGE)) {
            self->clear();
            self->refresh();
        } else if (id >= IMPORT_ID && id <= MONTH_ID)
            self->menuAction(id);
        return 0;
    }
    case WM_NOTIFY: {
        NMHDR *n = reinterpret_cast<NMHDR *>(l);
        if (n->hwndFrom == self->list) {
            if (n->code == NM_CLICK)
                self->fillSelected();
            else if (n->code == NM_DBLCLK)
                self->details();
            else if (n->code == LVN_ITEMCHANGED) {
                NMLISTVIEW *row = reinterpret_cast<NMLISTVIEW *>(l);
                if (row->uNewState & LVIS_SELECTED)
                    self->fillSelected();
            }
        }
        return 0;
    }
    case WM_CLOSE:
        DestroyWindow(self->login);
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (IsWindow(self->login)) {
            ShowWindow(self->login, SW_SHOW);
            SetForegroundWindow(self->login);
            SendMessageA(self->login, WM_APP + 1, 0, 0);
        }
        return 0;
    case WM_NCDESTROY:
        if (self->font)
            DeleteObject(self->font);
        self->font = 0;
        self->window = 0;
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, 0);
        break;
    }
    return DefWindowProcA(hwnd, message, w, l);
}
