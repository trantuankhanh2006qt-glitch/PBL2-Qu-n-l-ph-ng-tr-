#include "RoomDAL.h"
#include "FileText.h"
#include <fstream>
#include <sstream>
static bool docLichSuGia(Room &phong, const std::string &chuoi) {
    if (chuoi.empty() || chuoi.back() == ';') {
        return false;
    }

    std::istringstream danhSach(chuoi);
    std::string moc;

    while (std::getline(danhSach, moc, ';')) {
        auto phay1 = moc.find(',');
        if (phay1 == std::string::npos) {
            return false;
        }

        auto phay2 = moc.find(',', phay1 + 1);
        if (phay2 == std::string::npos) {
            return false;
        }

        std::string ky = moc.substr(0, phay1);
        long long nam, thang, dien, nuoc;

        if (ky.size() != 7 || ky[4] != '-' ||
            !FileText::number(ky.substr(0, 4), nam, 9999) || nam < 1900 ||
            !FileText::number(ky.substr(5, 2), thang, 12) || thang < 1 ||
            !FileText::number(moc.substr(phay1 + 1, phay2 - phay1 - 1),
                              dien, 1000000) || dien < 1 ||
            !FileText::number(moc.substr(phay2 + 1), nuoc, 1000000) ||
            nuoc < 1) {
            return false;
        }

        if (!phong.themMocGiaCu(ky, dien, nuoc)) {
            return false;
        }
    }

    return true;
}
RoomDAL::RoomDAL(const std::string &thuMuc) : thuMuc(thuMuc) {}
bool RoomDAL::load(LinkedList<Room> &ds, std::string &loi, const std::string &duoi, bool *cu) const {
    std::string path = thuMuc + "/rooms.txt" + duoi;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        loi = "Khong mo duoc " + path;
        return false;
    }
    LinkedList<Room> tam;
    std::string dong;
    int soDong = 0;
    while (std::getline(file, dong)) {
        soDong++;
        if (FileText::blank(dong))
            continue;
        std::string cot[24];
        long long so[24] = {};
        int count = FileText::split(dong, cot, 24);
        if (count == 6) {
            if (cu)
                *cu = true;
            if (!FileText::number(cot[1], so[1], 100) ||
                !FileText::number(cot[2], so[2], 1000000000LL)) {
                loi = "So khong hop le trong " + path;
                return false;
            }
            tam.add(Room(cot[0], static_cast<int>(so[1]), so[2], cot[3], cot[4], cot[5]));
            continue;
        }
        if ((count != 13 && count != 14) || !FileText::number(cot[1], so[1], 1000000000LL) ||
            !FileText::number(cot[2], so[2], 9000000000000000LL) ||
            !FileText::number(cot[6], so[6], 1000000000LL) ||
            !FileText::number(cot[7], so[7], 9000000000000000LL) ||
            !FileText::number(cot[8], so[8], 9000000000000000LL) ||
            !FileText::number(cot[9], so[9], 9000000000000000LL) ||
            !FileText::number(cot[10], so[10], 9000000000000000LL) ||
            !FileText::number(cot[11], so[11], 9000000000000000LL) ||
            !FileText::number(cot[12], so[12], 1)) {
            loi = "Sai dinh dang " + path + ", dong " + std::to_string(soDong);
            return false;
        }
        Room phong(cot[0], static_cast<int>(so[1]), so[2], cot[3], cot[4], cot[5],
                static_cast<int>(so[6]), so[7], so[8], so[9], so[10], so[11],
                so[12] != 0);

        if (count == 14 && !docLichSuGia(phong, cot[13])) {
            loi = "Lich su don gia khong hop le trong " + path +
                ", dong " + std::to_string(soDong);
            return false;
        }

        tam.add(phong);
    }
    if (file.bad()) {
        loi = "Loi doc " + path;
        return false;
    }
    ds.swap(tam);
    return true;
}
bool RoomDAL::save(const LinkedList<Room> &ds, std::string &loi, const std::string &duoi) const {
    std::string path = thuMuc + "/rooms.txt" + duoi;
    std::ofstream file(path.c_str(), std::ios::trunc);
    if (!file.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    const LinkedList<Room>::Node *nut = ds.getHead();
    while (nut != 0) {
        file << nut->data.getMaPhong() << "|" << nut->data.getTang() << "|" << nut->data.getGia() << "|"
             << nut->data.getTrangThai() << "|" << nut->data.getKhuVuc() << "|" << nut->data.getDiaChi()
             << "|" << nut->data.getSucChua() << "|" << nut->data.getDienTich100() << "|"
             << nut->data.getDienGoc() << "|" << nut->data.getNuocGoc() << "|" << nut->data.getGiaDien()
             << "|" << nut->data.getGiaNuoc() << "|" << nut->data.getSuDung();

            const auto &lichSu = nut->data.getLichSuGia();
            if (!lichSu.empty()) {
                file << '|';
                bool dauTien = true;

                for (const auto &moc : lichSu) {
                    if (!dauTien) {
                        file << ';';
                    }
                    file << moc.first << ',' << moc.second.first << ',' << moc.second.second;
                    dauTien = false;
                }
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
bool RoomDAL::exportText(const std::string &path, const std::string &noiDung, std::string &loi) const {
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
bool RoomDAL::exists(const std::string &path) {
    std::ifstream f(path.c_str());
    return f.is_open();
}
bool RoomDAL::pending() const {
    std::ifstream f((thuMuc + "/pending.txt").c_str());
    std::string s;
    std::getline(f, s);
    return !s.empty();
}
bool RoomDAL::marker(bool dangLuu, std::string &loi) const {
    return exportText(thuMuc + "/pending.txt", dangLuu ? "PENDING\n" : "", loi);
}
