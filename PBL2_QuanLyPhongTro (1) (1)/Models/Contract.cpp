#include "Contract.h"
Contract::Contract(const std::string &maHopDong, const std::string &maKhach,
                   const std::string &maKhachGoc, const std::string &maPhong,
                   const std::string &maNguoiLap, const std::string &ngayLap,
                   const std::string &ngayBatDau, const std::string &ngayHetHan, long long tienCoc,
                   long long giaThue, int hanThu, bool ketThuc, bool huy, const std::string &ngayTra,
                   long long tienHoanCoc, long long tienKhauTru, long long tienHoanThue,
                   const std::string &lyDo, const std::string &ghiChu)
    : maHopDong(maHopDong), maKhach(maKhach), maKhachGoc(maKhachGoc), maPhong(maPhong),
      maNguoiLap(maNguoiLap), ngayLap(ngayLap), ngayBatDau(ngayBatDau), ngayHetHan(ngayHetHan),
      tienCoc(tienCoc), giaThue(giaThue), hanThu(hanThu), ketThuc(ketThuc), huy(huy), ngayTra(ngayTra),
      tienHoanCoc(tienHoanCoc), tienKhauTru(tienKhauTru), tienHoanThue(tienHoanThue), lyDo(lyDo),
      ghiChu(ghiChu) {}
std::string Contract::getMaHopDong() const {
    return maHopDong;
}
void Contract::setMaHopDong(const std::string &giaTri) {
    maHopDong = giaTri;
}
std::string Contract::getMaKhach() const {
    return maKhach;
}
void Contract::setMaKhach(const std::string &giaTri) {
    maKhach = giaTri;
}
std::string Contract::getMaKhachGoc() const {
    return maKhachGoc;
}
void Contract::setMaKhachGoc(const std::string &giaTri) {
    maKhachGoc = giaTri;
}
std::string Contract::getMaPhong() const {
    return maPhong;
}
void Contract::setMaPhong(const std::string &giaTri) {
    maPhong = giaTri;
}
std::string Contract::getMaNguoiLap() const {
    return maNguoiLap;
}
void Contract::setMaNguoiLap(const std::string &giaTri) {
    maNguoiLap = giaTri;
}
std::string Contract::getNgayLap() const {
    return ngayLap;
}
void Contract::setNgayLap(const std::string &giaTri) {
    ngayLap = giaTri;
}
std::string Contract::getNgayBatDau() const {
    return ngayBatDau;
}
void Contract::setNgayBatDau(const std::string &giaTri) {
    ngayBatDau = giaTri;
}
std::string Contract::getNgayHetHan() const {
    return ngayHetHan;
}
void Contract::setNgayHetHan(const std::string &giaTri) {
    ngayHetHan = giaTri;
}
long long Contract::getTienCoc() const {
    return tienCoc;
}
void Contract::setTienCoc(long long giaTri) {
    tienCoc = giaTri;
}
long long Contract::getGiaThue() const {
    return giaThue;
}
void Contract::setGiaThue(long long giaTri) {
    giaThue = giaTri;
}
int Contract::getHanThu() const {
    return hanThu;
}
void Contract::setHanThu(int giaTri) {
    hanThu = giaTri;
}
bool Contract::getKetThuc() const {
    return ketThuc;
}
void Contract::setKetThuc(bool giaTri) {
    ketThuc = giaTri;
}
bool Contract::getHuy() const {
    return huy;
}
void Contract::setHuy(bool giaTri) {
    huy = giaTri;
}
std::string Contract::getNgayTra() const {
    return ngayTra;
}
void Contract::setNgayTra(const std::string &giaTri) {
    ngayTra = giaTri;
}
long long Contract::getTienHoanCoc() const {
    return tienHoanCoc;
}
void Contract::setTienHoanCoc(long long giaTri) {
    tienHoanCoc = giaTri;
}
long long Contract::getTienKhauTru() const {
    return tienKhauTru;
}
void Contract::setTienKhauTru(long long giaTri) {
    tienKhauTru = giaTri;
}
long long Contract::getTienHoanThue() const {
    return tienHoanThue;
}
void Contract::setTienHoanThue(long long giaTri) {
    tienHoanThue = giaTri;
}
std::string Contract::getLyDo() const {
    return lyDo;
}
void Contract::setLyDo(const std::string &giaTri) {
    lyDo = giaTri;
}
std::string Contract::getGhiChu() const {
    return ghiChu;
}
void Contract::setGhiChu(const std::string &giaTri) {
    ghiChu = giaTri;
}
