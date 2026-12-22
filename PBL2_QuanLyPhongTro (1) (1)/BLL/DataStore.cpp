#include "DataStore.h"
#include "Check.h"
static bool sai(std::string &loi, const std::string &s) {
    loi = "Du lieu khong hop le: " + s;
    return false;
}
DataStore::DataStore(const std::string &folder, const std::string &ngay)
    : phongDAL(folder), nguoiDAL(folder), hopDongDAL(folder), hoaDonDAL(folder), thuMuc(folder),
      homNay(ngay), daDoc(false), choPhepGhi(false) {}
DataStore::~DataStore() {
    freePeople(dsNguoi);
    freePeople(nguoiCu);
}
void DataStore::setToday(const std::string &s) {
    homNay = s;
}
std::string DataStore::today() const {
    return homNay;
}
std::string DataStore::directory() const {
    return thuMuc;
}
void DataStore::freePeople(LinkedList<Person *> &ds) {
    LinkedList<Person *>::Node *n = ds.getHead();
    while (n) {
        delete n->data;
        n = n->next;
    }
    ds.clear();
}
void DataStore::copyPeople(const LinkedList<Person *> &src, LinkedList<Person *> &dst) {
    freePeople(dst);
    const LinkedList<Person *>::Node *n = src.getHead();
    while (n) {
        Person *p = n->data;
        // Sao chep doi tuong con, khong dung chung dia chi trong ban sao luu.
        if (p->getRole() == "TENANT")
            dst.add(new Tenant(*static_cast<Tenant *>(p)));
        else if (p->getRole() == "MANAGER")
            dst.add(new Manager(*static_cast<Manager *>(p)));
        else
            dst.add(new Landlord(*static_cast<Landlord *>(p)));
        n = n->next;
    }
}
void DataStore::clearBackup() {
    phongCu.clear();
    hopDongCu.clear();
    hoaDonCu.clear();
    luuTruCu.clear();
    freePeople(nguoiCu);
}
Person *DataStore::findPerson(const std::string &ma) const {
    const LinkedList<Person *>::Node *n = dsNguoi.getHead();
    while (n) {
        if (n->data->getMa() == ma)
            return n->data;
        n = n->next;
    }
    return 0;
}
Room *DataStore::findRoom(const std::string &ma) {
    LinkedList<Room>::Node *n = dsPhong.getHead();
    while (n) {
        if (n->data.getMaPhong() == ma)
            return &n->data;
        n = n->next;
    }
    return 0;
}
Contract *DataStore::findContract(const std::string &ma) {
    LinkedList<Contract>::Node *n = dsHopDong.getHead();
    while (n) {
        if (n->data.getMaHopDong() == ma)
            return &n->data;
        n = n->next;
    }
    return 0;
}
Invoice *DataStore::findInvoice(const std::string &ma) {
    LinkedList<Invoice>::Node *n = dsHoaDon.getHead();
    while (n) {
        if (n->data.getMaHoaDon() == ma)
            return &n->data;
        n = n->next;
    }
    return 0;
}
Stay *DataStore::findStay(const std::string &ma) {
    LinkedList<Stay>::Node *n = dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaLuuTru() == ma)
            return &n->data;
        n = n->next;
    }
    return 0;
}
Stay *DataStore::openStay(const std::string &ma) {
    LinkedList<Stay>::Node *n = dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaKhach() == ma && n->data.getNgayRa().empty())
            return &n->data;
        n = n->next;
    }
    return 0;
}
std::string DataStore::roomOf(const std::string &ma) {
    Stay *s = openStay(ma);
    return s ? s->getMaPhong() : "";
}
Contract *DataStore::currentContract(const std::string &ma) {
    LinkedList<Contract>::Node *n = dsHopDong.getHead();
    while (n) {
        if (n->data.getMaPhong() == ma && !n->data.getKetThuc() && !n->data.getHuy())
            return &n->data;
        n = n->next;
    }
    return 0;
}
Invoice *DataStore::lastInvoice(const std::string &ma) {
    Invoice *last = 0;
    LinkedList<Invoice>::Node *n = dsHoaDon.getHead();
    while (n) {
        Contract *h = findContract(n->data.getMaHopDong());
        if (h && h->getMaPhong() == ma)
            last = &n->data;
        n = n->next;
    }
    return last;
}
Invoice *DataStore::monthlyInvoice(const std::string &hd, const std::string &ky) {
    LinkedList<Invoice>::Node *n = dsHoaDon.getHead();
    while (n) {
        if (n->data.getMaHopDong() == hd && n->data.getKy() == ky && n->data.getLoai() == "THANG")
            return &n->data;
        n = n->next;
    }
    return 0;
}
std::string DataStore::nextPeriod(const Contract &hd) {
    std::string ky;
    LinkedList<Invoice>::Node *n = dsHoaDon.getHead();
    while (n) {
        if (n->data.getMaHopDong() == hd.getMaHopDong() && n->data.getLoai() == "THANG" &&
            n->data.getKy() > ky)
            ky = n->data.getKy();
        n = n->next;
    }
    return ky.empty() ? hd.getNgayBatDau().substr(0, 7) : Check::nextMonth(ky);
}
std::string DataStore::newStayId() {
    int i = dsLuuTru.size() + 1;
    while (findStay("LS" + std::to_string(i)))
        i++;
    return "LS" + std::to_string(i);
}
std::string DataStore::newBillId() {
    int i = dsHoaDon.size() + 1;
    while (findInvoice("H" + std::to_string(i)))
        i++;
    return "H" + std::to_string(i);
}
bool DataStore::kiemTraTienPhongKyTruoc(const Contract &hd,
                                        const std::string &kyMoc,
                                        std::string &loi) {
    for (std::string ky = hd.getNgayBatDau().substr(0, 7);
         ky < kyMoc; ky = Check::nextMonth(ky)) {

        std::string tu = ky + "-01";
        if (tu < hd.getNgayBatDau()) {
            tu = hd.getNgayBatDau();
        }

        long long phaiLap = Check::rent(
            hd.getGiaThue(), tu, Check::monthEnd(ky));

        long long daLap = 0;
        for (auto *n = dsHoaDon.getHead(); n; n = n->next) {
            const Invoice &bill = n->data;
            if (bill.getMaHopDong() == hd.getMaHopDong() &&
                bill.getKy() == ky) {
                daLap += bill.getTienPhong();
            }
        }

        if (daLap < phaiLap) {
            loi = "Hop dong " + hd.getMaHopDong() + " con thieu " +
                  std::to_string(phaiLap - daLap) +
                  " VND tien phong ky " + ky + ".";
            return false;
        }
    }

    return true;
}
int DataStore::countPeople(const std::string &ma) {
    int count = 0;
    LinkedList<Stay>::Node *n = dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaPhong() == ma && n->data.getNgayRa().empty() && n->data.getNgayVao() <= homNay)
            count++;
        n = n->next;
    }
    return count;
}
bool DataStore::isLandlord(const std::string &ma) const {
    Person *p = findPerson(ma);
    return p && p->getHoatDong() && p->getTaiKhoan() == "Mo" && p->getRole() == "LANDLORD";
}
bool DataStore::isStaff(const std::string &ma) const {
    Person *p = findPerson(ma);
    return p && p->getHoatDong() && p->getTaiKhoan() == "Mo" &&
           (p->getRole() == "MANAGER" || p->getRole() == "LANDLORD");
}
bool DataStore::canRoom(const std::string &ma, const std::string &code) {
    Room *r = findRoom(code);
    if (!r || !isStaff(ma))
        return false;
    return isLandlord(ma) || static_cast<Manager *>(findPerson(ma))->getKhuVuc() == r->getKhuVuc();
}
bool DataStore::canTenant(const std::string &ma, const Tenant &t) {
    if (!isStaff(ma))
        return false;
    if (isLandlord(ma))
        return true;
    std::string room = roomOf(t.getMa());
    return room.empty() ? t.getMaQuanLy() == ma : canRoom(ma, room);
}
bool DataStore::canContract(const std::string &ma, const Contract &hd) {
    if (canRoom(ma, hd.getMaPhong()))
        return true;
    Person *p = findPerson(ma);
    if (!p || !p->getHoatDong() || p->getTaiKhoan() != "Mo" || p->getRole() != "TENANT")
        return false;
    LinkedList<Stay>::Node *n = dsLuuTru.getHead();
    while (n) {
        if (n->data.getMaKhach() == ma && n->data.getMaHopDong() == hd.getMaHopDong())
            return true;
        n = n->next;
    }
    return false;
}
std::string DataStore::contractState(const Contract &h) const {
    if (h.getHuy())
        return "Da huy";
    if (h.getKetThuc())
        return "Da tra";
    if (homNay < h.getNgayBatDau())
        return "Chua bat dau";
    if (homNay > h.getNgayHetHan())
        return "Het han";
    if (Check::distance(homNay, h.getNgayHetHan()) <= 30)
        return "Sap het han";
    return "Dang thue";
}
bool DataStore::begin(std::string &loi) {
    if (!daDoc || !choPhepGhi) {
        loi = "Dang khoa ghi. Hay khoi dong lai de phuc hoi du lieu.";
        return false;
    }
    clearBackup();
    phongCu = dsPhong;
    hopDongCu = dsHopDong;
    hoaDonCu = dsHoaDon;
    luuTruCu = dsLuuTru;
    copyPeople(dsNguoi, nguoiCu);
    return true;
}
bool DataStore::writeAll(const std::string &duoi, std::string &loi) {
    // Thu ghi du ca 5 file de co the khoi phuc nhung file da ghi truoc do.
    bool ok = true;
    std::string e;
    if (!phongDAL.save(dsPhong, e, duoi)) {
        ok = false;
        loi = e;
    }
    if (!nguoiDAL.save(dsNguoi, e, duoi)) {
        ok = false;
        loi = e;
    }
    if (!hopDongDAL.save(dsHopDong, e, duoi)) {
        ok = false;
        loi = e;
    }
    if (!hoaDonDAL.save(dsHoaDon, e, duoi)) {
        ok = false;
        loi = e;
    }
    if (!hopDongDAL.saveStays(dsLuuTru, e, duoi)) {
        ok = false;
        loi = e;
    }
    return ok;
}
bool DataStore::commit(std::string &loi) {
    if (!validate(loi)) {
        dsPhong.swap(phongCu);
        dsNguoi.swap(nguoiCu);
        dsHopDong.swap(hopDongCu);
        dsHoaDon.swap(hoaDonCu);
        dsLuuTru.swap(luuTruCu);
        clearBackup();
        loi = "Da huy thay doi vi " + loi;
        return false;
    }
    std::string e;
    bool saved = phongDAL.save(phongCu, e, ".bak") && nguoiDAL.save(nguoiCu, e, ".bak") &&
                 hopDongDAL.save(hopDongCu, e, ".bak") && hoaDonDAL.save(hoaDonCu, e, ".bak") &&
                 hopDongDAL.saveStays(luuTruCu, e, ".bak");
    bool marked = false;
    if (saved)
        marked = phongDAL.marker(true, e);
    if (marked && writeAll("", e) && phongDAL.marker(false, e)) {
        clearBackup();
        return true;
    }
    dsPhong.swap(phongCu);
    dsNguoi.swap(nguoiCu);
    dsHopDong.swap(hopDongCu);
    dsHoaDon.swap(hoaDonCu);
    dsLuuTru.swap(luuTruCu);
    clearBackup();
    loi = "Khong luu duoc: " + e + ". Thao tac da huy.";
    if (marked) {
        std::string phucHoi;
        choPhepGhi = writeAll("", phucHoi) && phongDAL.marker(false, phucHoi);
        if (!choPhepGhi)
            loi += " Da khoa ghi; pending.txt se kich hoat phuc hoi luc khoi dong.";
    }
    return false;
}
bool DataStore::readAll(const std::string &duoi, bool &cu, std::string &loi) {
    if (!phongDAL.load(dsPhong, loi, duoi, &cu) || !nguoiDAL.load(dsNguoi, loi, duoi, &cu) ||
        !hopDongDAL.load(dsHopDong, loi, duoi, &cu) || !hoaDonDAL.load(dsHoaDon, loi, duoi, &cu))
        return false;
    if (cu && !RoomDAL::exists(thuMuc + "/stays.txt" + duoi))
        dsLuuTru.clear();
    else if (!hopDongDAL.loadStays(dsLuuTru, loi, duoi))
        return false;
    return true;
}
void DataStore::migrate() {
    LinkedList<Person *>::Node *p = dsNguoi.getHead();
    while (p) {
        if (p->data->getRole() == "TENANT") {
            Tenant *t = static_cast<Tenant *>(p->data);
            Person *q = findPerson(t->getMaQuanLy());
            if (!q || q->getRole() != "MANAGER")
                t->setMaQuanLy("");
            if (!t->getPhongCu().empty()) {
                Contract *h = currentContract(t->getPhongCu());
                if (h)
                    dsLuuTru.add(Stay(newStayId(), t->getMa(), h->getMaPhong(), h->getMaHopDong(),
                                      h->getNgayBatDau(), ""));
                t->setPhongCu("");
            }
        }
        p = p->next;
    }
    LinkedList<Contract>::Node *h = dsHopDong.getHead();
    while (h) {
        if (h->data.getKetThuc() && !h->data.getHuy()) {
            bool found = false;
            LinkedList<Stay>::Node *s = dsLuuTru.getHead();
            while (s) {
                if (s->data.getMaHopDong() == h->data.getMaHopDong())
                    found = true;
                s = s->next;
            }
            if (!found)
                dsLuuTru.add(Stay(newStayId(), h->data.getMaKhachGoc(), h->data.getMaPhong(),
                                  h->data.getMaHopDong(), h->data.getNgayBatDau(),
                                  h->data.getNgayTra()));
        }
        h = h->next;
    }
    LinkedList<Invoice>::Node *b = dsHoaDon.getHead();
    while (b) {
        Invoice &v = b->data;
        if (v.getTuNgay().empty()) {
            Contract *c = findContract(v.getMaHopDong());
            if (c) {
                std::string tu = v.getKy() + "-01", den = Check::monthEnd(v.getKy());
                if (tu < c->getNgayBatDau())
                    tu = c->getNgayBatDau();
                if (den > c->getNgayHetHan())
                    den = c->getNgayHetHan();
                v.setTuNgay(tu);
                v.setDenNgay(den);
                v.setNgayChot(v.getDaThanhToan() ? v.getNgayThanhToan() : (den > homNay ? homNay : den));
                v.setHanThanhToan(Check::dueDate(v.getKy(), c->getHanThu()));
                LinkedList<Invoice>::Node *a = dsHoaDon.getHead();
 
                Invoice *prev = 0;
                while (a != b) {
                    Contract *ph = findContract(a->data.getMaHopDong());
                    if (ph && ph->getMaPhong() == c->getMaPhong())
                        prev = &a->data;
                    a = a->next;
                }
                if (prev)
                    v.setMaTruoc(prev->getMaHoaDon());
            }
        }
        b = b->next;
    }
}
bool DataStore::load(std::string &loi, bool phucHoi) {
    daDoc = false;
    choPhepGhi = false;
    if (!Check::date(homNay))
        return sai(loi, "chua truyen ngay he thong tu UI");
    bool cu = false;
    if (phongDAL.pending()) {
        if (!phucHoi) {
            loi = "Bo du lieu nhap dang co giao dich do dang. Hay phuc hoi o ung "
                  "dung goc.";
            return false;
        }
        if (!readAll(".bak", cu, loi) || !validate(loi) || !writeAll("", loi) ||
            !phongDAL.marker(false, loi)) {
            loi = "Khong phuc hoi duoc bo sao luu: " + loi;
            return false;
        }
    }
    cu = false;
    if (!readAll("", cu, loi))
        return false;
    if (cu)
        migrate();
    if (!validate(loi))
        return false;
    daDoc = true;
    choPhepGhi = true;
    if (cu && phucHoi) {
        if (!begin(loi) || !commit(loi))
            return false;
        loi = "Da nang cap file v1; hay bo sung CCCD, dia chi, dien tich va suc "
              "chua con thieu. Ngay vao cua thanh vien cu tam lay theo ngay bat dau hop dong; hay doi "
              "chieu lai.";
    } else
        loi = "";
    return true;
}
bool DataStore::canInitialize() const {
    if (phongDAL.pending())
        return false;
    const char *names[5] = {"rooms.txt", "people.txt", "contracts.txt", "invoices.txt", "stays.txt"};
    for (int i = 0; i < 5; i++)
        if (RoomDAL::exists(thuMuc + "/" + names[i]) ||
            RoomDAL::exists(thuMuc + "/" + names[i] + ".bak"))
            return false;
    return true;
}
bool DataStore::initialize(const std::string a[8], std::string &loi) {
    if (!canInitialize()) {
        loi = "Da co file du lieu; khong khoi tao de tranh ghi de.";
        return false;
    }
    if (!Check::id(a[0]) || !Check::text(a[1], 80) || !Check::phone(a[2]) || !Check::date(a[3]) ||
        a[3] >= homNay || (a[4] != "Nam" && a[4] != "Nu" && a[4] != "Khac") || !Check::cccd(a[5]) ||
        !Check::text(a[6]) || !Check::text(a[7], 100) || a[7].size() < 6) {
        loi = "Ho so chu tro/mat khau khong hop le.";
        return false;
    }
    daDoc = true;
    choPhepGhi = true;
    // Lan dau chua co trang thai cu: sao luu ngay ho so vua xac nhan.
    // Neu ghi do dang, lan mo sau van phuc hoi duoc chu tro dau tien.
    dsNguoi.add(new Landlord(a[0], a[1], a[2], a[7], true, "", a[3], a[4], a[5], a[6], "Mo", "Tat ca"));
    if (!begin(loi))
        return false;
    if (!commit(loi))
        return false;
    loi = "Da tao tai khoan chu tro va 5 file TXT.";
    return true;
}
std::string DataStore::summary() const {
    return "Phong: " + std::to_string(dsPhong.size()) + " | Nguoi: " + std::to_string(dsNguoi.size()) +
           " | Hop dong: " + std::to_string(dsHopDong.size()) +
           " | Hoa don: " + std::to_string(dsHoaDon.size()) +
           " | Luu tru: " + std::to_string(dsLuuTru.size());
}
bool DataStore::inspectImport(const std::string &ma, const std::string &folder, std::string &out) {
    if (!isLandlord(ma)) {
        out = "Chi chu tro duoc nhap bo du lieu.";
        return false;
    }
    DataStore tam(folder, homNay);
    if (!tam.load(out, false))
        return false;
    if (!tam.isLandlord(ma)) {
        out = "Bo nhap phai giu tai khoan chu tro dang dang nhap o trang thai Mo.";
        return false;
    }
    out = tam.summary() + "\r\nNhap se THAY TOAN BO du lieu hien tai. Ban cu "
                          "duoc luu vao cac file .bak.";
    return true;
}
bool DataStore::importData(const std::string &ma, const std::string &folder, std::string &out) {
    if (!isLandlord(ma)) {
        out = "Chi chu tro duoc nhap bo du lieu.";
        return false;
    }
    DataStore tam(folder, homNay);
    if (!tam.load(out, false))
        return false;
    if (!tam.isLandlord(ma)) {
        out = "Bo nhap thieu chu tro dang dang nhap.";
        return false;
    }
    if (!begin(out))
        return false;
    dsPhong.swap(tam.dsPhong);
    dsNguoi.swap(tam.dsNguoi);
    dsHopDong.swap(tam.dsHopDong);
    dsHoaDon.swap(tam.dsHoaDon);
    dsLuuTru.swap(tam.dsLuuTru);
    if (!commit(out))
        return false;
    out = "Da nhap bo 5 file TXT. " + summary();
    return true;
}
bool DataStore::exportData(const std::string &ma, const std::string &folder, std::string &out) {
    if (!isLandlord(ma)) {
        out = "Chi chu tro duoc xuat bo du lieu co tai khoan.";
        return false;
    }
    RoomDAL r(folder);
    PersonDAL p(folder);
    ContractDAL c(folder);
    InvoiceDAL i(folder);
    if (r.pending()) {
        out = "Thu muc dich co giao dich do dang. Hay chon thu muc xuat khac.";
        return false;
    }
    if (!r.save(dsPhong, out) || !p.save(dsNguoi, out) || !c.save(dsHopDong, out) ||
        !i.save(dsHoaDon, out) || !c.saveStays(dsLuuTru, out))
        return false;
    out = "Da xuat 5 file TXT. Bo nay co the nhap lai vao ung dung.";
    return true;
}
bool DataStore::kiemTraNgayTra(const Contract &hopDong,
                               const std::string &ngayTra,
                               std::string &loi) {
    if (!Check::date(ngayTra)) {
        loi = "Ngay tra phai dung dinh dang YYYY-MM-DD.";
        return false;
    }

    if (ngayTra < hopDong.getNgayBatDau() || ngayTra > homNay) {
        loi = "Ngay tra phai tu " + hopDong.getNgayBatDau() +
              " den " + homNay + ".";
        return false;
    }

    if (ngayTra > hopDong.getNgayHetHan()) {
        loi = "Khach o sau ngay het han. Can ghi nhan thoi gian o them "
              "truoc khi quyet toan.";
        return false;
    }

    for (auto *dong = dsLuuTru.getHead(); dong; dong = dong->next) {
        const Stay &luuTru = dong->data;
        if (luuTru.getMaHopDong() != hopDong.getMaHopDong()) {
            continue;
        }

        if (luuTru.getNgayVao() > ngayTra ||
            (!luuTru.getNgayRa().empty() && luuTru.getNgayRa() > ngayTra)) {
            loi = "Ngay tra mau thuan voi lich su luu tru " +
                  luuTru.getMaLuuTru() + ".";
            return false;
        }
    }

    for (auto *dong = dsHoaDon.getHead(); dong; dong = dong->next) {
        const Invoice &hoaDon = dong->data;
        if (hoaDon.getMaHopDong() == hopDong.getMaHopDong() &&
            hoaDon.getNgayChot() > ngayTra) {
            loi = "Hoa don " + hoaDon.getMaHoaDon() +
                  " da chot chi so ngay " + hoaDon.getNgayChot() +
                  ". Hay doi chieu lai ngay tra.";
            return false;
        }
    }

    return true;
}
bool DataStore::validate(std::string &loi) {
    int chu = 0;
    LinkedList<Person *>::Node *p = dsNguoi.getHead();
    while (p) {
        Person *x = p->data;
        if (!Check::id(x->getMa()) || !Check::text(x->getHoTen(), 80) ||
            !Check::phone(x->getSoDienThoai()))
            return sai(loi, "ho so " + x->getMa());
        if (!x->getNgaySinh().empty() && (!Check::date(x->getNgaySinh()) || x->getNgaySinh() >= homNay))
            return sai(loi, "ngay sinh " + x->getMa());
        if (!x->getCccd().empty() && !Check::cccd(x->getCccd()))
            return sai(loi, "CCCD " + x->getMa());
        if (!x->getGioiTinh().empty() && x->getGioiTinh() != "Nam" && x->getGioiTinh() != "Nu" &&
            x->getGioiTinh() != "Khac")
            return sai(loi, "gioi tinh");
        if (!x->getDiaChi().empty() && !Check::text(x->getDiaChi()))
            return sai(loi, "dia chi");
        std::string tk = x->getTaiKhoan();
        if (tk != "Mo" && tk != "Khoa" && tk != "ChuaCap" && tk != "DaXoa")
            return sai(loi, "trang thai tai khoan");
        if ((tk == "Mo" || tk == "Khoa") &&
            (!Check::text(x->getMatKhau(), 100) || x->getMatKhau().size() < 6))
            return sai(loi, "mat khau " + x->getMa());
        if ((tk == "ChuaCap" || tk == "DaXoa") && !x->getMatKhau().empty())
            return sai(loi, "tai khoan chua cap co mat khau");
        LinkedList<Person *>::Node *b = p->next;
        while (b) {
            if (b->data->getMa() == x->getMa() ||
                (!x->getCccd().empty() && b->data->getCccd() == x->getCccd()))
                return sai(loi, "trung ma nguoi/CCCD");
            b = b->next;
        }
        if (!x->getMaNguoiTao().empty()) {
            Person *tao = findPerson(x->getMaNguoiTao());
            if (!tao || tao->getRole() == "TENANT")
                return sai(loi, "ma nguoi tao");
        }
        if (x->getRole() == "TENANT") {
            std::string q = static_cast<Tenant *>(x)->getMaQuanLy();
            if (!q.empty()) {
                Person *m = findPerson(q);
                if (!m || m->getRole() != "MANAGER")
                    return sai(loi, "quan ly phu trach");
            }
        } else if (!Check::text(static_cast<Manager *>(x)->getKhuVuc(), 40))
            return sai(loi, "khu vuc quan ly");
        if (isLandlord(x->getMa()))
            chu++;
        p = p->next;
    }
    if (chu == 0)
        return sai(loi, "can it nhat mot tai khoan chu tro Mo");
    LinkedList<Room>::Node *room = dsPhong.getHead();
    while (room) {
        Room &x = room->data;
        if (!Check::id(x.getMaPhong()) || x.getTang() < 0 || x.getTang() > 100 || x.getGia() < 1 ||
            x.getGia() > 1000000000LL || !Check::text(x.getKhuVuc(), 40) ||
            !Check::text(x.getDiaChi()) || x.getSucChua() < 0 || x.getSucChua() > 30 ||
            x.getDienTich100() < 0 || x.getDienTich100() > 10000000 || x.getDienGoc() > 1000000000LL ||
            x.getNuocGoc() > 1000000000LL || x.getGiaDien() < 1 || x.getGiaDien() > 1000000 ||
            x.getGiaNuoc() < 1 || x.getGiaNuoc() > 1000000)
            return sai(loi, "phong " + x.getMaPhong());
        if (x.getTrangThai() != "Trong" && x.getTrangThai() != "DaThue" && x.getTrangThai() != "BaoTri")
            return sai(loi, "trang thai phong");
        LinkedList<Room>::Node *b = room->next;
        while (b) {
            if (b->data.getMaPhong() == x.getMaPhong())
                return sai(loi, "trung ma phong");
            b = b->next;
        }
        if ((currentContract(x.getMaPhong()) != 0) != (x.getTrangThai() == "DaThue"))
            return sai(loi, "trang thai phong khong khop hop dong");
        if (!x.getSuDung() && currentContract(x.getMaPhong()))
            return sai(loi, "phong luu tru dang duoc thue");
        if (x.getSucChua() > 0 && countPeople(x.getMaPhong()) > x.getSucChua())
            return sai(loi, "vuot suc chua");
        room = room->next;
    }
    LinkedList<Contract>::Node *contract = dsHopDong.getHead();
    while (contract) {
        Contract &x = contract->data;
        Person *t = findPerson(x.getMaKhach());
        Person *g = findPerson(x.getMaKhachGoc());
        Person *lap = findPerson(x.getMaNguoiLap());
        if (!Check::id(x.getMaHopDong()) || !t || !g || t->getRole() != "TENANT" ||
            g->getRole() != "TENANT" || !lap || lap->getRole() == "TENANT" ||
            !findRoom(x.getMaPhong()) || !Check::date(x.getNgayLap()) ||
            !Check::date(x.getNgayBatDau()) || !Check::date(x.getNgayHetHan()) ||
            x.getNgayLap() > x.getNgayBatDau() || x.getNgayBatDau() > x.getNgayHetHan() ||
            x.getHanThu() < 1 || x.getHanThu() > 28 || x.getGiaThue() < 1 ||
            x.getGiaThue() > 1000000000LL || x.getTienCoc() > 1000000000000LL)
            return sai(loi, "hop dong " + x.getMaHopDong());
        if (!x.getKetThuc() && !x.getHuy()) {
            Stay *s = openStay(x.getMaKhach());
            if (!t->getHoatDong() || !s || s->getMaHopDong() != x.getMaHopDong())
                return sai(loi, "dai dien hop dong");
        } else if (!Check::date(x.getNgayTra()) ||
                   (x.getHuy() ? x.getNgayTra() < x.getNgayLap() : x.getNgayTra() < x.getNgayBatDau()) ||
                   x.getNgayTra() > homNay)
            return sai(loi, "ngay tra/huy hop dong");
        if (x.getHuy() && !x.getKetThuc())
            return sai(loi, "hop dong huy chua ket thuc");
        if (x.getTienKhauTru() > x.getTienCoc() || x.getTienHoanCoc() > x.getTienCoc() ||
            x.getTienHoanThue() > 1000000000LL)
            return sai(loi, "quyet toan coc");
        if (!x.getLyDo().empty() && !Check::text(x.getLyDo()))
            return sai(loi, "ly do quyet toan");
        LinkedList<Contract>::Node *b = contract->next;
        while (b) {
            if (b->data.getMaHopDong() == x.getMaHopDong() ||
                (!x.getKetThuc() && !b->data.getKetThuc() && b->data.getMaPhong() == x.getMaPhong()))
                return sai(loi, "trung hop dong/phong dang thue");
            b = b->next;
        }
        contract = contract->next;
    }
    LinkedList<Stay>::Node *stay = dsLuuTru.getHead();
    while (stay) {
        Stay &x = stay->data;
        Person *t = findPerson(x.getMaKhach());
        Contract *h = findContract(x.getMaHopDong());
        if (!Check::id(x.getMaLuuTru()) || !t || t->getRole() != "TENANT" || !h ||
            x.getMaPhong() != h->getMaPhong() || !Check::date(x.getNgayVao()) ||
            x.getNgayVao() < h->getNgayBatDau() || x.getNgayVao() > h->getNgayHetHan() ||
            (x.getNgayVao() > homNay &&
             (!x.getNgayRa().empty() || x.getNgayVao() != h->getNgayBatDau())))
            return sai(loi, "luu tru " + x.getMaLuuTru());
        if (x.getNgayRa().empty()) {
            if (h->getKetThuc() || !t->getHoatDong())
                return sai(loi, "luu tru mo khong hop le");
        } else if (!Check::date(x.getNgayRa()) || x.getNgayRa() < x.getNgayVao() ||
                   x.getNgayRa() > homNay)
            return sai(loi, "ngay ra");
        LinkedList<Stay>::Node *b = stay->next;
        while (b) {
            if (b->data.getMaLuuTru() == x.getMaLuuTru() ||
                (x.getNgayRa().empty() && b->data.getNgayRa().empty() &&
                 b->data.getMaKhach() == x.getMaKhach())) {
                return sai(loi, "trung luu tru mo");
            }

            const Stay &y = b->data;

if (x.getMaKhach() == y.getMaKhach()) {
    bool xConO = x.getNgayRa().empty() || x.getNgayRa() > y.getNgayVao();
    bool yConO = y.getNgayRa().empty() || y.getNgayRa() > x.getNgayVao();

    if (xConO && yConO) {
        return sai(loi, "khach " + x.getMaKhach() +
                        " bi trung thoi gian luu tru giua " + x.getMaLuuTru() +
                        " va " + y.getMaLuuTru());
    }
}
            b = b->next;
        }
        stay = stay->next;
    }
    long long tongBoDuLieu = 0;
    LinkedList<Invoice>::Node *bill = dsHoaDon.getHead();
    while (bill) {
        Invoice &x = bill->data;
        Contract *h = findContract(x.getMaHopDong());
        Person *lap = findPerson(x.getMaNguoiLap());
        if (x.getDienCu() > 1000000000LL || x.getDienMoi() > 1000000000LL ||
            x.getNuocCu() > 1000000000LL || x.getNuocMoi() > 1000000000LL || x.getGiaDien() > 1000000 ||
            x.getGiaNuoc() > 1000000 || x.getTienPhong() > 1000000000LL ||
            x.getPhiDichVu() > 1000000000LL)
            return sai(loi, "so hoa don vuot gioi han truoc khi tinh tien");
        long long total = x.getTienPhong() + (x.getDienMoi() - x.getDienCu()) * x.getGiaDien() +
                          (x.getNuocMoi() - x.getNuocCu()) * x.getGiaNuoc() + x.getPhiDichVu();
        if (!h || h->getHuy() || !lap || lap->getRole() == "TENANT" || !Check::id(x.getMaHoaDon()) ||
            !Check::month(x.getKy()) || x.getKy() < h->getNgayBatDau().substr(0, 7) ||
            x.getKy() > h->getNgayHetHan().substr(0, 7) || x.getDienMoi() < x.getDienCu() ||
            x.getNuocMoi() < x.getNuocCu() || x.getDienMoi() > 1000000000LL ||
            x.getNuocMoi() > 1000000000LL || x.getGiaDien() < 1 || x.getGiaDien() > 1000000 ||
            x.getGiaNuoc() < 1 || x.getGiaNuoc() > 1000000 || x.getTienPhong() > h->getGiaThue() ||
            x.getPhiDichVu() > 1000000000LL || x.getTongTien() != total)
            return sai(loi, "hoa don " + x.getMaHoaDon());
        if (x.getTongTien() > 9000000000000000LL - tongBoDuLieu)
            return sai(loi, "tong bo du lieu vuot gioi han");
        tongBoDuLieu += x.getTongTien();
        if ((x.getLoai() != "THANG" && x.getLoai() != "CHOT") || !Check::date(x.getTuNgay()) ||
            !Check::date(x.getDenNgay()) || x.getTuNgay() > x.getDenNgay() ||
            x.getTuNgay().substr(0, 7) != x.getKy() || x.getDenNgay().substr(0, 7) != x.getKy() ||
            !Check::date(x.getNgayChot()) || !Check::date(x.getHanThanhToan()))
            return sai(loi, "ky/ngay hoa don");
                    if (x.getHanThanhToan() < h->getNgayBatDau()) {
                        return sai(loi, "hoa don " + x.getMaHoaDon() +
                                        " co han thu " + x.getHanThanhToan() +
                                        " truoc ngay bat dau hop dong " +
                                        h->getNgayBatDau());
                    }
            const std::string ngayChot = x.getNgayChot();

if (ngayChot < h->getNgayBatDau()) {
    return sai(loi, "hoa don " + x.getMaHoaDon() +
                    " co ngay chot " + ngayChot +
                    " truoc ngay nhan phong " + h->getNgayBatDau());
}

if (ngayChot > homNay) {
    return sai(loi, "hoa don " + x.getMaHoaDon() +
                    " co ngay chot " + ngayChot +
                    " sau ngay hien tai " + homNay);
}

if (ngayChot.substr(0, 7) != x.getKy()) {
    return sai(loi, "hoa don " + x.getMaHoaDon() +
                    " co ngay chot " + ngayChot +
                    " khong thuoc ky " + x.getKy());
}
        Invoice *prev = 0;
        LinkedList<Invoice>::Node *a = dsHoaDon.getHead();
        while (a != bill) {
            Contract *c = findContract(a->data.getMaHopDong());
            if (c && c->getMaPhong() == h->getMaPhong())
                prev = &a->data;
            a = a->next;
        }
        Room *r = findRoom(h->getMaPhong());
        long long dienMongDoi = prev ? prev->getDienMoi() : r->getDienGoc();
        long long nuocMongDoi = prev ? prev->getNuocMoi() : r->getNuocGoc();

        bool dauHopDong = !prev || prev->getMaHopDong() != x.getMaHopDong();

        if (dauHopDong && h->daGhiChiSoBanGiao()) {
            if (h->getDienBanGiao() < dienMongDoi ||
                h->getNuocBanGiao() < nuocMongDoi) {
                return sai(loi, "chi so ban giao nho hon lan truoc cua phong " +
                                h->getMaPhong());
            }

            dienMongDoi = h->getDienBanGiao();
            nuocMongDoi = h->getNuocBanGiao();
        }

        if ((prev ? prev->getMaHoaDon() : "") != x.getMaTruoc() ||
            x.getDienCu() != dienMongDoi ||
            x.getNuocCu() != nuocMongDoi) {
            return sai(loi, "chuoi chi so hoa don " + x.getMaHoaDon());
        }

        if (x.getDaThanhToan()) {
            Person *thu = findPerson(x.getMaNguoiThu());
            if (Check::date(x.getNgayThanhToan()) && x.getNgayThanhToan() > homNay) {
    return sai(loi, "hoa don " + x.getMaHoaDon() +
                    " co ngay thu " + x.getNgayThanhToan() +
                    " sau ngay hien tai " + homNay);
}
            if (!thu || thu->getRole() == "TENANT" || !Check::date(x.getNgayThanhToan()) ||
                x.getNgayThanhToan() < h->getNgayBatDau())
                return sai(loi, "thanh toan");
        } else if (!x.getNgayThanhToan().empty() || !x.getMaNguoiThu().empty())
            return sai(loi, "thanh toan chua nhan tien");
        LinkedList<Invoice>::Node *b = bill->next;
        while (b) {
            if (b->data.getMaHoaDon() == x.getMaHoaDon() ||
                (x.getLoai() == "THANG" && b->data.getLoai() == "THANG" &&
                 b->data.getMaHopDong() == x.getMaHopDong() && b->data.getKy() == x.getKy()))
                return sai(loi, "trung hoa don/ky hop dong");
            b = b->next;
        }
        bill = bill->next;
    }
    loi = "";
    return true;
}

