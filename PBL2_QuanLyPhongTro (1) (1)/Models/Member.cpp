#include "Member.h"
Member::Member(const std::string &maKhach, const std::string &hoTen, const std::string &soDienThoai)
    : maKhach(maKhach), hoTen(hoTen), soDienThoai(soDienThoai) {}
std::string Member::getMaKhach() const {
    return maKhach;
}
void Member::setMaKhach(const std::string &giaTri) {
    maKhach = giaTri;
}
std::string Member::getHoTen() const {
    return hoTen;
}
void Member::setHoTen(const std::string &giaTri) {
    hoTen = giaTri;
}
std::string Member::getSoDienThoai() const {
    return soDienThoai;
}
void Member::setSoDienThoai(const std::string &giaTri) {
    soDienThoai = giaTri;
}
