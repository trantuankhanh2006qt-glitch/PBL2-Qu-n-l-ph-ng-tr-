#include "PersonBLL.h"
#include "Check.h"
PersonBLL::PersonBLL(DataStore &data) : d(data) {}
const Person *PersonBLL::getUser(const std::string &id) const {
    Person *p = d.findPerson(id);
    return p && p->getHoatDong() && p->getTaiKhoan() == "Mo" ? p : 0;
}
const Person *PersonBLL::login(const std::string &id, const std::string &pass, std::string &out) {
    const Person *p = getUser(id);
    if (!p || p->getMatKhau() != pass) {
        out = "Sai ma/mat khau, tai khoan chua duoc cap hoac dang bi khoa.";
        return 0;
    }
    out = "Dang nhap thanh cong.";
    return p;
}
const Person *PersonBLL::getPerson(const std::string &actor, const std::string &id) {
    Person *p = d.findPerson(id);
    if (!getUser(actor) || !p)
        return 0;
    if (actor == id || d.isLandlord(actor))
        return p;
    if (p->getRole() == "TENANT" && d.canTenant(actor, *static_cast<Tenant *>(p)))
        return p;
    return 0;
}
std::string PersonBLL::roomOf(const std::string &actor, const std::string &id) {
    const Person *p = getPerson(actor, id);
    return p && p->getRole() == "TENANT" ? d.roomOf(id) : "";
}
LinkedList<const Person *> PersonBLL::getList(const std::string &actor, bool managers,
                                              const std::string &key, int sort, bool archived) {
    LinkedList<const Person *> out;
    const Person *viewer = getUser(actor);
    if (!viewer)
        return out;
    LinkedList<Person *>::Node *n = d.dsNguoi.getHead();
    while (n) {
        Person *p = n->data;
        bool role = p->getRole() == (managers ? "MANAGER" : "TENANT");
        bool allowed = d.isLandlord(actor) ||
                       (p->getRole() == "TENANT" && d.canTenant(actor, *static_cast<Tenant *>(p))) ||
                       actor == p->getMa();
        if (role && allowed && (archived || p->getHoatDong()) &&
            Check::contains(p->getMa() + " " + p->getHoTen() + " " + p->getCccd() + " " +
                                p->getSoDienThoai() + " " + p->getTaiKhoan() + " " +
                                d.roomOf(p->getMa()),
                            key))
            out.add(p);
        n = n->next;
    }
    LinkedList<const Person *>::Node *a = out.getHead();
    while (a) {
        LinkedList<const Person *>::Node *b = a->next;
        while (b) {
            std::string x = sort == 1   ? a->data->getHoTen()
                            : sort == 2 ? a->data->getCccd()
                                        : a->data->getMa();
            std::string y = sort == 1   ? b->data->getHoTen()
                            : sort == 2 ? b->data->getCccd()
                                        : b->data->getMa();
            if (x > y) {
                const Person *t = a->data;
                a->data = b->data;
                b->data = t;
            }
            b = b->next;
        }
        a = a->next;
    }
    return out;
}
LinkedList<Member> PersonBLL::getMembers(const std::string &actor, const std::string &room) {
    LinkedList<Member> out;
    const Person *p = getUser(actor);
    if (!p)
        return out;
    if (!d.canRoom(actor, room) && (p->getRole() != "TENANT" || d.roomOf(actor) != room || room.empty()))
        return out;
    LinkedList<Stay>::Node *n = d.dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaPhong() == room && n->data.getNgayRa().empty() &&
            n->data.getNgayVao() <= d.homNay) {
            Person *t = d.findPerson(n->data.getMaKhach());
            if (t)
                out.add(Member(t->getMa(), t->getHoTen(), t->getSoDienThoai()));
        }
        n = n->next;
    }
    return out;
}
bool PersonBLL::saveTenant(const std::string &actor, const std::string a[8], std::string &out) {
    return save(actor, a, false, out);
}
bool PersonBLL::saveManager(const std::string &actor, const std::string a[8], std::string &out) {
    return save(actor, a, true, out);
}
bool PersonBLL::save(const std::string &actor, const std::string a[8], bool manager, std::string &out) {
    if (!d.isStaff(actor) || (manager && !d.isLandlord(actor))) {
        out = "Khong co quyen sua ho so nay.";
        return false;
    }
    Person *p = d.findPerson(a[0]);
    std::string role = manager ? "MANAGER" : "TENANT";
    if (p && (p->getRole() != role || (!manager && !d.canTenant(actor, *static_cast<Tenant *>(p))))) {
        out = "Ma da ton tai o vai tro/pham vi khac.";
        return false;
    }
    if (p && !p->getHoatDong()) {
        out = "Ho so da luu tru. Chu tro can Khoi phuc truoc khi sua.";
        return false;
    }
    if (!Check::id(a[0]) || !Check::text(a[1], 80) || !Check::phone(a[2]) || !Check::date(a[3]) ||
        a[3] >= d.homNay || (a[4] != "Nam" && a[4] != "Nu" && a[4] != "Khac") || !Check::cccd(a[5]) ||
        !Check::text(a[6])) {
        out = "Can ma, ho ten, SDT, ngay sinh YYYY-MM-DD, gioi tinh Nam/Nu/Khac, "
              "CCCD 12 so, dia chi.";
        return false;
    }
    LinkedList<Person *>::Node *n = d.dsNguoi.getHead();
    while (n) {
        if (n->data->getMa() != a[0] && n->data->getCccd() == a[5]) {
            out = "CCCD da co ho so. Hay tim/khoi phuc ho so cu, khong tao trung.";
            return false;
        }
        n = n->next;
    }
    std::string extra = a[7];
    if (manager) {
        if (!Check::text(extra, 40)) {
            out = "Can khu vuc phu trach.";
            return false;
        }
        if (p && static_cast<Manager *>(p)->getKhuVuc() != extra) {
            LinkedList<Person *>::Node *t = d.dsNguoi.getHead();
            while (t) {
                if (t->data->getRole() == "TENANT" && t->data->getHoatDong() &&
                    static_cast<Tenant *>(t->data)->getMaQuanLy() == a[0]) {
                    out = "Can ban giao cac khach truoc khi doi khu vuc.";
                    return false;
                }
                t = t->next;
            }
        }
    } else {
        if (!d.isLandlord(actor))
            extra = actor;
        if (!extra.empty()) {
            Person *q = d.findPerson(extra);
            if (!q || q->getRole() != "MANAGER" || !q->getHoatDong()) {
                out = "Ma quan ly phu trach khong hop le.";
                return false;
            }
        }
    }
    if (!d.begin(out))
        return false;
    if (!p) {
        if (manager)
            d.dsNguoi.add(new Manager(a[0], a[1], a[2], "", true, actor, a[3], a[4], a[5], a[6],
                                      "ChuaCap", extra));
        else
            d.dsNguoi.add(
                new Tenant(a[0], a[1], a[2], "", true, actor, a[3], a[4], a[5], a[6], "ChuaCap", extra));
    } else {
        p->setHoTen(a[1]);
        p->setSoDienThoai(a[2]);
        p->setNgaySinh(a[3]);
        p->setGioiTinh(a[4]);
        p->setCccd(a[5]);
        p->setDiaChi(a[6]);
        if (manager)
            static_cast<Manager *>(p)->setKhuVuc(extra);
        else
            static_cast<Tenant *>(p)->setMaQuanLy(extra);
    }
    if (!d.commit(out))
        return false;
    out = "Da luu ho so. Tai khoan dang nhap duoc chu tro cap rieng.";
    return true;
}
bool PersonBLL::archive(const std::string &actor, const std::string &id, bool restore,
                        std::string &out) {
    Person *p = d.findPerson(id);
    if (!p || p->getRole() == "LANDLORD" || !d.isStaff(actor) ||
        (p->getRole() == "MANAGER" && !d.isLandlord(actor)) ||
        (p->getRole() == "TENANT" && !d.canTenant(actor, *static_cast<Tenant *>(p)))) {
        out = "Khong co quyen/tim thay ho so.";
        return false;
    }
    if (restore && !d.isLandlord(actor)) {
        out = "Chu tro khoi phuc ho so va kiem tra tai khoan.";
        return false;
    }
    if (p->getHoatDong() == restore) {
        out = "Ho so da o trang thai nay.";
        return false;
    }
    Stay *s = d.openStay(id);
    if (!restore && s) {
        Contract *c = d.findContract(s->getMaHopDong());
        if (c && c->getMaKhach() == id) {
            out = "Hay doi nguoi dai dien hoac tra phong truoc.";
            return false;
        }
    }
    if (!restore && p->getRole() == "MANAGER") {
        LinkedList<Person *>::Node *n = d.dsNguoi.getHead();
        while (n) {
            if (n->data->getRole() == "TENANT" && n->data->getHoatDong() &&
                static_cast<Tenant *>(n->data)->getMaQuanLy() == id) {
                out = "Quan ly con khach phu trach; can Ban giao truoc.";
                return false;
            }
            n = n->next;
        }
    }
    if (!d.begin(out))
        return false;
    if (s && !restore)
        s->setNgayRa(d.homNay);
    p->setHoatDong(restore);
    if (p->getTaiKhoan() == "Mo")
        p->setTaiKhoan("Khoa");
    if (!d.commit(out))
        return false;
    out = restore ? "Da khoi phuc ho so; chu tro co the mo lai tai khoan."
                  : "Da xoa logic ho so, dong luu tru va khoa dang nhap; giu lich su.";
    return true;
}
bool PersonBLL::account(const std::string &actor, const std::string &id, const std::string &action,
                        const std::string &pass, std::string &out) {
    Person *p = d.findPerson(id);
    if (!d.isLandlord(actor) || !p || !p->getHoatDong() || id == actor) {
        out = "Chu tro chi cap/quan ly tai khoan nguoi khac dang hoat dong.";
        return false;
    }
    std::string state = p->getTaiKhoan();
    if (action == "CAP" || action == "RESET") {
        if (!Check::text(pass, 100) || pass.size() < 6) {
            out = "Mat khau can 6-100 ky tu, khong chua | hoac xuong dong.";
            return false;
        }
        if (action == "CAP" && state != "ChuaCap" && state != "DaXoa") {
            out = "Da cap tai khoan. Dung Dat lai mat khau.";
            return false;
        }
        if (action == "RESET" && (state == "ChuaCap" || state == "DaXoa")) {
            out = "Tai khoan chua duoc cap.";
            return false;
        }
    } else if (action == "KHOA" || action == "MO" || action == "XOA") {
        if (state == "ChuaCap" || state == "DaXoa") {
            out = "Tai khoan chua duoc cap/da xoa.";
            return false;
        }
    } else {
        out = "Thao tac tai khoan khong hop le.";
        return false;
    }
    if (!d.begin(out))
        return false;
    if (action == "CAP") {
        p->setMatKhau(pass);
        p->setTaiKhoan("Mo");
    } else if (action == "RESET")
        p->setMatKhau(pass);
    else if (action == "XOA") {
        p->setMatKhau("");
        p->setTaiKhoan("DaXoa");
    } else
        p->setTaiKhoan(action == "MO" ? "Mo" : "Khoa");
    if (!d.commit(out))
        return false;
    out = "Da cap nhat tai khoan va luu people.txt.";
    return true;
}
bool PersonBLL::changePassword(const std::string &actor, const std::string &oldPass,
                               const std::string &newPass, const std::string &confirm,
                               std::string &out) {
    Person *p = d.findPerson(actor);
    if (!getUser(actor) || p->getMatKhau() != oldPass) {
        out = "Mat khau cu khong dung.";
        return false;
    }
    if (!Check::text(newPass, 100) || newPass.size() < 6 || newPass != confirm) {
        out = "Mat khau moi can 6-100 ky tu va nhap lai trung khop.";
        return false;
    }
    if (!d.begin(out))
        return false;
    p->setMatKhau(newPass);
    if (!d.commit(out))
        return false;
    out = "Da doi mat khau.";
    return true;
}
bool PersonBLL::saveSelf(const std::string &actor, const std::string a[6], std::string &out) {
    Person *p = d.findPerson(actor);
    if (!getUser(actor)) {
        out = "Can dang nhap.";
        return false;
    }
    if (!Check::text(a[0], 80) || !Check::phone(a[1]) || !Check::date(a[2]) || a[2] >= d.homNay ||
        (a[3] != "Nam" && a[3] != "Nu" && a[3] != "Khac") || !Check::cccd(a[4]) || !Check::text(a[5])) {
        out = "Thong tin ca nhan khong hop le.";
        return false;
    }
    LinkedList<Person *>::Node *n = d.dsNguoi.getHead();
    while (n) {
        if (n->data != p && n->data->getCccd() == a[4]) {
            out = "CCCD da duoc su dung.";
            return false;
        }
        n = n->next;
    }
    if (!d.begin(out))
        return false;
    p->setHoTen(a[0]);
    p->setSoDienThoai(a[1]);
    p->setNgaySinh(a[2]);
    p->setGioiTinh(a[3]);
    p->setCccd(a[4]);
    p->setDiaChi(a[5]);
    if (!d.commit(out))
        return false;
    out = "Da cap nhat ho so ca nhan.";
    return true;
}
bool PersonBLL::handover(const std::string &actor, const std::string &oldId, const std::string &newId,
                         std::string &out) {
    Person *old = d.findPerson(oldId);
    Person *next = d.findPerson(newId);
    if (!d.isLandlord(actor) || !old || !next || oldId == newId || old->getRole() != "MANAGER" ||
        next->getRole() != "MANAGER" || !next->getHoatDong() ||
        static_cast<Manager *>(old)->getKhuVuc() != static_cast<Manager *>(next)->getKhuVuc()) {
        out = "Can hai quan ly khac nhau, cung khu vuc; nguoi nhan dang hoat dong.";
        return false;
    }
    if (!d.begin(out))
        return false;
    LinkedList<Person *>::Node *n = d.dsNguoi.getHead();
    int count = 0;
    while (n) {
        if (n->data->getRole() == "TENANT" && n->data->getHoatDong()) {
            Tenant *t = static_cast<Tenant *>(n->data);
            if (t->getMaQuanLy() == oldId) {
                t->setMaQuanLy(newId);
                count++;
            }
        }
        n = n->next;
    }
    if (!d.commit(out))
        return false;
    out = "Da ban giao " + std::to_string(count) + " ho so; giu nguyen nguoi lap trong lich su.";
    return true;
}
bool PersonBLL::exportList(const std::string &actor, bool managers, const std::string &path,
                           const std::string &key, bool archived, std::string &out) {
    if (!getUser(actor)) {
        out = "Can dang nhap.";
        return false;
    }
    LinkedList<const Person *> rows = getList(actor, managers, key, 0, archived);
    std::string text = "Ma|Ho ten|SDT|Ngay sinh|Gioi tinh|CCCD|Dia chi|Phong/Khu "
                       "vuc|Tai khoan|Ho so\n";
    LinkedList<const Person *>::Node *n = rows.getHead();
    while (n) {
        const Person *p = n->data;
        std::string extra =
            managers ? static_cast<const Manager *>(p)->getKhuVuc() : d.roomOf(p->getMa());
        text += p->getMa() + "|" + p->getHoTen() + "|" + p->getSoDienThoai() + "|" + p->getNgaySinh() +
                "|" + p->getGioiTinh() + "|" + p->getCccd() + "|" + p->getDiaChi() + "|" + extra + "|" +
                p->getTaiKhoan() + "|" + (p->getHoatDong() ? "Hoat dong" : "Luu tru") + "\n";
        n = n->next;
    }
    if (!d.nguoiDAL.exportText(path, text, out))
        return false;
    out = "Da xuat bao cao TXT, khong co mat khau.";
    return true;
}
