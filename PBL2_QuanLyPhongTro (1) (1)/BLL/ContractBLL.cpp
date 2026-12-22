#include "ContractBLL.h"
#include "Check.h"
ContractBLL::ContractBLL(DataStore &data) : d(data) {}
std::string ContractBLL::status(const Contract &h) const {
    return d.contractState(h);
}
const Contract *ContractBLL::getContract(const std::string &actor, const std::string &id) {
    Contract *h = d.findContract(id);
    return h && d.canContract(actor, *h) ? h : 0;
}
LinkedList<Contract> ContractBLL::getList(const std::string &actor, const std::string &key, int sort) {
    LinkedList<Contract> out;
    LinkedList<Contract>::Node *n = d.dsHopDong.getHead();
    while (n) {
        Contract &h = n->data;
        if (d.canContract(actor, h) &&
            Check::contains(
                h.getMaHopDong() + " " + h.getMaKhach() + " " + h.getMaPhong() + " " + status(h), key))
            out.add(h);
        n = n->next;
    }
    LinkedList<Contract>::Node *a = out.getHead();
    while (a) {
        LinkedList<Contract>::Node *b = a->next;
        while (b) {
            std::string x = sort == 1   ? a->data.getNgayBatDau()
                            : sort == 2 ? a->data.getMaPhong()
                                        : a->data.getMaHopDong();
            std::string y = sort == 1   ? b->data.getNgayBatDau()
                            : sort == 2 ? b->data.getMaPhong()
                                        : b->data.getMaHopDong();
            if (x > y) {
                Contract t = a->data;
                a->data = b->data;
                b->data = t;
            }
            b = b->next;
        }
        a = a->next;
    }
    return out;
}
bool ContractBLL::save(const std::string &actor, const std::string a[12], std::string &out) {
    if (!d.canRoom(actor, a[2])) {
        out = "Phong khong ton tai/ngoai khu vuc.";
        return false;
    }
    Room *r = d.findRoom(a[2]);
    Contract *h = d.findContract(a[0]);
    long long coc, gia, han;
    if (!Check::id(a[0]) || !Check::date(a[3]) || !Check::date(a[4]) || !Check::date(a[5]) ||
        a[3] > a[4] || a[4] > a[5] || a[3] > d.homNay || a[5] < d.homNay ||
        !Check::number(a[6], coc, 0, 1000000000000LL) || !Check::number(a[7], gia, 1, 1000000000LL) ||
        !Check::number(a[8], han, 1, 28) || (!a[9].empty() && !Check::text(a[9]))) {
        out = "Kiem tra ngay lap <= ngay bat dau <= het han; ngay lap <= hom nay <= het han; coc >=0, "
              "gia >0, han thu 1-28.";
        return false;
    }
    bool nhapBanGiao = !a[10].empty() || !a[11].empty();
    long long dienBanGiao = 0;
    long long nuocBanGiao = 0;

    if (nhapBanGiao) {
        if (!Check::number(a[10], dienBanGiao, 0, 1000000000LL) ||
            !Check::number(a[11], nuocBanGiao, 0, 1000000000LL)) {
            out = "Can nhap du hai chi so dien va nuoc ban giao, tu 0 den 1 ty.";
            return false;
        }

        if (a[4] > d.homNay) {
            out = "Chua den ngay nhan phong de ghi chi so ban giao.";
            return false;
        }
    }

    bool daCoHoaDon = false;
    if (h) {
        for (auto *dong = d.dsHoaDon.getHead(); dong; dong = dong->next) {
            if (dong->data.getMaHopDong() == h->getMaHopDong()) {
                daCoHoaDon = true;
                break;
            }
        }
    }

    if (h && h->daGhiChiSoBanGiao() && !nhapBanGiao) {
        out = "Hop dong da ghi chi so ban giao. Hay giu du hai chi so.";
        return false;
    }

    if (nhapBanGiao && daCoHoaDon) {
        if (!h->daGhiChiSoBanGiao() ||
            dienBanGiao != h->getDienBanGiao() ||
            nuocBanGiao != h->getNuocBanGiao()) {
            out = "Hop dong da co hoa don. Khong the doi chi so ban giao.";
            return false;
        }
    }

    if (nhapBanGiao && !daCoHoaDon) {
        Invoice *lanCuoi = d.lastInvoice(a[2]);
        long long dienToiThieu = lanCuoi ? lanCuoi->getDienMoi() : r->getDienGoc();
        long long nuocToiThieu = lanCuoi ? lanCuoi->getNuocMoi() : r->getNuocGoc();

        if (dienBanGiao < dienToiThieu || nuocBanGiao < nuocToiThieu) {
            out = "Chi so ban giao toi thieu: dien " + std::to_string(dienToiThieu) +
                ", nuoc " + std::to_string(nuocToiThieu) + ".";
            return false;
        }
    }
    if (h) {
        if (h->getKetThuc() || h->getHuy() || h->getMaPhong() != a[2] || h->getMaKhach() != a[1] ||
            h->getNgayBatDau() != a[4]) {
            out = "Hop dong ket thuc khong sua. Ma phong/ngay nhan phong co dinh; "
                  "doi dai dien bang nut rieng.";
            return false;
        }
        LinkedList<Invoice>::Node *b = d.dsHoaDon.getHead();
        while (b) {
            if (b->data.getMaHopDong() == a[0] &&
                (h->getGiaThue() != gia || h->getTienCoc() != coc || a[5] < b->data.getDenNgay())) {
                out = "Da co hoa don: khong doi gia/coc; khong rut het han truoc ky da "
                      "lap.";
                return false;
            }
            b = b->next;
        }
        if (!d.begin(out))
            return false;
        h->setNgayLap(a[3]);
        h->setNgayHetHan(a[5]);
        h->setTienCoc(coc);
        h->setGiaThue(gia);
        h->setHanThu(static_cast<int>(han));
        h->setGhiChu(a[9]);
        if (nhapBanGiao) {
            h->setChiSoBanGiao(dienBanGiao, nuocBanGiao);
        }
    } else {
        Person *p = d.findPerson(a[1]);
        if (!r->getSuDung() || r->getTrangThai() != "Trong" || d.currentContract(a[2]) ||
            r->getSucChua() < 1 || r->getDienTich100() < 1) {
            out = "Can phong Trong, da cap nhat dien tich va suc chua.";
            return false;
        }
        if (!p || p->getRole() != "TENANT" || !p->getHoatDong() || d.openStay(a[1]) ||
            !d.canTenant(actor, *static_cast<Tenant *>(p)) || !Check::cccd(p->getCccd()) ||
            !Check::text(p->getDiaChi())) {
            out = "Chon khach thuoc pham vi, dang hoat dong, chua o phong va du "
                  "CCCD/dia chi.";
            return false;
        }
        LinkedList<Contract>::Node *old = d.dsHopDong.getHead();
        while (old) {
            if (old->data.getMaPhong() == a[2] && !old->data.getHuy() &&
                !old->data.getNgayTra().empty() && a[4] <= old->data.getNgayTra()) {
                out = "Ngay nhan phong phai sau ngay tra cua hop dong truoc (khong "
                      "trung ngay tinh tien).";
                return false;
            }
            old = old->next;
        }
        if (!d.begin(out))
            return false;
        Contract c(a[0], a[1], a[1], a[2], actor, a[3], a[4], a[5], coc, gia, static_cast<int>(han));
        c.setGhiChu(a[9]);
        if (nhapBanGiao) {
             c.setChiSoBanGiao(dienBanGiao, nuocBanGiao);
        }
        d.dsHopDong.add(c);
        d.dsLuuTru.add(Stay(d.newStayId(), a[1], a[2], a[0], a[4], ""));
        r->setTrangThai("DaThue");
    }
    if (!d.commit(out))
        return false;
    out = "Da luu hop dong va cac lien ket TXT.";
    return true;
}
bool ContractBLL::cancel(const std::string &actor, const std::string &id, std::string &out) {
    Contract *h = d.findContract(id);
    if (!h || !d.canRoom(actor, h->getMaPhong()) || h->getKetThuc() || h->getHuy()) {
        out = "Khong the huy hop dong nay.";
        return false;
    }
    if (h->getNgayBatDau() < d.homNay) {
        out = "Chi huy hop dong nhap nham ngay nhan phong. Hop dong da o can Quyet "
              "toan/Tra phong.";
        return false;
    }
    LinkedList<Invoice>::Node *b = d.dsHoaDon.getHead();
    while (b) {
        if (b->data.getMaHopDong() == id) {
            out = "Da co hoa don, khong xoa/huy lich su. Hay tra phong.";
            return false;
        }
        b = b->next;
    }
    if (!d.begin(out))
        return false;
    h->setKetThuc(true);
    h->setHuy(true);
    h->setNgayTra(d.homNay);
    d.findRoom(h->getMaPhong())->setTrangThai("Trong");
    int index = 0;
    LinkedList<Stay>::Node *s = d.dsLuuTru.getHead();
    while (s) {
        LinkedList<Stay>::Node *next = s->next;
        bool removed = false;
        if (s->data.getMaHopDong() == id && s->data.getNgayRa().empty()) {
            if (s->data.getNgayVao() >= d.homNay) {
                d.dsLuuTru.removeAt(index);
                removed = true;
            } else
                s->data.setNgayRa(d.homNay);
        }
        if (!removed)
            index++;
        s = next;
    }
    if (!d.commit(out))
        return false;
    out = "Da huy hop dong nhap nham va giai phong phong; ban ghi huy van duoc "
          "giu.";
    return true;
}
bool ContractBLL::changeRepresentative(const std::string &actor, const std::string &id,
                                       const std::string &person, std::string &out) {
    Contract *h = d.findContract(id);
    Stay *s = d.openStay(person);
    if (!h || !d.canRoom(actor, h->getMaPhong()) || h->getKetThuc() || !s || s->getMaHopDong() != id ||
        h->getMaKhach() == person) {
        out = "Nguoi thay the phai dang o cung hop dong, hop dong chua ket thuc.";
        return false;
    }
    if (!d.begin(out))
        return false;
    h->setMaKhach(person);
    if (!d.commit(out))
        return false;
    out = "Da doi dai dien; ma nguoi ky goc va lich su van duoc giu.";
    return true;
}
bool ContractBLL::moveTenant(const std::string &actor, const std::string &person,
                             const std::string &room, const std::string &ngay, std::string &out) {
    Person *p = d.findPerson(person);
    Room *r = d.findRoom(room);
    Contract *h = d.currentContract(room);
    Stay *old = d.openStay(person);
    if (!p || p->getRole() != "TENANT" || !p->getHoatDong() ||
        !d.canTenant(actor, *static_cast<Tenant *>(p)) || !d.canRoom(actor, room) || !r ||
        !r->getSuDung() || !h || h->getNgayHetHan() < d.homNay) {
        out = "Chon khach thuoc quyen va phong co hop dong dang thue chua het han.";
        return false;
    }
    if (!Check::cccd(p->getCccd()) || !Check::text(p->getDiaChi()) || !Check::date(ngay) ||
        ngay > d.homNay || ngay < h->getNgayBatDau() || r->getSucChua() < 1 ||
        d.countPeople(room) >= r->getSucChua()) {
        out = "Ho so/Ngay vao khong hop le hoac phong da du suc chua.";
        return false;
    }
    if (old) {
        Contract *c = d.findContract(old->getMaHopDong());
        if (!d.canRoom(actor, old->getMaPhong()) || old->getMaPhong() == room ||
            ngay < old->getNgayVao() || (c && c->getMaKhach() == person)) {
            out = "Khong chuyen nguoi dai dien (can doi dai dien truoc), khong "
                  "chuyen trung phong/nguoc ngay.";
            return false;
        }
    }
    if (!d.begin(out))
        return false;
    if (old)
        old->setNgayRa(ngay);
    d.dsLuuTru.add(Stay(d.newStayId(), person, room, h->getMaHopDong(), ngay, ""));
    if (!d.commit(out))
        return false;
    out = old ? "Da chuyen phong, giu lich su phong cu." : "Da them thanh vien vao phong.";
    return true;
}
LinkedList<Stay> ContractBLL::getStays(const std::string &actor, const std::string &key) {
    LinkedList<Stay> out;
    Person *p = d.findPerson(actor);
    if (!p || !p->getHoatDong() || p->getTaiKhoan() != "Mo")
        return out;
    LinkedList<Stay>::Node *n = d.dsLuuTru.getHead();
    while (n) {
        Stay &s = n->data;
        if ((d.canRoom(actor, s.getMaPhong()) || s.getMaKhach() == actor) &&
            Check::contains(s.getMaLuuTru() + " " + s.getMaKhach() + " " + s.getMaPhong() + " " +
                                s.getMaHopDong(),
                            key))
            out.add(s);
        n = n->next;
    }
    return out;
}
bool ContractBLL::editStay(const std::string &actor, const std::string a[3], std::string &out) {
    Stay *s = d.findStay(a[0]);
    if (!d.isLandlord(actor) || !s) {
        out = "Chi chu tro duoc sua ngay luu tru.";
        return false;
    }
    Contract *h = d.findContract(s->getMaHopDong());
    Person *p = d.findPerson(s->getMaKhach());
    if (!Check::date(a[1]) || a[1] < h->getNgayBatDau() || a[1] > d.homNay ||
        (!a[2].empty() && (!Check::date(a[2]) || a[2] < a[1] || a[2] > d.homNay)) ||
        (h->getKetThuc() && (a[2].empty() || a[2] > h->getNgayTra()))) {
        out = "Khoang ngay luu tru khong hop le.";
        return false;
    }
    if (a[2].empty()) {
        Stay *open = d.openStay(s->getMaKhach());
        Room *r = d.findRoom(s->getMaPhong());
        if (!p->getHoatDong() || h->getKetThuc() || (open && open != s) ||
            (s->getNgayRa() != "" &&
             (r->getSucChua() < 1 || d.countPeople(s->getMaPhong()) >= r->getSucChua()))) {
            out = "Khong the mo lai luu tru: dang o noi khac/het suc chua/hop dong "
                  "ket thuc.";
            return false;
        }
    } else if (s->getNgayRa().empty() && h->getMaKhach() == s->getMaKhach()) {
        out = "Hay doi dai dien hoac tra phong truoc khi dong luu tru nay.";
        return false;
    }
    if (!d.begin(out))
        return false;
    s->setNgayVao(a[1]);
    s->setNgayRa(a[2]);
    if (!d.commit(out))
        return false;
    out = "Da cap nhat ngay luu tru.";
    return true;
}
bool ContractBLL::deleteStay(const std::string &actor, const std::string &id, std::string &out) {
    Stay *s = d.findStay(id);
    if (!d.isLandlord(actor) || !s) {
        out = "Chi chu tro duoc xoa luu tru nhap nham.";
        return false;
    }
    Contract *h = d.findContract(s->getMaHopDong());
    if (h->getMaKhach() == s->getMaKhach() || h->getMaKhachGoc() == s->getMaKhach()) {
        out = "Khong xoa luu tru cua dai dien/nguoi ky goc.";
        return false;
    }
    LinkedList<Invoice>::Node *b = d.dsHoaDon.getHead();
    while (b) {
        if (b->data.getMaHopDong() == h->getMaHopDong()) {
            out = "Da co hoa don. Giu lich su; chi sua ngay khi co can cu.";
            return false;
        }
        b = b->next;
    }
    if (!d.begin(out))
        return false;
    int i = 0;
    LinkedList<Stay>::Node *n = d.dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaLuuTru() == id) {
            d.dsLuuTru.removeAt(i);
            break;
        }
        i++;
        n = n->next;
    }
    if (!d.commit(out))
        return false;
    out = "Da xoa luu tru nhap nham chua phat sinh hoa don.";
    return true;
}
bool ContractBLL::checkout(const std::string &actor, const std::string a[6], std::string &out,
                           const std::string &expected) {
    Contract *h = d.currentContract(a[0]);
    if (!h || !d.canRoom(actor, a[0])) {
        out = "Khong tim thay hop dong dang o/khong co quyen.";
        return false;
    }
    if (!expected.empty() && h->getMaHopDong() != expected) {
        out = "Hay chon dung hop dong dang thue cua phong.";
        return false;
    }

    const std::string &ngayTra = a[5];
    if (!d.kiemTraNgayTra(*h, ngayTra, out)) {
        return false;
    }

    const std::string kyTra = ngayTra.substr(0, 7);
    long long e, w, deduct;
    if (!Check::number(a[1], e, 0, 1000000000LL) || !Check::number(a[2], w, 0, 1000000000LL) ||
        !Check::number(a[3], deduct, 0, h->getTienCoc()) || (deduct > 0 && !Check::text(a[4])) ||
        (!a[4].empty() && !Check::text(a[4]))) {
        out = "Chi so/khau tru khong hop le; khau tru >0 can ly do, khong vuot coc.";
        return false;
    }
    Invoice *last = d.lastInvoice(a[0]);
    Invoice *monthly = d.monthlyInvoice(h->getMaHopDong(), kyTra);
    if (!monthly || !last || last->getMaHopDong() != h->getMaHopDong() || last->getDienMoi() != e ||
        last->getNuocMoi() != w) {
        out = "Can Lap/Cap nhat hoa don quyet toan theo dung chi so cuoi, roi "
              "thanh toan truoc.";
        return false;
    }
    LinkedList<Invoice>::Node *b = d.dsHoaDon.getHead();
    while (b) {
        if (b->data.getMaHopDong() == h->getMaHopDong() && !b->data.getDaThanhToan()) {
            out = "Con hoa don chua thanh toan.";
            return false;
        }
        b = b->next;
    }

    if (d.nextPeriod(*h) <= kyTra) {
        out = "Con ky thang chua lap hoa don.";
        return false;
    }

    if (!d.kiemTraTienPhongKyTruoc(*h, kyTra, out)) {
         return false;
    }
    
    const std::string kyTraPhong = kyTra;
std::string tuNgay = kyTraPhong + "-01";
if (tuNgay < h->getNgayBatDau()) {
    tuNgay = h->getNgayBatDau();
}

long long tienThuePhaiThu = Check::rent(h->getGiaThue(), tuNgay, ngayTra);
long long tienThueDaThu = 0;

for (auto *dong = d.dsHoaDon.getHead(); dong; dong = dong->next) {
    const Invoice &hoaDon = dong->data;
    if (hoaDon.getMaHopDong() == h->getMaHopDong() &&
        hoaDon.getKy() == kyTraPhong &&
        hoaDon.getDaThanhToan()) {
        tienThueDaThu += hoaDon.getTienPhong();
    }
}

if (tienThueDaThu < tienThuePhaiThu) {
    long long conThieu = tienThuePhaiThu - tienThueDaThu;
    out = "Con thieu " + std::to_string(conThieu) +
          " VND tien phong tinh den ngay " + ngayTra + ".";
    return false;
}
    long long refund = 0;
    if (tienThueDaThu > tienThuePhaiThu) {
        refund = tienThueDaThu - tienThuePhaiThu;
    }
    if (!d.begin(out))
        return false;
    h->setKetThuc(true);
    h->setNgayTra(ngayTra);
    h->setTienKhauTru(deduct);
    h->setTienHoanCoc(h->getTienCoc() - deduct);
    h->setTienHoanThue(refund);
    h->setLyDo(a[4]);
    d.findRoom(a[0])->setTrangThai("Trong");
    LinkedList<Stay>::Node *n = d.dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaHopDong() == h->getMaHopDong() && n->data.getNgayRa().empty())
            n->data.setNgayRa(ngayTra);
        n = n->next;
    }
    long long coc = h->getTienHoanCoc();
    if (!d.commit(out))
        return false;
    out = "Da tra phong. Hoan coc: " + std::to_string(coc) +
          " VND; hoan tien thue tra truoc: " + std::to_string(refund) +
          " VND. Tai khoan/lich su duoc giu.";
    return true;
}
bool ContractBLL::exportList(const std::string &actor, const std::string &path, const std::string &key,
                             bool stays, std::string &out) {
    Person *p = d.findPerson(actor);
    if (!p || !p->getHoatDong() || p->getTaiKhoan() != "Mo") {
        out = "Can dang nhap.";
        return false;
    }
    std::string text;
    if (stays) {
        text = "Ma LS|Ma khach|Ma phong|Ma HD|Ngay vao|Ngay ra\n";
        LinkedList<Stay> rows = getStays(actor, key);
        LinkedList<Stay>::Node *n = rows.getHead();
        while (n) {
            Stay &s = n->data;
            text += s.getMaLuuTru() + "|" + s.getMaKhach() + "|" + s.getMaPhong() + "|" +
                    s.getMaHopDong() + "|" + s.getNgayVao() + "|" + s.getNgayRa() + "\n";
            n = n->next;
        }
    } else {
        text = "Ma HD|Dai dien|Nguoi ky goc|Phong|Ngay lap|Bat dau|Het han|Gia "
               "thue|Coc|Trang thai|Ngay tra|Hoan coc|Khau tru|Hoan thue\n";
        LinkedList<Contract> rows = getList(actor, key);
        LinkedList<Contract>::Node *n = rows.getHead();
        while (n) {
            Contract &h = n->data;
            text += h.getMaHopDong() + "|" + h.getMaKhach() + "|" + h.getMaKhachGoc() + "|" +
                    h.getMaPhong() + "|" + h.getNgayLap() + "|" + h.getNgayBatDau() + "|" +
                    h.getNgayHetHan() + "|" + std::to_string(h.getGiaThue()) + "|" +
                    std::to_string(h.getTienCoc()) + "|" + status(h) + "|" + h.getNgayTra() + "|" +
                    std::to_string(h.getTienHoanCoc()) + "|" + std::to_string(h.getTienKhauTru()) + "|" +
                    std::to_string(h.getTienHoanThue()) + "\n";
            n = n->next;
        }
    }
    if (!d.hopDongDAL.exportText(path, text, out))
        return false;
    out = "Da xuat bao cao TXT theo quyen truy cap.";
    return true;
}
