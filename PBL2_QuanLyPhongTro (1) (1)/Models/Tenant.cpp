#include "Tenant.h"
Tenant::Tenant(const std::string &ma, const std::string &hoTen, const std::string &soDienThoai,
               const std::string &matKhau, bool hoatDong, const std::string &maNguoiTao,
               const std::string &ngaySinh, const std::string &gioiTinh, const std::string &cccd,
               const std::string &diaChi, const std::string &taiKhoan, const std::string &maQuanLy)
    : Person(ma, hoTen, soDienThoai, matKhau, hoatDong, maNguoiTao, ngaySinh, gioiTinh, cccd, diaChi,
             taiKhoan),
      maQuanLy(maQuanLy) {}
std::string Tenant::getMaQuanLy() const {
    return maQuanLy;
}
void Tenant::setMaQuanLy(const std::string &giaTri) {
    maQuanLy = giaTri;
}
std::string Tenant::getPhongCu() const {
    return phongCu;
}
void Tenant::setPhongCu(const std::string &giaTri) {
    phongCu = giaTri;
}
std::string Tenant::getRole() const {
    return "TENANT";
}
std::string Tenant::hienThiThongTin() const {
    return getMa() + " - " + getHoTen() + " - " + getSoDienThoai();
}
