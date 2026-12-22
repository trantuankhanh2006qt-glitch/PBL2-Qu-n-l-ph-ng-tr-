#ifndef CONTRACT_H
#define CONTRACT_H
#include <string>
class Contract {
  private:
    std::string maHopDong;
    std::string maKhach;
    std::string maKhachGoc;
    std::string maPhong;
    std::string maNguoiLap;
    std::string ngayLap;
    std::string ngayBatDau;
    std::string ngayHetHan;
    long long tienCoc;
    long long giaThue;
    int hanThu;
    bool ketThuc;
    bool huy;
    std::string ngayTra;
    long long tienHoanCoc;
    long long tienKhauTru;
    long long tienHoanThue;
    std::string lyDo;
    std::string ghiChu;
    long long dienBanGiao = -1;
    long long nuocBanGiao = -1;

  public:
    bool daGhiChiSoBanGiao() const {
      return dienBanGiao >= 0 && nuocBanGiao >= 0;
}

    long long getDienBanGiao() const {
      return dienBanGiao;
}

    long long getNuocBanGiao() const {
      return nuocBanGiao;
}

  void setChiSoBanGiao(long long dien, long long nuoc) {
      dienBanGiao = dien;
      nuocBanGiao = nuoc;
}
    Contract(const std::string &maHopDong = "", const std::string &maKhach = "",
             const std::string &maKhachGoc = "", const std::string &maPhong = "",
             const std::string &maNguoiLap = "", const std::string &ngayLap = "",
             const std::string &ngayBatDau = "", const std::string &ngayHetHan = "",
             long long tienCoc = 0, long long giaThue = 0, int hanThu = 5, bool ketThuc = false,
             bool huy = false, const std::string &ngayTra = "", long long tienHoanCoc = 0,
             long long tienKhauTru = 0, long long tienHoanThue = 0, const std::string &lyDo = "",
             const std::string &ghiChu = "");
    std::string getMaHopDong() const;
    void setMaHopDong(const std::string &giaTri);
    std::string getMaKhach() const;
    void setMaKhach(const std::string &giaTri);
    std::string getMaKhachGoc() const;
    void setMaKhachGoc(const std::string &giaTri);
    std::string getMaPhong() const;
    void setMaPhong(const std::string &giaTri);
    std::string getMaNguoiLap() const;
    void setMaNguoiLap(const std::string &giaTri);
    std::string getNgayLap() const;
    void setNgayLap(const std::string &giaTri);
    std::string getNgayBatDau() const;
    void setNgayBatDau(const std::string &giaTri);
    std::string getNgayHetHan() const;
    void setNgayHetHan(const std::string &giaTri);
    long long getTienCoc() const;
    void setTienCoc(long long giaTri);
    long long getGiaThue() const;
    void setGiaThue(long long giaTri);
    int getHanThu() const;
    void setHanThu(int giaTri);
    bool getKetThuc() const;
    void setKetThuc(bool giaTri);
    bool getHuy() const;
    void setHuy(bool giaTri);
    std::string getNgayTra() const;
    void setNgayTra(const std::string &giaTri);
    long long getTienHoanCoc() const;
    void setTienHoanCoc(long long giaTri);
    long long getTienKhauTru() const;
    void setTienKhauTru(long long giaTri);
    long long getTienHoanThue() const;
    void setTienHoanThue(long long giaTri);
    std::string getLyDo() const;
    void setLyDo(const std::string &giaTri);
    std::string getGhiChu() const;
    void setGhiChu(const std::string &giaTri);
};
#endif
