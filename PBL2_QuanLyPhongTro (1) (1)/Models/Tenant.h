#ifndef TENANT_H
#define TENANT_H
#include "Person.h"
// Ke thua Person -> Tenant.
class Tenant : public Person {
  private:
    std::string maQuanLy;
    std::string phongCu; // Chi dung de chuyen file v1, khong ghi ra file v2.
  public:
    Tenant(const std::string &ma = "", const std::string &hoTen = "",
           const std::string &soDienThoai = "", const std::string &matKhau = "", bool hoatDong = true,
           const std::string &maNguoiTao = "", const std::string &ngaySinh = "",
           const std::string &gioiTinh = "", const std::string &cccd = "",
           const std::string &diaChi = "", const std::string &taiKhoan = "ChuaCap",
           const std::string &maQuanLy = "");
    std::string getMaQuanLy() const;
    void setMaQuanLy(const std::string &giaTri);
    std::string getPhongCu() const;
    void setPhongCu(const std::string &giaTri);
    std::string getRole() const override;
    std::string hienThiThongTin() const override;
};
#endif
