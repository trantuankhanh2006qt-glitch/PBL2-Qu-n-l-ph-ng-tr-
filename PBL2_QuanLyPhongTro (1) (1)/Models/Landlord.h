#ifndef LANDLORD_H
#define LANDLORD_H
#include "Manager.h"
// Ke thua Person -> Manager -> Landlord.
class Landlord : public Manager {
  public:
    Landlord(const std::string &ma = "", const std::string &hoTen = "",
             const std::string &soDienThoai = "", const std::string &matKhau = "", bool hoatDong = true,
             const std::string &maNguoiTao = "", const std::string &ngaySinh = "",
             const std::string &gioiTinh = "", const std::string &cccd = "",
             const std::string &diaChi = "", const std::string &taiKhoan = "ChuaCap",
             const std::string &khuVuc = "");
    std::string getRole() const override;
    std::string hienThiThongTin() const override;
};
#endif
