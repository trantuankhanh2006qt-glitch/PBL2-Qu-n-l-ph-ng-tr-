#ifndef INVOICE_H
#define INVOICE_H
#include <string>
class Invoice {
  private:
    std::string maHoaDon;
    std::string maHopDong;
    std::string ky;
    std::string maNguoiLap;
    long long dienCu;
    long long dienMoi;
    long long nuocCu;
    long long nuocMoi;
    long long giaDien;
    long long giaNuoc;
    long long tienPhong;
    long long phiDichVu;
    long long tongTien;
    bool daThanhToan;
    std::string ngayThanhToan;
    std::string maNguoiThu;
    std::string loai;
    std::string tuNgay;
    std::string denNgay;
    std::string ngayChot;
    std::string hanThanhToan;
    std::string maTruoc;

  public:
    Invoice(const std::string &maHoaDon = "", const std::string &maHopDong = "",
            const std::string &ky = "", const std::string &maNguoiLap = "", long long dienCu = 0,
            long long dienMoi = 0, long long nuocCu = 0, long long nuocMoi = 0, long long giaDien = 0,
            long long giaNuoc = 0, long long tienPhong = 0, long long phiDichVu = 0,
            long long tongTien = 0, bool daThanhToan = false, const std::string &ngayThanhToan = "",
            const std::string &maNguoiThu = "", const std::string &loai = "THANG",
            const std::string &tuNgay = "", const std::string &denNgay = "",
            const std::string &ngayChot = "", const std::string &hanThanhToan = "",
            const std::string &maTruoc = "");
    std::string getMaHoaDon() const;
    void setMaHoaDon(const std::string &giaTri);
    std::string getMaHopDong() const;
    void setMaHopDong(const std::string &giaTri);
    std::string getKy() const;
    void setKy(const std::string &giaTri);
    std::string getMaNguoiLap() const;
    void setMaNguoiLap(const std::string &giaTri);
    long long getDienCu() const;
    void setDienCu(long long giaTri);
    long long getDienMoi() const;
    void setDienMoi(long long giaTri);
    long long getNuocCu() const;
    void setNuocCu(long long giaTri);
    long long getNuocMoi() const;
    void setNuocMoi(long long giaTri);
    long long getGiaDien() const;
    void setGiaDien(long long giaTri);
    long long getGiaNuoc() const;
    void setGiaNuoc(long long giaTri);
    long long getTienPhong() const;
    void setTienPhong(long long giaTri);
    long long getPhiDichVu() const;
    void setPhiDichVu(long long giaTri);
    long long getTongTien() const;
    void setTongTien(long long giaTri);
    bool getDaThanhToan() const;
    void setDaThanhToan(bool giaTri);
    std::string getNgayThanhToan() const;
    void setNgayThanhToan(const std::string &giaTri);
    std::string getMaNguoiThu() const;
    void setMaNguoiThu(const std::string &giaTri);
    std::string getLoai() const;
    void setLoai(const std::string &giaTri);
    std::string getTuNgay() const;
    void setTuNgay(const std::string &giaTri);
    std::string getDenNgay() const;
    void setDenNgay(const std::string &giaTri);
    std::string getNgayChot() const;
    void setNgayChot(const std::string &giaTri);
    std::string getHanThanhToan() const;
    void setHanThanhToan(const std::string &giaTri);
    std::string getMaTruoc() const;
    void setMaTruoc(const std::string &giaTri);
};
#endif
