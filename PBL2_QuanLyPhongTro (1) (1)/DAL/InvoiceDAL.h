#ifndef INVOICEDAL_H
#define INVOICEDAL_H
#include <string>
#include "../Models/Invoice.h"
#include "../DataStructures/LinkedList.h"
class InvoiceDAL {
  private:
    std::string thuMuc;

  public:
    InvoiceDAL(const std::string &thuMuc = "Data");
    bool load(LinkedList<Invoice> &ds, std::string &loi, const std::string &duoi = "",
              bool *cu = 0) const;
    bool save(const LinkedList<Invoice> &ds, std::string &loi, const std::string &duoi = "") const;
    bool exportText(const std::string &path, const std::string &noiDung, std::string &loi) const;
};
#endif
