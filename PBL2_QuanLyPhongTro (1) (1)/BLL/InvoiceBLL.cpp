#include "InvoiceBLL.h"
#include "Check.h"
InvoiceBLL::InvoiceBLL(DataStore &data) : d(data) {}
const Invoice *InvoiceBLL::getInvoice(const std::string &actor, const std::string &id) {
    Invoice *b = d.findInvoice(id);
    if (!b)
        return 0;
    Contract *h = d.findContract(b->getMaHopDong());
        if (!h || !d.canContract(actor, *h))
            return 0;

        if (d.isStaff(actor))
            return b;

        const std::string tuNgay = b->getTuNgay();
        const std::string denNgay = b->getDenNgay();

        if (!Check::date(tuNgay) || !Check::date(denNgay) || tuNgay > denNgay)
            return 0;

        for (auto *n = d.dsLuuTru.getHead(); n; n = n->next) {
            const Stay &luuTru = n->data;

            if (luuTru.getMaKhach() != actor ||
                luuTru.getMaHopDong() != b->getMaHopDong())
                continue;

            const std::string ngayVao = luuTru.getNgayVao();
            const std::string ngayRa = luuTru.getNgayRa();

            if (ngayVao <= denNgay && (ngayRa.empty() || ngayRa >= tuNgay))
                return b;
        }

        return 0;
}
std::string InvoiceBLL::getRoomCode(const std::string &actor, const std::string &invoice) {
    const Invoice *b = getInvoice(actor, invoice);
    if (!b)
        return "";
    Contract *h = d.findContract(b->getMaHopDong());
    return h ? h->getMaPhong() : "";
}
std::string InvoiceBLL::suggestedPeriod(const std::string &actor, const std::string &room) {
    Contract *h = d.currentContract(room);
    return h && d.canRoom(actor, room) ? d.nextPeriod(*h) : "";
}
std::string InvoiceBLL::state(const Invoice &b) const {
    return b.getDaThanhToan()               ? "Da thanh toan"
           : d.homNay > b.getHanThanhToan() ? "Qua han"
                                            : "Chua thanh toan";
}
LinkedList<Invoice> InvoiceBLL::getList(const std::string &actor, const std::string &key, int sort) {
    LinkedList<Invoice> out;
    LinkedList<Invoice>::Node *n = d.dsHoaDon.getHead();
    while (n) {
        Invoice &b = n->data;
        if (getInvoice(actor, b.getMaHoaDon()) &&
            Check::contains(b.getMaHoaDon() + " " + getRoomCode(actor, b.getMaHoaDon()) + " " +
                                b.getKy() + " " + b.getMaHopDong() + " " + state(b) +
                                (b.getDaThanhToan() ? "" : " Chua thanh toan"),
                            key))
            out.add(b);
        n = n->next;
    }
    LinkedList<Invoice>::Node *a = out.getHead();
    while (a) {
        LinkedList<Invoice>::Node *b = a->next;
        while (b) {
            bool move = sort == 1   ? a->data.getKy() > b->data.getKy()
                        : sort == 2 ? a->data.getTongTien() > b->data.getTongTien()
                                    : a->data.getMaHoaDon() > b->data.getMaHoaDon();
            if (move) {
                Invoice t = a->data;
                a->data = b->data;
                b->data = t;
            }
            b = b->next;
        }
        a = a->next;
    }
    return out;
}
std::string InvoiceBLL::details(const std::string &actor, const std::string &id) {
    const Invoice *b = getInvoice(actor, id);
    if (!b)
        return "Khong co quyen/tim thay hoa don.";
    return "Hoa don: " + id + " | Phong: " + getRoomCode(actor, id) +
           "\r\nHop dong: " + b->getMaHopDong() + " | Ky: " + b->getKy() + " | Loai: " + b->getLoai() +
           "\r\nTu ngay: " + b->getTuNgay() + " den " + b->getDenNgay() +
           "\r\nNgay chot chi so: " + b->getNgayChot() +
           "\r\nTien phong: " + std::to_string(b->getTienPhong()) +
           " VND\r\nDien: " + std::to_string(b->getDienCu()) + " -> " + std::to_string(b->getDienMoi()) +
           " | Gia: " + std::to_string(b->getGiaDien()) +
           " | Tien: " + std::to_string((b->getDienMoi() - b->getDienCu()) * b->getGiaDien()) +
           "\r\nNuoc: " + std::to_string(b->getNuocCu()) + " -> " + std::to_string(b->getNuocMoi()) +
           " | Gia: " + std::to_string(b->getGiaNuoc()) +
           " | Tien: " + std::to_string((b->getNuocMoi() - b->getNuocCu()) * b->getGiaNuoc()) +
           "\r\nPhi dich vu: " + std::to_string(b->getPhiDichVu()) +
           "\r\nTONG TIEN: " + std::to_string(b->getTongTien()) +
           " VND\r\nHan thanh toan: " + b->getHanThanhToan() + "\r\nTrang thai: " + state(*b) +
           "\r\nNgay thu: " + b->getNgayThanhToan() + " | Nguoi thu: " + b->getMaNguoiThu();
}
bool InvoiceBLL::save(const std::string &actor, const std::string a[7], bool edit, std::string &out) {
    return writeBill(actor, a, edit, false, out);
}
bool InvoiceBLL::writeBill(const std::string &actor, const std::string a[7], bool edit, bool final,
                           std::string &out) {
    if (!d.canRoom(actor, a[1])) {
        out = "Khong co quyen lap/sua hoa don phong nay.";
        return false;
    }
    Invoice *old = d.findInvoice(a[0]);
    if ((edit && !old) || (!edit && old) || !Check::id(a[0])) {
        out = "Ma hoa don khong hop le/da ton tai/khong tim thay.";
        return false;
    }
    Contract *h = edit ? d.findContract(old->getMaHopDong()) : d.currentContract(a[1]);
    Room *r = d.findRoom(a[1]);
    if (!h || h->getKetThuc() || h->getHuy() || h->getMaPhong() != a[1] || !r->getSuDung() ||
        r->getSucChua() < 1 || r->getDienTich100() < 1) {
        out = "Can hop dong chua ket thuc va phong du dien tich/suc chua.";
        return false;
    }
    if (d.homNay < h->getNgayBatDau()) {
    out = "Phong " + a[1] + " chua den ngay nhan phong. "
          "Co the lap hoa don tu ngay " + h->getNgayBatDau() + ".";
    return false;
}
    Invoice *last = d.lastInvoice(a[1]);
    if (edit && (old->getDaThanhToan() || old != last || a[2] != old->getKy())) {
        out = "Chi sua hoa don CHUA thanh toan, moi nhat cua phong; ky co dinh.";
        return false;
    }
    if (!Check::month(a[2]) || a[2] > d.homNay.substr(0, 7) || a[2] < h->getNgayBatDau().substr(0, 7) ||
        a[2] > h->getNgayHetHan().substr(0, 7)) {
        out = "Ky YYYY-MM nam trong hop dong va khong vuot thang hien tai.";
        return false;
    }
    if (!edit && a[2] != d.nextPeriod(*h)) {
        out = "Khong bo ky/trung ky. Ky can lap tiep: " + d.nextPeriod(*h);
        return false;
    }
    
    if (!edit && !d.kiemTraTienPhongKyTruoc(*h, a[2], out)) {
        return false;
    }

    long long e, w, fee;
    if (!Check::number(a[3], e, 0, 1000000000LL) || !Check::number(a[4], w, 0, 1000000000LL) ||
        !Check::number(a[5], fee, 0, 1000000000LL) || !Check::date(a[6]) || a[6] > d.homNay ||
        a[6] < h->getNgayBatDau()) {
        out = "Chi so/phi la so nguyen >=0, toi da 1 ty; ngay chot <= hom nay va "
              ">= ngay nhan phong.";
        return false;
    }

    if (a[6].substr(0, 7) != a[2]) {
    out = "Ngay chot " + a[6] + " khong thuoc ky hoa don " + a[2] +
          ". Hay nhap ngay chot trong thang " + a[2] + ".";
    return false;
}

    bool cungHopDong = last && last->getMaHopDong() == h->getMaHopDong();

    long long ec;
    long long wc;

    if (edit) {
        ec = old->getDienCu();
        wc = old->getNuocCu();
    } else if (cungHopDong) {
        ec = last->getDienMoi();
        wc = last->getNuocMoi();
    } else {
        if (!h->daGhiChiSoBanGiao()) {
            out = "Can ghi chi so dien nuoc ban giao trong hop dong truoc khi lap hoa don dau.";
            return false;
        }
        ec = h->getDienBanGiao();
        wc = h->getNuocBanGiao();
    }

    Invoice *previous = edit ? d.findInvoice(old->getMaTruoc()) : last;
    
    if (e < ec) {
    out = "Chi so dien moi la " + std::to_string(e) +
          ", phai lon hon hoac bang " + std::to_string(ec) + " kWh.";
    return false;
}

if (w < wc) {
    out = "Chi so nuoc moi la " + std::to_string(w) +
          ", phai lon hon hoac bang " + std::to_string(wc) + " m3.";
    return false;
}

if (previous && a[6] < previous->getNgayChot()) {
    out = "Ngay chot " + a[6] +
          " phai tu " + previous->getNgayChot() + " tro di.";
    return false;
}

std::string kind = edit ? old->getLoai() : "THANG";
std::string tu = a[2] + "-01";
std::string den = Check::monthEnd(a[2]);
long long rent;

if (edit && !final) {
    tu = old->getTuNgay();
    den = old->getDenNgay();
    rent = old->getTienPhong();
} else {
    if (tu < h->getNgayBatDau())
        tu = h->getNgayBatDau();

    if (den > h->getNgayHetHan())
        den = h->getNgayHetHan();

    if (final && den > a[6])
        den = a[6];

    if (edit && kind == "CHOT") {
        rent = old->getTienPhong();
    } else {
        rent = Check::rent(h->getGiaThue(), tu, den);
    }
}       
    auto giaKy = r->giaTheoKy(a[2]);

    long long ge = edit ? old->getGiaDien() : giaKy.first;
    long long gw = edit ? old->getGiaNuoc() : giaKy.second;
    long long total = rent + (e - ec) * ge + (w - wc) * gw + fee;
    std::string prev = edit ? old->getMaTruoc() : last ? last->getMaHoaDon() : "";
    
    std::string hanThanhToan;

if (edit) {
    hanThanhToan = old->getHanThanhToan();
} else {
    hanThanhToan = Check::dueDate(a[2], h->getHanThu());

    if (hanThanhToan < h->getNgayBatDau()) {
        hanThanhToan = h->getNgayBatDau();
    }
}

if (!d.begin(out))
    return false;

Invoice bill(a[0], h->getMaHopDong(), a[2], edit ? old->getMaNguoiLap() : actor, ec, e, wc, w, ge,
             gw, rent, fee, total, false, "", "", kind, tu, den, a[6],
             hanThanhToan, prev);
    if (edit)
        *old = bill;
    else
        d.dsHoaDon.add(bill);
    if (!d.commit(out))
        return false;
    out = "Da luu hoa don. Tien phong: " + std::to_string(rent) + "; tong: " + std::to_string(total) +
          " VND.";
    return true;
}
bool InvoiceBLL::remove(const std::string &actor, const std::string &id, std::string &out) {
    Invoice *b = d.findInvoice(id);
    if (!b || !d.isStaff(actor) || !getInvoice(actor, id)) {
        out = "Khong co quyen/tim thay hoa don.";
        return false;
    }
    std::string room = getRoomCode(actor, id);
    if (b->getDaThanhToan() || d.lastInvoice(room) != b) {
        out = "Chi xoa hoa don chua thanh toan va moi nhat cua phong de giu dung "
              "chuoi chi so.";
        return false;
    }
    if (!d.begin(out))
        return false;
    int i = 0;
    LinkedList<Invoice>::Node *n = d.dsHoaDon.getHead();
    while (n) {
        if (n->data.getMaHoaDon() == id) {
            d.dsHoaDon.removeAt(i);
            break;
        }
        i++;
        n = n->next;
    }
    if (!d.commit(out))
        return false;
    out = "Da xoa hoa don nhap nham; ky va chi so truoc duoc dung cho lan lap lai.";
    return true;
}
bool InvoiceBLL::pay(const std::string &actor, const std::string &id, std::string &out) {
    Invoice *b = d.findInvoice(id);
    if (!b || !d.isStaff(actor) || !getInvoice(actor, id)) {
        out = "Khong co quyen/tim thay hoa don.";
        return false;
    }
    if (b->getDaThanhToan()) {
        out = "Hoa don da thanh toan, khong xac nhan hai lan.";
        return false;
    }
    Contract *h = d.findContract(b->getMaHopDong());
    if (d.homNay < h->getNgayBatDau()) {
        out = "Chua den ngay bat dau hop dong.";
        return false;
    }
    if (!d.begin(out))
        return false;
    b->setDaThanhToan(true);
    b->setNgayThanhToan(d.homNay);
    b->setMaNguoiThu(actor);
    if (!d.commit(out))
        return false;
    out = "Da xac nhan nhan DU tien va luu TXT.";
    return true;
}
bool InvoiceBLL::finalBill(const std::string &actor, const std::string a[5], std::string &out,
                           const std::string &expected) {
    Contract *h = d.currentContract(a[0]);
    if (!h || !d.canRoom(actor, a[0])) {
        out = "Phong khong co hop dong dang o/khong co quyen.";
        return false;
    }
    if (!expected.empty() && h->getMaHopDong() != expected) {
        out = "Hay chon dung hop dong dang thue cua phong.";
        return false;
    }

    const std::string &ngayTra = a[4];
    if (!d.kiemTraNgayTra(*h, ngayTra, out)) {
        return false;
    }
    std::string ky = ngayTra.substr(0, 7);
    Invoice *monthly = d.monthlyInvoice(h->getMaHopDong(), ky);
    if (!monthly && d.nextPeriod(*h) != ky) {
        out = "Can lap du ky truoc, bat dau tu " + d.nextPeriod(*h);
        return false;
    }
    std::string raw[7] = {
        monthly ? monthly->getMaHoaDon() : d.newBillId(), a[0], ky, a[1], a[2], a[3], ngayTra};
    if (!monthly || !monthly->getDaThanhToan())
        return writeBill(actor, raw, monthly != 0, true, out);
    Invoice *last = d.lastInvoice(a[0]);
    Room *r = d.findRoom(a[0]);
    long long e, w, fee;
    if (!last || last->getMaHopDong() != h->getMaHopDong() ||
        !Check::number(a[1], e, last->getDienMoi(), 1000000000LL) ||
        !Check::number(a[2], w, last->getNuocMoi(), 1000000000LL) ||
        !Check::number(a[3], fee, 0, 1000000000LL)) {
        out = "Chi so cuoi khong duoc giam; phi bo sung >=0.";
        return false;
    }
    if (!last->getDaThanhToan()) {
        if (last->getLoai() != "CHOT") {
            out = "Can thanh toan hoa don con no.";
            return false;
        }
        raw[0] = last->getMaHoaDon();
        return writeBill(actor, raw, true, true, out);
    }
    std::string tuNgayTinhThue = ky + "-01";
if (tuNgayTinhThue < h->getNgayBatDau()) {
    tuNgayTinhThue = h->getNgayBatDau();
}

long long phaiThu = Check::rent(h->getGiaThue(), tuNgayTinhThue, ngayTra);
long long daThu = 0;

for (auto *dong = d.dsHoaDon.getHead(); dong; dong = dong->next) {
    const Invoice &hoaDon = dong->data;
    if (hoaDon.getMaHopDong() == h->getMaHopDong() &&
        hoaDon.getKy() == ky && hoaDon.getDaThanhToan()) {
        daThu += hoaDon.getTienPhong();
    }
}

long long tienThueBoSung = 0;
if (phaiThu > daThu) {
    tienThueBoSung = phaiThu - daThu;
}

if (e == last->getDienMoi() && w == last->getNuocMoi() &&
    fee == 0 && tienThueBoSung == 0) {
        out = "Chi so cuoi da du. Co the Tra phong sau khi thanh toan het no.";
        return true;
    }
    if (ngayTra < last->getNgayChot()) {
        out = "Ngay chot cuoi khong duoc truoc lan truoc.";
        return false;
    }
    auto giaKy = r->giaTheoKy(ky);
    long long ge = giaKy.first;
    long long gw = giaKy.second;

    long long total = tienThueBoSung
                    + (e - last->getDienMoi()) * ge
                    + (w - last->getNuocMoi()) * gw
                    + fee;
    std::string id = d.newBillId();
    Invoice b(id, h->getMaHopDong(), ky, actor, last->getDienMoi(), e, last->getNuocMoi(), w,
              ge, gw, tienThueBoSung, fee, total, false, "", "", "CHOT", ky + "-01",
              ngayTra, ngayTra, d.homNay, last->getMaHoaDon());
    if (b.getTuNgay() < h->getNgayBatDau())
        b.setTuNgay(h->getNgayBatDau());
    if (!d.begin(out))
        return false;
    d.dsHoaDon.add(b);
    if (!d.commit(out))
        return false;
    out = "Da tao hoa don bo sung " + id + ": " + std::to_string(total) +
          " VND. Hay thanh toan truoc khi Tra phong.";
    return true;
}
LinkedList<Room> InvoiceBLL::roomsForPeriod(const std::string &actor, const std::string &ky) {
    LinkedList<Room> out;
    if (!d.isStaff(actor) || !Check::month(ky) || ky > d.homNay.substr(0, 7))
        return out;
    LinkedList<Room>::Node *n = d.dsPhong.getHead();
    while (n) {
        Contract *h = d.currentContract(n->data.getMaPhong());
        if (h && h->getNgayBatDau() <= d.homNay && d.canRoom(actor, h->getMaPhong()) &&
            d.nextPeriod(*h) == ky && ky <= h->getNgayHetHan().substr(0, 7))
            out.add(n->data);
        n = n->next;
    }
    return out;
}
static Report *rowFor(LinkedList<Report> &ds, const std::string &month) {
    LinkedList<Report>::Node *n = ds.getHead();
    while (n) {
        if (n->data.getThang() == month)
            return &n->data;
        n = n->next;
    }
    ds.add(Report(month));
    n = ds.getHead();
    while (n->next)
        n = n->next;
    return &n->data;
}
LinkedList<Report> InvoiceBLL::getReport(const std::string &actor, bool theoNam) {
    LinkedList<Report> out;
    if (!d.isLandlord(actor))
        return out;
    LinkedList<Invoice>::Node *n = d.dsHoaDon.getHead();
    while (n) {
        Invoice &b = n->data;
        Report *r = rowFor(out, b.getDaThanhToan() ? b.getNgayThanhToan().substr(0, theoNam ? 4 : 7)
                                                   : b.getKy().substr(0, theoNam ? 4 : 7));
        if (b.getDaThanhToan()) {
            r->setSoHoaDon(r->getSoHoaDon() + 1);
            r->setDoanhThu(r->getDoanhThu() + b.getTongTien());
        } else
            r->setConNo(r->getConNo() + b.getTongTien());
        n = n->next;
    }
    LinkedList<Contract>::Node *c = d.dsHopDong.getHead();
    while (c) {
        if (c->data.getKetThuc() && !c->data.getHuy() && c->data.getTienHoanThue() > 0) {
            Report *r = rowFor(out, c->data.getNgayTra().substr(0, theoNam ? 4 : 7));
            r->setHoanThue(r->getHoanThue() + c->data.getTienHoanThue());
        }
        c = c->next;
    }
    LinkedList<Report>::Node *a = out.getHead();
    while (a) {
        LinkedList<Report>::Node *b = a->next;
        while (b) {
            if (a->data.getThang() > b->data.getThang()) {
                Report t = a->data;
                a->data = b->data;
                b->data = t;
            }
            b = b->next;
        }
        a = a->next;
    }
    LinkedList<Report>::Node *q = out.getHead();
    while (q) {
        q->data.setThuRong(q->data.getDoanhThu() - q->data.getHoanThue());
        q = q->next;
    }
    return out;
}
bool InvoiceBLL::exportList(const std::string &actor, const std::string &path, const std::string &key,
                            std::string &out) {
    Person *p = d.findPerson(actor);
    if (!p || !p->getHoatDong() || p->getTaiKhoan() != "Mo") {
        out = "Can dang nhap.";
        return false;
    }
    LinkedList<Invoice> rows = getList(actor, key);
    std::string text = "BAO CAO HOA DON (VND)\n";
    LinkedList<Invoice>::Node *n = rows.getHead();
    while (n) {
        text += details(actor, n->data.getMaHoaDon()) + "\r\n--------------------\r\n";
        n = n->next;
    }
    if (d.isLandlord(actor) && !key.empty()) {
    long long daThu = 0;
    long long conNo = 0;

    for (auto *dong = rows.getHead(); dong; dong = dong->next) {
        const Invoice &hoaDon = dong->data;

        if (hoaDon.getDaThanhToan()) {
            daThu += hoaDon.getTongTien();
        } else {
            conNo += hoaDon.getTongTien();
        }
    }

    text += "\r\nTONG CAC HOA DON DA LOC\r\n";
    text += "Tu khoa: " + key + "\r\n";
    text += "Da thu tren hoa don: " + std::to_string(daThu) + " VND\r\n";
    text += "Con no tren hoa don: " + std::to_string(conNo) + " VND\r\n";
} else if (d.isLandlord(actor)) {
        for (int k = 0; k < 2; k++) {
            text += k == 0 ? "\r\nThang|Da thu|Hoan thue|Thu rong|Cong no theo ky\n"
                           : "\r\nNam|Da thu|Hoan thue|Thu rong|Cong no theo ky\n";
            LinkedList<Report> reports = getReport(actor, k == 1);
            LinkedList<Report>::Node *q = reports.getHead();
            while (q) {
                Report &r = q->data;
                text += r.getThang() + "|" + std::to_string(r.getDoanhThu()) + "|" +
                        std::to_string(r.getHoanThue()) + "|" + std::to_string(r.getThuRong()) + "|" +
                        std::to_string(r.getConNo()) + "\n";
                q = q->next;
            }
        }
    }
    if (!d.hoaDonDAL.exportText(path, text, out))
        return false;
    out = "Da xuat hoa don theo quyen, khong chua thong tin tai khoan.";
    return true;
}
