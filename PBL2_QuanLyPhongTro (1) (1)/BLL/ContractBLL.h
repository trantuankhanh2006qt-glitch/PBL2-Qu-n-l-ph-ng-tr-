#ifndef CONTRACT_BLL_H
#define CONTRACT_BLL_H
#include "DataStore.h"
class ContractBLL {
  private:
    DataStore &d;

  public:
    ContractBLL(DataStore &data);
    LinkedList<Contract> getList(const std::string &actor, const std::string &key = "", int sort = 0);
    const Contract *getContract(const std::string &actor, const std::string &id);
    std::string status(const Contract &h) const;
    bool save(const std::string &actor, const std::string a[12], std::string &out);
    bool cancel(const std::string &actor, const std::string &id, std::string &out);
    bool changeRepresentative(const std::string &actor, const std::string &id, const std::string &person,
                              std::string &out);
    bool moveTenant(const std::string &actor, const std::string &person, const std::string &room,
                    const std::string &ngay, std::string &out);
    LinkedList<Stay> getStays(const std::string &actor, const std::string &key = "");
    bool editStay(const std::string &actor, const std::string a[3], std::string &out);
    bool deleteStay(const std::string &actor, const std::string &id, std::string &out);
    bool checkout(const std::string &actor, const std::string a[6], std::string &out,
                  const std::string &expected = "");
    bool exportList(const std::string &actor, const std::string &path, const std::string &key,
                    bool stays, std::string &out);
};
#endif
