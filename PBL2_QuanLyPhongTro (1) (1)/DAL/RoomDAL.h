#ifndef ROOMDAL_H
#define ROOMDAL_H
#include <string>
#include "../Models/Room.h"
#include "../DataStructures/LinkedList.h"
class RoomDAL {
  private:
    std::string thuMuc;

  public:
    RoomDAL(const std::string &thuMuc = "Data");
    bool load(LinkedList<Room> &ds, std::string &loi, const std::string &duoi = "", bool *cu = 0) const;
    bool save(const LinkedList<Room> &ds, std::string &loi, const std::string &duoi = "") const;
    bool exportText(const std::string &path, const std::string &noiDung, std::string &loi) const;
    static bool exists(const std::string &path);
    bool pending() const;
    bool marker(bool dangLuu, std::string &loi) const;
};
#endif
