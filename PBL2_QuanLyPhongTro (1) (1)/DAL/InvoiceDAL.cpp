#include "InvoiceDAL.h"
#include "FileText.h"
#include <fstream>
InvoiceDAL::InvoiceDAL(const std::string &thuMuc) : thuMuc(thuMuc) {}
bool InvoiceDAL::load(LinkedList<Invoice> &ds, std::string &loi, const std::string &duoi,
                      bool *cu) const {
    std::string path = thuMuc + "/invoices.txt" + duoi;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        loi = "Khong mo duoc " + path;
        return false;
    }
    LinkedList<Invoice> tam;
    std::string dong;
    int soDong = 0;
    while (std::getline(file, dong)) {
        soDong++;
        if (FileText::blank(dong))
            continue;
        std::string cot[24];
        long long so[24] = {};
        int count = FileText::split(dong, cot, 24);
        if (count == 16) {
            if (cu)
                *cu = true;
            for (int i = 4; i <= 13; i++)
                if (!FileText::number(cot[i], so[i], i == 13 ? 1 : 9000000000000000LL)) {
                    loi = "So hoa don cu khong hop le";
                    return false;
                }
            tam.add(Invoice(cot[0], cot[1], cot[2], cot[3], so[4], so[5], so[6], so[7], so[8], so[9],
                            so[10], so[11], so[12], so[13] != 0, cot[14], cot[15]));
            continue;
        }
        if (count != 22 || !FileText::number(cot[4], so[4], 9000000000000000LL) ||
            !FileText::number(cot[5], so[5], 9000000000000000LL) ||
            !FileText::number(cot[6], so[6], 9000000000000000LL) ||
            !FileText::number(cot[7], so[7], 9000000000000000LL) ||
            !FileText::number(cot[8], so[8], 9000000000000000LL) ||
            !FileText::number(cot[9], so[9], 9000000000000000LL) ||
            !FileText::number(cot[10], so[10], 9000000000000000LL) ||
            !FileText::number(cot[11], so[11], 9000000000000000LL) ||
            !FileText::number(cot[12], so[12], 9000000000000000LL) ||
            !FileText::number(cot[13], so[13], 1)) {
            loi = "Sai dinh dang " + path + ", dong " + std::to_string(soDong);
            return false;
        }
        tam.add(Invoice(cot[0], cot[1], cot[2], cot[3], so[4], so[5], so[6], so[7], so[8], so[9], so[10],
                        so[11], so[12], (so[13] != 0), cot[14], cot[15], cot[16], cot[17], cot[18],
                        cot[19], cot[20], cot[21]));
    }
    if (file.bad()) {
        loi = "Loi doc " + path;
        return false;
    }
    ds.swap(tam);
    return true;
}
bool InvoiceDAL::save(const LinkedList<Invoice> &ds, std::string &loi, const std::string &duoi) const {
    std::string path = thuMuc + "/invoices.txt" + duoi;
    std::ofstream file(path.c_str(), std::ios::trunc);
    if (!file.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    const LinkedList<Invoice>::Node *nut = ds.getHead();
    while (nut != 0) {
        file << nut->data.getMaHoaDon() << "|" << nut->data.getMaHopDong() << "|" << nut->data.getKy()
             << "|" << nut->data.getMaNguoiLap() << "|" << nut->data.getDienCu() << "|"
             << nut->data.getDienMoi() << "|" << nut->data.getNuocCu() << "|" << nut->data.getNuocMoi()
             << "|" << nut->data.getGiaDien() << "|" << nut->data.getGiaNuoc() << "|"
             << nut->data.getTienPhong() << "|" << nut->data.getPhiDichVu() << "|"
             << nut->data.getTongTien() << "|" << nut->data.getDaThanhToan() << "|"
             << nut->data.getNgayThanhToan() << "|" << nut->data.getMaNguoiThu() << "|"
             << nut->data.getLoai() << "|" << nut->data.getTuNgay() << "|" << nut->data.getDenNgay()
             << "|" << nut->data.getNgayChot() << "|" << nut->data.getHanThanhToan() << "|"
             << nut->data.getMaTruoc() << '\n';
        nut = nut->next;
    }
    file.close();
    if (file.fail()) {
        loi = "Loi ghi " + path;
        return false;
    }
    return true;
}
bool InvoiceDAL::exportText(const std::string &path, const std::string &noiDung,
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
