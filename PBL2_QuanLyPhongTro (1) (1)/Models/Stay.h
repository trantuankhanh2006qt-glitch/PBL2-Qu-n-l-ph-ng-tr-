#ifndef STAY_H
#define STAY_H
#include <string>
class Stay {
  private:
    std::string maLuuTru;
    std::string maKhach;
    std::string maPhong;
    std::string maHopDong;
    std::string ngayVao;
    std::string ngayRa;

  public:
    Stay(const std::string &maLuuTru = "", const std::string &maKhach = "",
         const std::string &maPhong = "", const std::string &maHopDong = "",
         const std::string &ngayVao = "", const std::string &ngayRa = "");
    std::string getMaLuuTru() const;
    void setMaLuuTru(const std::string &giaTri);
    std::string getMaKhach() const;
    void setMaKhach(const std::string &giaTri);
    std::string getMaPhong() const;
    void setMaPhong(const std::string &giaTri);
    std::string getMaHopDong() const;
    void setMaHopDong(const std::string &giaTri);
    std::string getNgayVao() const;
    void setNgayVao(const std::string &giaTri);
    std::string getNgayRa() const;
    void setNgayRa(const std::string &giaTri);
};
#endif
