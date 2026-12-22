#include "Report.h"
Report::Report(const std::string &thang, int soHoaDon, long long doanhThu, long long hoanThue,
               long long conNo, long long thuRong)
    : thang(thang), soHoaDon(soHoaDon), doanhThu(doanhThu), hoanThue(hoanThue), conNo(conNo),
      thuRong(thuRong) {}
std::string Report::getThang() const {
    return thang;
}
void Report::setThang(const std::string &giaTri) {
    thang = giaTri;
}
int Report::getSoHoaDon() const {
    return soHoaDon;
}
void Report::setSoHoaDon(int giaTri) {
    soHoaDon = giaTri;
}
long long Report::getDoanhThu() const {
    return doanhThu;
}
void Report::setDoanhThu(long long giaTri) {
    doanhThu = giaTri;
}
long long Report::getHoanThue() const {
    return hoanThue;
}
void Report::setHoanThue(long long giaTri) {
    hoanThue = giaTri;
}
long long Report::getConNo() const {
    return conNo;
}
void Report::setConNo(long long giaTri) {
    conNo = giaTri;
}
long long Report::getThuRong() const {
    return thuRong;
}
void Report::setThuRong(long long giaTri) {
    thuRong = giaTri;
}
