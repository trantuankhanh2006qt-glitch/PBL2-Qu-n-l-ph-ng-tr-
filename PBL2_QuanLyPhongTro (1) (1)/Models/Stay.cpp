#include "Stay.h"
Stay::Stay(const std::string &maLuuTru, const std::string &maKhach, const std::string &maPhong,
           const std::string &maHopDong, const std::string &ngayVao, const std::string &ngayRa)
    : maLuuTru(maLuuTru), maKhach(maKhach), maPhong(maPhong), maHopDong(maHopDong), ngayVao(ngayVao),
      ngayRa(ngayRa) {}
std::string Stay::getMaLuuTru() const {
    return maLuuTru;
}
void Stay::setMaLuuTru(const std::string &giaTri) {
    maLuuTru = giaTri;
}
std::string Stay::getMaKhach() const {
    return maKhach;
}
void Stay::setMaKhach(const std::string &giaTri) {
    maKhach = giaTri;
}
std::string Stay::getMaPhong() const {
    return maPhong;
}
void Stay::setMaPhong(const std::string &giaTri) {
    maPhong = giaTri;
}
std::string Stay::getMaHopDong() const {
    return maHopDong;
}
void Stay::setMaHopDong(const std::string &giaTri) {
    maHopDong = giaTri;
}
std::string Stay::getNgayVao() const {
    return ngayVao;
}
void Stay::setNgayVao(const std::string &giaTri) {
    ngayVao = giaTri;
}
std::string Stay::getNgayRa() const {
    return ngayRa;
}
void Stay::setNgayRa(const std::string &giaTri) {
    ngayRa = giaTri;
}
