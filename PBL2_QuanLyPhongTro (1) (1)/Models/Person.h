#ifndef PERSON_H
#define PERSON_H
#include <string>
class Person {
  private:
    std::string ma;
    std::string hoTen;
    std::string soDienThoai;
    std::string matKhau;
    bool hoatDong;
    std::string maNguoiTao;
    std::string ngaySinh;
    std::string gioiTinh;
    std::string cccd;
    std::string diaChi;
    std::string taiKhoan;

  public:
    Person(const std::string &ma = "", const std::string &hoTen = "",
           const std::string &soDienThoai = "", const std::string &matKhau = "", bool hoatDong = true,
           const std::string &maNguoiTao = "", const std::string &ngaySinh = "",
           const std::string &gioiTinh = "", const std::string &cccd = "",
           const std::string &diaChi = "", const std::string &taiKhoan = "ChuaCap");
    virtual ~Person();
    std::string getMa() const;
    std::string getHoTen() const;
    void setHoTen(const std::string &giaTri);
    std::string getSoDienThoai() const;
    void setSoDienThoai(const std::string &giaTri);
    std::string getMatKhau() const;
    void setMatKhau(const std::string &giaTri);
    bool getHoatDong() const;
    void setHoatDong(bool giaTri);
    std::string getMaNguoiTao() const;
    std::string getNgaySinh() const;
    void setNgaySinh(const std::string &giaTri);
    std::string getGioiTinh() const;
    void setGioiTinh(const std::string &giaTri);
    std::string getCccd() const;
    void setCccd(const std::string &giaTri);
    std::string getDiaChi() const;
    void setDiaChi(const std::string &giaTri);
    std::string getTaiKhoan() const;
    void setTaiKhoan(const std::string &giaTri);
    // Truu tuong va da hinh: ham tra chuoi, UI moi hien thi.
    virtual std::string getRole() const = 0;
    virtual std::string hienThiThongTin() const = 0;
};
#endif
