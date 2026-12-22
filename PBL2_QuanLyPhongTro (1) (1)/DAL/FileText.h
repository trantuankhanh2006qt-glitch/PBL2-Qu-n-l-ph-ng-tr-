#ifndef FILE_TEXT_H
#define FILE_TEXT_H
#include <string>
namespace FileText {
int split(const std::string &dong, std::string cot[], int max);
bool number(const std::string &chuoi, long long &so, long long max = 9000000000000000LL);
bool blank(const std::string &dong);
} // namespace FileText
#endif
