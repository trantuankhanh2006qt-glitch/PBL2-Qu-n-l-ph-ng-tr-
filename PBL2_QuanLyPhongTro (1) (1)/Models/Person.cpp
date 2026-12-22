#include "Person.h"
Person::Person(const std::string &ma, const std::string &hoTen, const std::string &soDienThoai,
               const std::string &matKhau, bool hoatDong, const std::string &maNguoiTao,
               const std::string &ngaySinh, const std::string &gioiTinh, const std::string &cccd,
               const std::string &diaChi, const std::string &taiKhoan)
    : ma(ma), hoTen(hoTen), soDienThoai(soDienThoai), matKhau(matKhau), hoatDong(hoatDong),
      maNguoiTao(maNguoiTao), ngaySinh(ngaySinh), gioiTinh(gioiTinh), cccd(cccd), diaChi(diaChi),
      taiKhoan(taiKhoan) {}
// Destructor ao de delete Person* giai phong dung lop con.
Person::~Person() {}
std::string Person::getMa() const {
    return ma;
}
std::string Person::getHoTen() const {
    return hoTen;
}
void Person::setHoTen(const std::string &giaTri) {
    hoTen = giaTri;
}
std::string Person::getSoDienThoai() const {
    return soDienThoai;
}
void Person::setSoDienThoai(const std::string &giaTri) {
    soDienThoai = giaTri;
}
std::string Person::getMatKhau() const {
    return matKhau;
}
void Person::setMatKhau(const std::string &giaTri) {
    matKhau = giaTri;
}
bool Person::getHoatDong() const {
    return hoatDong;
}
void Person::setHoatDong(bool giaTri) {
    hoatDong = giaTri;
}
std::string Person::getMaNguoiTao() const {
    return maNguoiTao;
}
std::string Person::getNgaySinh() const {
    return ngaySinh;
}
void Person::setNgaySinh(const std::string &giaTri) {
    ngaySinh = giaTri;
}
std::string Person::getGioiTinh() const {
    return gioiTinh;
}
void Person::setGioiTinh(const std::string &giaTri) {
    gioiTinh = giaTri;
}
std::string Person::getCccd() const {
    return cccd;
}
void Person::setCccd(const std::string &giaTri) {
    cccd = giaTri;
}
std::string Person::getDiaChi() const {
    return diaChi;
}
void Person::setDiaChi(const std::string &giaTri) {
    diaChi = giaTri;
}
std::string Person::getTaiKhoan() const {
    return taiKhoan;
}
void Person::setTaiKhoan(const std::string &giaTri) {
    taiKhoan = giaTri;
}
