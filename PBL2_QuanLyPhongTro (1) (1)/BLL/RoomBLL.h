#ifndef ROOM_BLL_H
#define ROOM_BLL_H
#include "DataStore.h"
class RoomBLL {
  private:
    DataStore &d;

  public:
    RoomBLL(DataStore &data);
    LinkedList<Room> getList(const std::string &actor, bool emptyOnly = false,
                             const std::string &key = "", int sort = 0, bool archived = false);
    const Room *getRoom(const std::string &actor, const std::string &id);
    int count(const std::string &actor, const std::string &id);
    bool save(const std::string &actor, const std::string a[12], std::string &out);
    bool remove(const std::string &actor, const std::string &id, bool restore, std::string &out);
    bool exportList(const std::string &actor, bool emptyOnly, const std::string &path,
                    const std::string &key, bool archived, std::string &out);
};
#endif
