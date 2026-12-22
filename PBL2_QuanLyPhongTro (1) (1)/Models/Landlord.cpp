#include "Landlord.h"
Landlord::Landlord(const std::string &ma, const std::string &hoTen, const std::string &soDienThoai,
                   const std::string &matKhau, bool hoatDong, const std::string &maNguoiTao,
                   const std::string &ngaySinh, const std::string &gioiTinh, const std::string &cccd,
                   const std::string &diaChi, const std::string &taiKhoan, const std::string &khuVuc)
    : Manager(ma, hoTen, soDienThoai, matKhau, hoatDong, maNguoiTao, ngaySinh, gioiTinh, cccd, diaChi,
              taiKhoan, khuVuc) {}
std::string Landlord::getRole() const {
    return "LANDLORD";
}
std::string Landlord::hienThiThongTin() const {
    return getMa() + " - " + getHoTen() + " - " + getSoDienThoai();
}
