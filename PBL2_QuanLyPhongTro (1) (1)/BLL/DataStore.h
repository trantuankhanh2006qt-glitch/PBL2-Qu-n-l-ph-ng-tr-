#ifndef DATA_STORE_H
#define DATA_STORE_H
#include "../DAL/ContractDAL.h"
#include "../DAL/InvoiceDAL.h"
#include "../DAL/PersonDAL.h"
#include "../DAL/RoomDAL.h"
#include "../Models/Landlord.h"
#include "../Models/Manager.h"
#include "../Models/Tenant.h"
class RoomBLL;
class PersonBLL;
class ContractBLL;
class InvoiceBLL;
class DataStore {
    friend class RoomBLL;
    friend class PersonBLL;
    friend class ContractBLL;
    friend class InvoiceBLL;

  private:
    LinkedList<Room> dsPhong, phongCu;
    LinkedList<Person *> dsNguoi, nguoiCu;
    LinkedList<Contract> dsHopDong, hopDongCu;
    LinkedList<Invoice> dsHoaDon, hoaDonCu;
    LinkedList<Stay> dsLuuTru, luuTruCu;
    RoomDAL phongDAL;
    PersonDAL nguoiDAL;
    ContractDAL hopDongDAL;
    InvoiceDAL hoaDonDAL;
    std::string thuMuc, homNay;
    bool daDoc, choPhepGhi;
    DataStore(const DataStore &);
    DataStore &operator=(const DataStore &);
    static void freePeople(LinkedList<Person *> &ds);
    static void copyPeople(const LinkedList<Person *> &src, LinkedList<Person *> &dst);
    void clearBackup();
    bool begin(std::string &loi);
    bool commit(std::string &loi);
    bool writeAll(const std::string &duoi, std::string &loi);
    bool readAll(const std::string &duoi, bool &cu, std::string &loi);
    bool validate(std::string &loi);
    bool kiemTraNgayTra(const Contract &hopDong, const std::string &ngayTra,
                    std::string &loi);
    void migrate();
    Person *findPerson(const std::string &ma) const;
    Room *findRoom(const std::string &ma);
    Contract *findContract(const std::string &ma);
    Invoice *findInvoice(const std::string &ma);
    Stay *findStay(const std::string &ma);
    Stay *openStay(const std::string &maKhach);
    Contract *currentContract(const std::string &maPhong);
    Invoice *lastInvoice(const std::string &maPhong);
    Invoice *monthlyInvoice(const std::string &maHD, const std::string &ky);
    std::string nextPeriod(const Contract &hd);
    std::string newStayId();
    std::string newBillId();
    bool isLandlord(const std::string &ma) const;
    bool isStaff(const std::string &ma) const;
    bool canRoom(const std::string &maNguoi, const std::string &maPhong);
    bool canTenant(const std::string &maNguoi, const Tenant &khach);
    bool canContract(const std::string &maNguoi, const Contract &hd);
    bool kiemTraTienPhongKyTruoc(const Contract &hd,
                                 const std::string &kyMoc,
                                 std::string &loi);
    int countPeople(const std::string &maPhong);
    std::string roomOf(const std::string &maKhach);
    std::string contractState(const Contract &hd) const;

  public:
    DataStore(const std::string &thuMuc = "Data", const std::string &homNay = "");
    ~DataStore();
    void setToday(const std::string &ngay);
    std::string today() const;
    std::string directory() const;
    bool recoverOnStartup(std::string &out);
    bool restoreBackup(const std::string &actor, std::string &out);
    bool load(std::string &loi, bool phucHoi = true);
    bool canInitialize() const;
    bool initialize(const std::string nhap[8], std::string &loi);
    std::string summary() const;
    bool inspectImport(const std::string &maNguoi, const std::string &folder, std::string &ketQua);
    bool importData(const std::string &maNguoi, const std::string &folder, std::string &ketQua);
    bool exportData(const std::string &maNguoi, const std::string &folder, std::string &ketQua);
};
#endif
