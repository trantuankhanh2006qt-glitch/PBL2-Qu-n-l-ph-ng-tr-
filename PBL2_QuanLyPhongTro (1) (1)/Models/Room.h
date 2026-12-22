#ifndef ROOM_H
#define ROOM_H
#include <string>
#include <map>
#include <utility>
class Room {
  private:
    std::map<std::string, std::pair<long long, long long>> giaTruocKhiDoi;
    std::string maPhong;
    int tang;
    long long gia;
    std::string trangThai;
    std::string khuVuc;
    std::string diaChi;
    int sucChua;
    long long dienTich100;
    long long dienGoc;
    long long nuocGoc;
    long long giaDien;
    long long giaNuoc;
    bool suDung;

  public:
    const std::map<std::string, std::pair<long long, long long>>&
    getLichSuGia() const {
        return giaTruocKhiDoi;
    }

    bool themMocGiaCu(const std::string &ky, long long dien, long long nuoc) {
        return giaTruocKhiDoi.emplace(ky, std::make_pair(dien, nuoc)).second;
    }

    std::pair<long long, long long> giaTheoKy(const std::string &ky) const {
        auto moc = giaTruocKhiDoi.upper_bound(ky);

        if (moc != giaTruocKhiDoi.end()) {
            return moc->second;
        }

        return std::make_pair(getGiaDien(), getGiaNuoc());
    }
    Room(const std::string &maPhong = "", int tang = 0, long long gia = 0,
         const std::string &trangThai = "Trong", const std::string &khuVuc = "",
         const std::string &diaChi = "", int sucChua = 0, long long dienTich100 = 0,
         long long dienGoc = 0, long long nuocGoc = 0, long long giaDien = 3500,
         long long giaNuoc = 15000, bool suDung = true);
    std::string getMaPhong() const;
    void setMaPhong(const std::string &giaTri);
    int getTang() const;
    void setTang(int giaTri);
    long long getGia() const;
    void setGia(long long giaTri);
    std::string getTrangThai() const;
    void setTrangThai(const std::string &giaTri);
    std::string getKhuVuc() const;
    void setKhuVuc(const std::string &giaTri);
    std::string getDiaChi() const;
    void setDiaChi(const std::string &giaTri);
    int getSucChua() const;
    void setSucChua(int giaTri);
    long long getDienTich100() const;
    void setDienTich100(long long giaTri);
    long long getDienGoc() const;
    void setDienGoc(long long giaTri);
    long long getNuocGoc() const;
    void setNuocGoc(long long giaTri);
    long long getGiaDien() const;
    void setGiaDien(long long giaTri);
    long long getGiaNuoc() const;
    void setGiaNuoc(long long giaTri);
    bool getSuDung() const;
    void setSuDung(bool giaTri);
};
#endif
