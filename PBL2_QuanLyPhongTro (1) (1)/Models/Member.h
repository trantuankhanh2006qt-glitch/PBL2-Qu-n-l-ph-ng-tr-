#ifndef MEMBER_H
#define MEMBER_H
#include <string>
class Member {
  private:
    std::string maKhach;
    std::string hoTen;
    std::string soDienThoai;

  public:
    Member(const std::string &maKhach = "", const std::string &hoTen = "",
           const std::string &soDienThoai = "");
    std::string getMaKhach() const;
    void setMaKhach(const std::string &giaTri);
    std::string getHoTen() const;
    void setHoTen(const std::string &giaTri);
    std::string getSoDienThoai() const;
    void setSoDienThoai(const std::string &giaTri);
};
#endif
