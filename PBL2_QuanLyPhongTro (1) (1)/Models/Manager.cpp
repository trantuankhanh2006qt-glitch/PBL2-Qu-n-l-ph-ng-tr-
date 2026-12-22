#include "Manager.h"
Manager::Manager(const std::string &ma, const std::string &hoTen, const std::string &soDienThoai,
                 const std::string &matKhau, bool hoatDong, const std::string &maNguoiTao,
                 const std::string &ngaySinh, const std::string &gioiTinh, const std::string &cccd,
                 const std::string &diaChi, const std::string &taiKhoan, const std::string &khuVuc)
    : Person(ma, hoTen, soDienThoai, matKhau, hoatDong, maNguoiTao, ngaySinh, gioiTinh, cccd, diaChi,
             taiKhoan),
      khuVuc(khuVuc) {}
std::string Manager::getKhuVuc() const {
    return khuVuc;
}
void Manager::setKhuVuc(const std::string &giaTri) {
    khuVuc = giaTri;
}
std::string Manager::getRole() const {
    return "MANAGER";
}
std::string Manager::hienThiThongTin() const {
    return getMa() + " - " + getHoTen() + " - " + getSoDienThoai();
}
