#ifndef PERSON_BLL_H
#define PERSON_BLL_H
#include "../Models/Member.h"
#include "DataStore.h"
class PersonBLL {
  private:
    DataStore &d;
    bool save(const std::string &actor, const std::string a[8], bool manager, std::string &out);

  public:
    PersonBLL(DataStore &data);
    const Person *login(const std::string &id, const std::string &pass, std::string &out);
    const Person *getUser(const std::string &id) const;
    const Person *getPerson(const std::string &actor, const std::string &id);
    LinkedList<const Person *> getList(const std::string &actor, bool managers,
                                       const std::string &key = "", int sort = 0, bool archived = false);
    LinkedList<Member> getMembers(const std::string &actor, const std::string &room);
    std::string roomOf(const std::string &actor, const std::string &tenant);
    bool saveTenant(const std::string &actor, const std::string a[8], std::string &out);
    bool saveManager(const std::string &actor, const std::string a[8], std::string &out);
    bool archive(const std::string &actor, const std::string &id, bool restore, std::string &out);
    bool account(const std::string &actor, const std::string &id, const std::string &action,
                 const std::string &pass, std::string &out);
    bool changePassword(const std::string &actor, const std::string &oldPass, const std::string &newPass,
                        const std::string &confirm, std::string &out);
    bool saveSelf(const std::string &actor, const std::string a[6], std::string &out);
    bool handover(const std::string &actor, const std::string &oldId, const std::string &newId,
                  std::string &out);
    bool exportList(const std::string &actor, bool managers, const std::string &path,
                    const std::string &key, bool archived, std::string &out);
};
#endif
