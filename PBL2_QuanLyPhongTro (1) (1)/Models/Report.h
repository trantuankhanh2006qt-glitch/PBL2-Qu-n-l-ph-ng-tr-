#ifndef REPORT_H
#define REPORT_H
#include <string>
class Report {
  private:
    std::string thang;
    int soHoaDon;
    long long doanhThu;
    long long hoanThue;
    long long conNo;
    long long thuRong;

  public:
    Report(const std::string &thang = "", int soHoaDon = 0, long long doanhThu = 0,
           long long hoanThue = 0, long long conNo = 0, long long thuRong = 0);
    std::string getThang() const;
    void setThang(const std::string &giaTri);
    int getSoHoaDon() const;
    void setSoHoaDon(int giaTri);
    long long getDoanhThu() const;
    void setDoanhThu(long long giaTri);
    long long getHoanThue() const;
    void setHoanThue(long long giaTri);
    long long getConNo() const;
    void setConNo(long long giaTri);
    long long getThuRong() const;
    void setThuRong(long long giaTri);
};
#endif
