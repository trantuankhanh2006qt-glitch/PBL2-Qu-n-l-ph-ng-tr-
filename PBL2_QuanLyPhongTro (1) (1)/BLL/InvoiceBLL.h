#ifndef INVOICE_BLL_H
#define INVOICE_BLL_H
#include "../Models/Report.h"
#include "DataStore.h"
class InvoiceBLL {
  private:
    DataStore &d;
    bool writeBill(const std::string &actor, const std::string a[7], bool edit, bool final,
                   std::string &out);

  public:
    InvoiceBLL(DataStore &data);
    const Invoice *getInvoice(const std::string &actor, const std::string &id);
    LinkedList<Invoice> getList(const std::string &actor, const std::string &key = "", int sort = 0);
    LinkedList<Report> getReport(const std::string &actor, bool theoNam = false);
    std::string getRoomCode(const std::string &actor, const std::string &invoice);
    std::string suggestedPeriod(const std::string &actor, const std::string &room);
    std::string state(const Invoice &b) const;
    std::string details(const std::string &actor, const std::string &id);
    bool save(const std::string &actor, const std::string a[7], bool edit, std::string &out);
    bool remove(const std::string &actor, const std::string &id, std::string &out);
    bool pay(const std::string &actor, const std::string &id, std::string &out);
    bool finalBill(const std::string &actor, const std::string a[5], std::string &out,
                   const std::string &expected = "");
    LinkedList<Room> roomsForPeriod(const std::string &actor, const std::string &ky);
    bool exportList(const std::string &actor, const std::string &path, const std::string &key,
                    std::string &out);
};
#endif
