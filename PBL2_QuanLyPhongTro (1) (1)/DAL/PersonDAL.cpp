#include "PersonDAL.h"
#include "FileText.h"
#include "../Models/Tenant.h"
#include "../Models/Manager.h"
#include "../Models/Landlord.h"
#include <fstream>
static void xoa(LinkedList<Person *> &ds) {
    LinkedList<Person *>::Node *n = ds.getHead();
    while (n) {
        delete n->data;
        n = n->next;
    }
    ds.clear();
}
PersonDAL::PersonDAL(const std::string &thuMuc) : thuMuc(thuMuc) {}
bool PersonDAL::load(LinkedList<Person *> &ds, std::string &loi, const std::string &duoi,
                     bool *cu) const {
    std::string path = thuMuc + "/people.txt" + duoi;
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        loi = "Khong mo duoc " + path;
        return false;
    }
    LinkedList<Person *> tam;
    std::string dong;
    int line = 0;
    while (std::getline(file, dong)) {
        line++;
        if (FileText::blank(dong))
            continue;
        std::string c[13];
        long long active;
        int count = FileText::split(dong, c, 13);
        if ((count != 8 && count != 13) || !FileText::number(c[5], active, 1) ||
            (c[0] != "TENANT" && c[0] != "MANAGER" && c[0] != "LANDLORD")) {
            loi = "Sai people.txt, dong " + std::to_string(line);
            xoa(tam);
            return false;
        }
        std::string phongCu;
        if (count == 8) {
            if (cu)
                *cu = true;
            std::string rieng = c[7];
            c[7] = "";
            c[8] = "";
            c[9] = "";
            c[10] = "";
            c[11] = active ? "Mo" : "Khoa";
            c[12] = c[0] == "TENANT" ? c[6] : rieng;
            if (c[0] == "TENANT")
                phongCu = rieng;
        }
        // Dau dong xac dinh lop con; danh sach so huu con tro Person*.
        Person *p = 0;
        if (c[0] == "TENANT") {
            Tenant *t = new Tenant(c[1], c[2], c[3], c[4], active != 0, c[6], c[7], c[8], c[9], c[10],
                                   c[11], c[12]);
            t->setPhongCu(phongCu);
            p = t;
        } else if (c[0] == "MANAGER")
            p = new Manager(c[1], c[2], c[3], c[4], active != 0, c[6], c[7], c[8], c[9], c[10], c[11],
                            c[12]);
        else
            p = new Landlord(c[1], c[2], c[3], c[4], active != 0, c[6], c[7], c[8], c[9], c[10], c[11],
                             c[12]);
        tam.add(p);
    }
    if (file.bad()) {
        loi = "Loi doc " + path;
        xoa(tam);
        return false;
    }
    xoa(ds);
    ds.swap(tam);
    return true;
}
bool PersonDAL::save(const LinkedList<Person *> &ds, std::string &loi, const std::string &duoi) const {
    std::string path = thuMuc + "/people.txt" + duoi;
    std::ofstream file(path.c_str(), std::ios::trunc);
    if (!file.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    const LinkedList<Person *>::Node *n = ds.getHead();
    while (n) {
        const Person *p = n->data;
        std::string rieng = p->getRole() == "TENANT" ? static_cast<const Tenant *>(p)->getMaQuanLy()
                                                     : static_cast<const Manager *>(p)->getKhuVuc();
        file << p->getRole() << '|' << p->getMa() << '|' << p->getHoTen() << '|' << p->getSoDienThoai()
             << '|' << p->getMatKhau() << '|' << p->getHoatDong() << '|' << p->getMaNguoiTao() << '|'
             << p->getNgaySinh() << '|' << p->getGioiTinh() << '|' << p->getCccd() << '|'
             << p->getDiaChi() << '|' << p->getTaiKhoan() << '|' << rieng << '\n';
        n = n->next;
    }
    file.close();
    if (file.fail()) {
        loi = "Loi ghi " + path;
        return false;
    }
    return true;
}
bool PersonDAL::exportText(const std::string &path, const std::string &s, std::string &loi) const {
    std::ofstream f(path.c_str(), std::ios::trunc);
    if (!f.is_open()) {
        loi = "Khong ghi duoc " + path;
        return false;
    }
    f << s;
    f.close();
    if (f.fail()) {
        loi = "Loi ghi " + path;
        return false;
    }
    return true;
}
