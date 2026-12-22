#include "RoomBLL.h"
#include "Check.h"
RoomBLL::RoomBLL(DataStore &data) : d(data) {}
const Room *RoomBLL::getRoom(const std::string &actor, const std::string &id) {
    Room *r = d.findRoom(id);
    Person *p = d.findPerson(actor);
    if (!p || !p->getHoatDong() || p->getTaiKhoan() != "Mo" || !r)
        return 0;
    if (d.canRoom(actor, id))
        return r;
    if (p->getRole() == "TENANT" && r->getSuDung() && r->getTrangThai() == "Trong")
        return r;
    LinkedList<Stay>::Node *n = d.dsLuuTru.getHead();
    while (n) {
        if (p->getRole() == "TENANT" && n->data.getMaKhach() == actor && n->data.getMaPhong() == id)
            return r;
        n = n->next;
    }
    return 0;
}
int RoomBLL::count(const std::string &actor, const std::string &id) {
    return getRoom(actor, id) ? d.countPeople(id) : 0;
}
LinkedList<Room> RoomBLL::getList(const std::string &actor, bool emptyOnly, const std::string &key,
                                  int sort, bool archived) {
    LinkedList<Room> out;
    LinkedList<Room>::Node *n = d.dsPhong.getHead();
    while (n) {
        Room &r = n->data;
        if (getRoom(actor, r.getMaPhong()) && (archived || r.getSuDung()) &&
            (!emptyOnly || r.getTrangThai() == "Trong") &&
            Check::contains(r.getMaPhong() + " " + r.getKhuVuc() + " " + r.getDiaChi() + " " +
                                r.getTrangThai(),
                            key))
            out.add(r);
        n = n->next;
    }
    LinkedList<Room>::Node *a = out.getHead();
    while (a) {
        LinkedList<Room>::Node *b = a->next;
        while (b) {
            bool move = sort == 1   ? a->data.getGia() > b->data.getGia()
                        : sort == 2 ? a->data.getDienTich100() > b->data.getDienTich100()
                        : sort == 3 ? a->data.getSucChua() > b->data.getSucChua()
                                    : a->data.getMaPhong() > b->data.getMaPhong();
            if (move) {
                Room t = a->data;
                a->data = b->data;
                b->data = t;
            }
            b = b->next;
        }
        a = a->next;
    }
    return out;
}
bool RoomBLL::save(const std::string &actor, const std::string a[12], std::string &out) {
    Room *r = d.findRoom(a[0]);
    bool owner = d.isLandlord(actor);
    if (!d.isStaff(actor) || (!owner && (!r || !d.canRoom(actor, a[0])))) {
        out = "Khong co quyen them/sua phong.";
        return false;
    }
    if (r && !r->getSuDung()) {
        out = "Can khoi phuc phong truoc khi sua.";
        return false;
    }
    if (!Check::id(a[0]) || (a[3] != "Trong" && a[3] != "DaThue" && a[3] != "BaoTri")) {
        out = "Ma/trang thai khong hop le: Trong, DaThue, BaoTri.";
        return false;
    }
    if ((d.currentContract(a[0]) != 0) != (a[3] == "DaThue")) {
        out = "Trang thai DaThue theo hop dong. Dung Cho thue/Tra phong de thay doi.";
        return false;
    }
    long long v[12] = {};
    if (owner) {
        if (!Check::number(a[1], v[1], 0, 100) || !Check::number(a[2], v[2], 1, 1000000000LL) ||
            !Check::text(a[4], 40) || !Check::text(a[5]) || !Check::number(a[6], v[6], 1, 30) ||
            !Check::area(a[7], v[7]) || !Check::number(a[8], v[8], 0, 1000000000LL) ||
            !Check::number(a[9], v[9], 0, 1000000000LL) || !Check::number(a[10], v[10], 1, 1000000) ||
            !Check::number(a[11], v[11], 1, 1000000)) {
            out = "Kiem tra gia >0, suc chua 1-30, dien tich >0 (VD 18.5), don gia "
                  ">0, chi so >=0, khu vuc/dia chi.";
            return false;
        }
        if (v[6] < d.countPeople(a[0])) {
            out = "Suc chua khong duoc nho hon so nguoi dang o.";
            return false;
        }
        if (r && d.currentContract(a[0]) && r->getKhuVuc() != a[4]) {
            out = "Khong doi khu vuc khi phong dang co hop dong.";
            return false;
        }
        if (r && d.lastInvoice(a[0]) && (r->getDienGoc() != v[8] || r->getNuocGoc() != v[9])) {
            out = "Chi so goc da co hoa don tham chieu, khong duoc doi.";
            return false;
        }
    }
    bool doiDonGia = owner && r &&
                 (v[10] != r->getGiaDien() || v[11] != r->getGiaNuoc());

    std::string kyDoiGia = d.homNay.substr(0, 7);

    if (doiDonGia) {
        const auto &lichSu = r->getLichSuGia();
        if (!lichSu.empty() && kyDoiGia < lichSu.rbegin()->first) {
            out = "Thang doi gia som hon moc gia da luu.";
            return false;
        }

        for (auto *dong = d.dsHoaDon.getHead(); dong; dong = dong->next) {
            const Invoice &hoaDon = dong->data;
            if (hoaDon.getKy() != kyDoiGia) {
                continue;
            }

            Contract *hopDong = d.findContract(hoaDon.getMaHopDong());
            if (hopDong && hopDong->getMaPhong() == a[0]) {
                out = "Phong " + a[0] + " da co hoa don ky " + kyDoiGia +
                    ". Khong the doi don gia cua ky nay.";
                return false;
            }
        }
    }
    if (!d.begin(out))
        return false;
    if (!r)
        d.dsPhong.add(Room(a[0], static_cast<int>(v[1]), v[2], a[3], a[4], a[5], static_cast<int>(v[6]),
                           v[7], v[8], v[9], v[10], v[11], true));
    else {
        r->setTrangThai(a[3]);
        if (owner) {
            r->setTang(static_cast<int>(v[1]));
            r->setGia(v[2]);
            r->setKhuVuc(a[4]);
            r->setDiaChi(a[5]);
            r->setSucChua(static_cast<int>(v[6]));
            r->setDienTich100(v[7]);
            r->setDienGoc(v[8]);
            r->setNuocGoc(v[9]);
            if (doiDonGia) {
                 r->themMocGiaCu(kyDoiGia, r->getGiaDien(), r->getGiaNuoc());
            }
            
            r->setGiaDien(v[10]);
            r->setGiaNuoc(v[11]);
        }
    }
    if (!d.commit(out))
        return false;
    out = "Da luu phong va TXT.";
    return true;
}
bool RoomBLL::remove(const std::string &actor, const std::string &id, bool restore, std::string &out) {
    if (!d.isLandlord(actor)) {
        out = "Chi chu tro duoc xoa/khoi phuc phong.";
        return false;
    }
    Room *r = d.findRoom(id);
    if (!r) {
        out = "Khong tim thay phong.";
        return false;
    }
    if (d.currentContract(id)) {
        out = "Phong con hop dong; hay tra phong truoc.";
        return false;
    }
    if (restore && r->getSuDung()) {
        out = "Phong dang duoc su dung.";
        return false;
    }
    bool used = false;
    LinkedList<Contract>::Node *c = d.dsHopDong.getHead();
    while (c) {
        if (c->data.getMaPhong() == id)
            used = true;
        c = c->next;
    }
    if (!d.begin(out))
        return false;
    if (restore)
        r->setSuDung(true);
    else if (used)
        r->setSuDung(false);
    else {
        int i = 0;
        LinkedList<Room>::Node *n = d.dsPhong.getHead();
        while (n) {
            if (n->data.getMaPhong() == id) {
                d.dsPhong.removeAt(i);
                break;
            }
            i++;
            n = n->next;
        }
    }
    if (!d.commit(out))
        return false;
    out = restore ? "Da khoi phuc phong."
          : used  ? "Da luu tru phong; lich su van con."
                  : "Da xoa phong chua co lich su.";
    return true;
}
bool RoomBLL::exportList(const std::string &actor, bool emptyOnly, const std::string &path,
                         const std::string &key, bool archived, std::string &out) {
    Person *p = d.findPerson(actor);
    if (!p || !p->getHoatDong() || p->getTaiKhoan() != "Mo") {
        out = "Can dang nhap.";
        return false;
    }
    LinkedList<Room> rows = getList(actor, emptyOnly, key, 0, archived);
    std::string text = "Ma phong|Tang|Gia|Trang thai|Khu vuc|Dia chi|Suc "
                       "chua|Dien tich m2|So nguoi\n";
    LinkedList<Room>::Node *n = rows.getHead();
    while (n) {
        Room &x = n->data;
        text += x.getMaPhong() + "|" + std::to_string(x.getTang()) + "|" + std::to_string(x.getGia()) +
                "|" + x.getTrangThai() + "|" + x.getKhuVuc() + "|" + x.getDiaChi() + "|" +
                std::to_string(x.getSucChua()) + "|" + Check::areaText(x.getDienTich100()) + "|" +
                std::to_string(d.countPeople(x.getMaPhong())) + "\n";
        n = n->next;
    }
    if (!d.phongDAL.exportText(path, text, out))
        return false;
    out = "Da xuat danh sach phong TXT.";
    return true;
}