bool DataStore::recoverOnStartup(std::string &out) {
    if (daDoc) {
        out = "Can dung chuc nang phuc hoi cua chu tro sau dang nhap.";
        return false;
    }
    bool old = false;
    if (!readAll(".bak", old, out))
        return false;
    if (old)
        migrate();
    if (!validate(out))
        return false;
    if (!phongDAL.marker(true, out) || !writeAll("", out) || !phongDAL.marker(false, out))
        return false;
    daDoc = true;
    choPhepGhi = true;
    out = "Da phuc hoi bo TXT .bak.";
    return true;
}
bool DataStore::restoreBackup(const std::string &actor, std::string &out) {
    if (!isLandlord(actor)) {
        out = "Chi chu tro duoc phuc hoi.";
        return false;
    }
    DataStore tam(thuMuc, homNay);
    bool old = false;
    if (!tam.readAll(".bak", old, out))
        return false;
    if (old)
        tam.migrate();
    if (!tam.validate(out) || !tam.isLandlord(actor)) {
        out = "Ban sao luu khong hop le/khong giu chu tro dang dang nhap. " + out;
        return false;
    }
    if (!begin(out))
        return false;
    dsPhong.swap(tam.dsPhong);
    dsNguoi.swap(tam.dsNguoi);
    dsHopDong.swap(tam.dsHopDong);
    dsHoaDon.swap(tam.dsHoaDon);
    dsLuuTru.swap(tam.dsLuuTru);
    if (!commit(out))
        return false;
    out = "Da phuc hoi ban sao luu. Trang thai truoc phuc hoi nam trong .bak.";
    return true;
}
