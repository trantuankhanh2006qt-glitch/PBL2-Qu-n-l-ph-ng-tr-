#include "Room.h"
Room::Room(const std::string &maPhong, int tang, long long gia, const std::string &trangThai,
           const std::string &khuVuc, const std::string &diaChi, int sucChua, long long dienTich100,
           long long dienGoc, long long nuocGoc, long long giaDien, long long giaNuoc, bool suDung)
    : maPhong(maPhong), tang(tang), gia(gia), trangThai(trangThai), khuVuc(khuVuc), diaChi(diaChi),
      sucChua(sucChua), dienTich100(dienTich100), dienGoc(dienGoc), nuocGoc(nuocGoc), giaDien(giaDien),
      giaNuoc(giaNuoc), suDung(suDung) {}
std::string Room::getMaPhong() const {
    return maPhong;
}
void Room::setMaPhong(const std::string &giaTri) {
    maPhong = giaTri;
}
int Room::getTang() const {
    return tang;
}
void Room::setTang(int giaTri) {
    tang = giaTri;
}
long long Room::getGia() const {
    return gia;
}
void Room::setGia(long long giaTri) {
    gia = giaTri;
}
std::string Room::getTrangThai() const {
    return trangThai;
}
void Room::setTrangThai(const std::string &giaTri) {
    trangThai = giaTri;
}
std::string Room::getKhuVuc() const {
    return khuVuc;
}
void Room::setKhuVuc(const std::string &giaTri) {
    khuVuc = giaTri;
}
std::string Room::getDiaChi() const {
    return diaChi;
}
void Room::setDiaChi(const std::string &giaTri) {
    diaChi = giaTri;
}
int Room::getSucChua() const {
    return sucChua;
}
void Room::setSucChua(int giaTri) {
    sucChua = giaTri;
}
long long Room::getDienTich100() const {
    return dienTich100;
}
void Room::setDienTich100(long long giaTri) {
    dienTich100 = giaTri;
}
long long Room::getDienGoc() const {
    return dienGoc;
}
void Room::setDienGoc(long long giaTri) {
    dienGoc = giaTri;
}
long long Room::getNuocGoc() const {
    return nuocGoc;
}
void Room::setNuocGoc(long long giaTri) {
    nuocGoc = giaTri;
}
long long Room::getGiaDien() const {
    return giaDien;
}
void Room::setGiaDien(long long giaTri) {
    giaDien = giaTri;
}
long long Room::getGiaNuoc() const {
    return giaNuoc;
}
void Room::setGiaNuoc(long long giaTri) {
    giaNuoc = giaTri;
}
bool Room::getSuDung() const {
    return suDung;
}
void Room::setSuDung(bool giaTri) {
    suDung = giaTri;
}
