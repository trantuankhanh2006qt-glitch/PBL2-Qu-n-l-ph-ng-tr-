#include "FileText.h"
int FileText::split(const std::string &dong, std::string cot[], int max) {
    int viTri = 0;
    for (unsigned i = 0; i < dong.length(); i++) {
        if (dong[i] == '\r' && i + 1 == dong.length())
            break;
        if (dong[i] == '|') {
            viTri++;
            if (viTri >= max)
                return -1;
        } else
            cot[viTri] += dong[i];
    }
    return viTri + 1;
}
bool FileText::number(const std::string &chuoi, long long &so, long long max) {
    if (chuoi.empty())
        return false;
    so = 0;
    for (unsigned i = 0; i < chuoi.length(); i++) {
        if (chuoi[i] < '0' || chuoi[i] > '9')
            return false;
        int c = chuoi[i] - '0';
        if (so > max / 10 || (so == max / 10 && c > max % 10))
            return false;
        so = so * 10 + c;
    }
    return true;
}
bool FileText::blank(const std::string &dong) {
    return dong.find_first_not_of(" \t\r") == std::string::npos;
}
