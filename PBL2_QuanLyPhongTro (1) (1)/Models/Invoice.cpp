#include "Invoice.h"
Invoice::Invoice(const std::string &maHoaDon, const std::string &maHopDong, const std::string &ky,
                 const std::string &maNguoiLap, long long dienCu, long long dienMoi, long long nuocCu,
                 long long nuocMoi, long long giaDien, long long giaNuoc, long long tienPhong,
                 long long phiDichVu, long long tongTien, bool daThanhToan,
                 const std::string &ngayThanhToan, const std::string &maNguoiThu,
                 const std::string &loai, const std::string &tuNgay, const std::string &denNgay,
                 const std::string &ngayChot, const std::string &hanThanhToan,
                 const std::string &maTruoc)
    : maHoaDon(maHoaDon), maHopDong(maHopDong), ky(ky), maNguoiLap(maNguoiLap), dienCu(dienCu),
      dienMoi(dienMoi), nuocCu(nuocCu), nuocMoi(nuocMoi), giaDien(giaDien), giaNuoc(giaNuoc),
      tienPhong(tienPhong), phiDichVu(phiDichVu), tongTien(tongTien), daThanhToan(daThanhToan),
      ngayThanhToan(ngayThanhToan), maNguoiThu(maNguoiThu), loai(loai), tuNgay(tuNgay), denNgay(denNgay),
      ngayChot(ngayChot), hanThanhToan(hanThanhToan), maTruoc(maTruoc) {}
std::string Invoice::getMaHoaDon() const {
    return maHoaDon;
}
void Invoice::setMaHoaDon(const std::string &giaTri) {
    maHoaDon = giaTri;
}
std::string Invoice::getMaHopDong() const {
    return maHopDong;
}
void Invoice::setMaHopDong(const std::string &giaTri) {
    maHopDong = giaTri;
}
std::string Invoice::getKy() const {
    return ky;
}
void Invoice::setKy(const std::string &giaTri) {
    ky = giaTri;
}
std::string Invoice::getMaNguoiLap() const {
    return maNguoiLap;
}
void Invoice::setMaNguoiLap(const std::string &giaTri) {
    maNguoiLap = giaTri;
}
long long Invoice::getDienCu() const {
    return dienCu;
}
void Invoice::setDienCu(long long giaTri) {
    dienCu = giaTri;
}
long long Invoice::getDienMoi() const {
    return dienMoi;
}
void Invoice::setDienMoi(long long giaTri) {
    dienMoi = giaTri;
}
long long Invoice::getNuocCu() const {
    return nuocCu;
}
void Invoice::setNuocCu(long long giaTri) {
    nuocCu = giaTri;
}
long long Invoice::getNuocMoi() const {
    return nuocMoi;
}
void Invoice::setNuocMoi(long long giaTri) {
    nuocMoi = giaTri;
}
long long Invoice::getGiaDien() const {
    return giaDien;
}
void Invoice::setGiaDien(long long giaTri) {
    giaDien = giaTri;
}
long long Invoice::getGiaNuoc() const {
    return giaNuoc;
}
void Invoice::setGiaNuoc(long long giaTri) {
    giaNuoc = giaTri;
}
long long Invoice::getTienPhong() const {
    return tienPhong;
}
void Invoice::setTienPhong(long long giaTri) {
    tienPhong = giaTri;
}
long long Invoice::getPhiDichVu() const {
    return phiDichVu;
}
void Invoice::setPhiDichVu(long long giaTri) {
    phiDichVu = giaTri;
}
long long Invoice::getTongTien() const {
    return tongTien;
}
void Invoice::setTongTien(long long giaTri) {
    tongTien = giaTri;
}
bool Invoice::getDaThanhToan() const {
    return daThanhToan;
}
void Invoice::setDaThanhToan(bool giaTri) {
    daThanhToan = giaTri;
}
std::string Invoice::getNgayThanhToan() const {
    return ngayThanhToan;
}
void Invoice::setNgayThanhToan(const std::string &giaTri) {
    ngayThanhToan = giaTri;
}
std::string Invoice::getMaNguoiThu() const {
    return maNguoiThu;
}
void Invoice::setMaNguoiThu(const std::string &giaTri) {
    maNguoiThu = giaTri;
}
std::string Invoice::getLoai() const {
    return loai;
}
void Invoice::setLoai(const std::string &giaTri) {
    loai = giaTri;
}
std::string Invoice::getTuNgay() const {
    return tuNgay;
}
void Invoice::setTuNgay(const std::string &giaTri) {
    tuNgay = giaTri;
}
std::string Invoice::getDenNgay() const {
    return denNgay;
}
void Invoice::setDenNgay(const std::string &giaTri) {
    denNgay = giaTri;
}
std::string Invoice::getNgayChot() const {
    return ngayChot;
}
void Invoice::setNgayChot(const std::string &giaTri) {
    ngayChot = giaTri;
}
std::string Invoice::getHanThanhToan() const {
    return hanThanhToan;
}
void Invoice::setHanThanhToan(const std::string &giaTri) {
    hanThanhToan = giaTri;
}
std::string Invoice::getMaTruoc() const {
    return maTruoc;
}
void Invoice::setMaTruoc(const std::string &giaTri) {
    maTruoc = giaTri;
}
