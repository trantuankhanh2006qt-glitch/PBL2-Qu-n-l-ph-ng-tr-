#ifndef CHECK_H
#define CHECK_H
#include <string>
namespace Check {
bool text(const std::string &s, int max = 160);
bool id(const std::string &s);
bool phone(const std::string &s);
bool cccd(const std::string &s);
bool number(const std::string &s, long long &n, long long min, long long max);
bool area(const std::string &s, long long &n);
std::string areaText(long long n);
bool month(const std::string &s);
bool date(const std::string &s);
int days(const std::string &month);
int day(const std::string &date);
std::string nextMonth(const std::string &s);
std::string monthEnd(const std::string &s);
std::string dueDate(const std::string &month, int ngay);
int distance(const std::string &from, const std::string &to);
bool contains(const std::string &s, const std::string &key);
long long rent(long long gia, const std::string &tu, const std::string &den);
} // namespace Check
#endif
