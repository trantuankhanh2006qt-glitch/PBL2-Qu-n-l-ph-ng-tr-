#ifndef PERSON_DAL_H
#define PERSON_DAL_H
#include <string>
#include "../Models/Person.h"
#include "../DataStructures/LinkedList.h"
class PersonDAL {
  private:
    std::string thuMuc;

  public:
    PersonDAL(const std::string &thuMuc = "Data");
    bool load(LinkedList<Person *> &ds, std::string &loi, const std::string &duoi = "",
              bool *cu = 0) const;
    bool save(const LinkedList<Person *> &ds, std::string &loi, const std::string &duoi = "") const;
    bool exportText(const std::string &path, const std::string &noiDung, std::string &loi) const;
};
#endif
