#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H
#include <windows.h>
#include <commctrl.h>
#include <string>
#include "../BLL/RoomBLL.h"
#include "../BLL/PersonBLL.h"
#include "../BLL/ContractBLL.h"
#include "../BLL/InvoiceBLL.h"
class MainWindow {
  private:
    HINSTANCE app;
    HWND window, login, list, report, title, logout, search, find, sortBox, archiveBox, capTaiKhoan;
    HWND tabs[5], labels[6], edits[6], buttons[5];
    HFONT font;
    DataStore &data;
    RoomBLL rooms;
    PersonBLL people;
    ContractBLL leases;
    InvoiceBLL bills;
    std::string actor, role;
    int current, tabCount, tabIds[5], fieldCount, buttonCount;
    bool readOnly, withReport, reportYear;
    bool controls();
    void layout();
    void changeTab(int id);
    void refresh();
    void clear();
    void loadRooms();
    void loadPeople();
    void loadLeases();
    void loadInvoices();
    void loadMine();
    void loadStays();
    void loadReport();
    void fillSelected();
    void details();
    void action(int index);
    void menuAction(int id);
    void roomForm(bool create);
    bool personForm(bool managers, bool create, std::string &newId);
    void contractForm(bool create, const std::string &room = "");
    void invoiceForm(bool create, const std::string &room = "", const std::string &period = "");
    void settlement(bool close);
    void accountAction(const std::string &operation);
    void selfForm();
    void passwordForm();
    void periodForm();
    std::string selected() const;
    void chonMa(const std::string &ma);
    std::string key() const;
    int sorting() const;
    bool archived() const;
    void setFields(const char *names[], int count);
    void setButtons(const char *names[], int count);
    static void columns(HWND table, const char *names[], const int widths[], int count);
    static void row(HWND table, int index, const std::string values[], int count);
    static LRESULT CALLBACK proc(HWND, UINT, WPARAM, LPARAM);

  public:
    MainWindow(HINSTANCE app, DataStore &data);
    bool mo(const std::string &actor, const std::string &role, HWND login);
    HWND getHandle() const;
    static std::string ngayHienTai();
};
#endif
