#include "ContractDAL.h"
#include "FileText.h"
#include <fstream>
ContractDAL::ContractDAL(const std::string &thuMuc) : thuMuc(thuMuc) {}
bool ContractDAL::load(LinkedList<Contract> &ds, std::string &loi, const std::string &duoi,
                       bool *cu) const {
    std::string path = thuMuc + "/contracts.txt" + duoi;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        loi = "Khong mo duoc " + path;
        return false;
    }
    LinkedList<Contract> tam;
    std::string dong;
    int soDong = 0;
    while (std::getline(file, dong)) {
        soDong++;
        if (FileText::blank(dong))
            continue;
        std::string cot[24];
        long long so[24] = {};
        int count = FileText::split(dong, cot, 24);
        if (count == 10) {
            if (cu)
                *cu = true;
            if (!FileText::number(cot[6], so[6]) || !FileText::number(cot[7], so[7]) ||
                !FileText::number(cot[8], so[8], 1)) {
                loi = "So hop dong cu khong hop le";
                return false;
            }
            tam.add(Contract(cot[0], cot[1], cot[1], cot[2], cot[3], cot[4], cot[4], cot[5], so[6],
                             so[7], 5, so[8] == 0, false, cot[9]));
            continue;
        }
        if ((count != 19 && count !=21) || !FileText::number(cot[8], so[8], 9000000000000000LL) ||
            !FileText::number(cot[9], so[9], 9000000000000000LL) ||
            !FileText::number(cot[10], so[10], 1000000000LL) || !FileText::number(cot[11], so[11], 1) ||
            !FileText::number(cot[12], so[12], 1) ||
            !FileText::number(cot[14], so[14], 9000000000000000LL) ||
            !FileText::number(cot[15], so[15], 9000000000000000LL) ||
            !FileText::number(cot[16], so[16], 9000000000000000LL)) {
            loi = "Sai dinh dang " + path + ", dong " + std::to_string(soDong);
            return false;
        }
        Contract hopDong(
            cot[0], cot[1], cot[2], cot[3], cot[4], cot[5], cot[6], cot[7],
            so[8], so[9], static_cast<int>(so[10]), so[11] != 0, so[12] != 0,
            cot[13], so[14], so[15], so[16], cot[17], cot[18]
);

if (count == 21) {
    long long dien, nuoc;
    if (!FileText::number(cot[19], dien, 1000000000LL) ||
        !FileText::number(cot[20], nuoc, 1000000000LL)) {
        loi = "Chi so ban giao khong hop le tai dong " +
              std::to_string(soDong);
        return false;
    }
    hopDong.setChiSoBanGiao(dien, nuoc);
}

tam.add(hopDong);
    }
    if (file.bad()) {
        loi = "Loi doc " + path;
        return false;
    }
    ds.swap(tam);
    return true;
}
bool ContractDAL::save(const LinkedList<Contract> &ds, std::string &loi, const std::string &duoi) const {
    std::string path = thuMuc + "/contracts.txt" + duoi;
    std::ofstream file(path.c_str(), std::ios::trunc);
    if (!file.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    const LinkedList<Contract>::Node *nut = ds.getHead();
    while (nut != 0) {
        file << nut->data.getMaHopDong() << "|" << nut->data.getMaKhach() << "|"
             << nut->data.getMaKhachGoc() << "|" << nut->data.getMaPhong() << "|"
             << nut->data.getMaNguoiLap() << "|" << nut->data.getNgayLap() << "|"
             << nut->data.getNgayBatDau() << "|" << nut->data.getNgayHetHan() << "|"
             << nut->data.getTienCoc() << "|" << nut->data.getGiaThue() << "|" << nut->data.getHanThu()
             << "|" << nut->data.getKetThuc() << "|" << nut->data.getHuy() << "|"
             << nut->data.getNgayTra() << "|" << nut->data.getTienHoanCoc() << "|"
             << nut->data.getTienKhauTru() << "|" << nut->data.getTienHoanThue() << "|"
            << nut->data.getLyDo() << "|" << nut->data.getGhiChu();
            if (nut->data.daGhiChiSoBanGiao()) {
                file << "|" << nut->data.getDienBanGiao()
                    << "|" << nut->data.getNuocBanGiao();
            }

            file << '\n';   
        nut = nut->next;
    }
    file.close();
    if (file.fail()) {
        loi = "Loi ghi " + path;
        return false;
    }
    return true;
}
bool ContractDAL::exportText(const std::string &path, const std::string &noiDung,
                             std::string &loi) const {
    std::ofstream file(path.c_str(), std::ios::trunc);
    if (!file.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    file << noiDung;
    file.close();
    if (file.fail()) {
        loi = "Loi ghi " + path;
        return false;
    }
    return true;
}
bool ContractDAL::loadStays(LinkedList<Stay> &ds, std::string &loi, const std::string &duoi) const {
    std::string path = thuMuc + "/stays.txt" + duoi;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        loi = "Khong mo duoc " + path;
        return false;
    }
    LinkedList<Stay> tam;
    std::string dong;
    int line = 0;
    while (std::getline(file, dong)) {
        line++;
        if (FileText::blank(dong))
            continue;
        std::string c[6];
        if (FileText::split(dong, c, 6) != 6) {
            loi = "Sai stays.txt, dong " + std::to_string(line);
            return false;
        }
        tam.add(Stay(c[0], c[1], c[2], c[3], c[4], c[5]));
    }
    if (file.bad()) {
        loi = "Loi doc " + path;
        return false;
    }
    ds.swap(tam);
    return true;
}
bool ContractDAL::saveStays(const LinkedList<Stay> &ds, std::string &loi,
                            const std::string &duoi) const {
    std::string path = thuMuc + "/stays.txt" + duoi;
    std::ofstream file(path.c_str(), std::ios::trunc);
    if (!file.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    const LinkedList<Stay>::Node *n = ds.getHead();
    while (n) {
        const Stay &s = n->data;
        file << s.getMaLuuTru() << '|' << s.getMaKhach() << '|' << s.getMaPhong() << '|'
             << s.getMaHopDong() << '|' << s.getNgayVao() << '|' << s.getNgayRa() << '\n';
        n = n->next;
    }
    file.close();
    if (file.fail()) {
        loi = "Loi ghi " + path;
        return false;
    }
    return true;
}
