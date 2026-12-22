#ifndef CONTRACTDAL_H
#define CONTRACTDAL_H
#include <string>
#include "../Models/Contract.h"
#include "../DataStructures/LinkedList.h"
#include "../Models/Stay.h"
class ContractDAL {
  private:
    std::string thuMuc;

  public:
    ContractDAL(const std::string &thuMuc = "Data");
    bool load(LinkedList<Contract> &ds, std::string &loi, const std::string &duoi = "",
              bool *cu = 0) const;
    bool save(const LinkedList<Contract> &ds, std::string &loi, const std::string &duoi = "") const;
    bool exportText(const std::string &path, const std::string &noiDung, std::string &loi) const;
    bool loadStays(LinkedList<Stay> &ds, std::string &loi, const std::string &duoi = "") const;
    bool saveStays(const LinkedList<Stay> &ds, std::string &loi, const std::string &duoi = "") const;
};
#endif
