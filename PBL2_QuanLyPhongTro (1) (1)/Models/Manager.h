#ifndef MANAGER_H
#define MANAGER_H
#include "Person.h"
// Ke thua Person -> Manager.
class Manager : public Person {
  private:
    std::string khuVuc;

  public:
    Manager(const std::string &ma = "", const std::string &hoTen = "",
            const std::string &soDienThoai = "", const std::string &matKhau = "", bool hoatDong = true,
            const std::string &maNguoiTao = "", const std::string &ngaySinh = "",
            const std::string &gioiTinh = "", const std::string &cccd = "",
            const std::string &diaChi = "", const std::string &taiKhoan = "ChuaCap",
            const std::string &khuVuc = "");
    std::string getKhuVuc() const;
    void setKhuVuc(const std::string &giaTri);
    std::string getRole() const override;
    std::string hienThiThongTin() const override;
};
#endif
