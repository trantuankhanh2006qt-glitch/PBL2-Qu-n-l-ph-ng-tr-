#include "Check.h"
bool Check::text(const std::string &s, int max) {
    return !s.empty() && s.size() <= static_cast<unsigned>(max) &&
           s.find_first_of("|\r\n\t") == std::string::npos &&
           s.find_first_not_of(' ') != std::string::npos;
}
bool Check::id(const std::string &s) {
    if (!text(s, 20))
        return false;
    for (unsigned i = 0; i < s.size(); i++) {
        char c = s[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' ||
              c == '-'))
            return false;
    }
    return true;
}
bool Check::phone(const std::string &s) {
    if (s.size() < 9 || s.size() > 15)
        return false;
    for (unsigned i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9')
            return false;
    return true;
}
bool Check::cccd(const std::string &s) {
    if (s.size() != 12)
        return false;
    for (unsigned i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9')
            return false;
    return true;
}
bool Check::number(const std::string &s, long long &n, long long min, long long max) {
    if (s.empty())
        return false;
    n = 0;
    for (unsigned i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9')
            return false;
        int c = s[i] - '0';
        if (n > max / 10 || (n == max / 10 && c > max % 10))
            return false;
        n = n * 10 + c;
    }
    return n >= min && n <= max;
}
bool Check::area(const std::string &s, long long &n) {
    unsigned pos = static_cast<unsigned>(s.find_first_of(".,"));
    long long a, b = 0;
    if (pos == static_cast<unsigned>(std::string::npos)) {
        if (!number(s, a, 1, 100000))
            return false;
        n = a * 100;
        return true;
    }
    std::string tail = s.substr(pos + 1);
    if (tail.empty() || tail.size() > 2 || !number(s.substr(0, pos), a, 0, 100000) ||
        !number(tail, b, 0, 99))
        return false;
    if (tail.size() == 1)
        b *= 10;
    n = a * 100 + b;
    return n > 0 && n <= 10000000;
}
std::string Check::areaText(long long n) {
    if (n == 0)
        return "";
    std::string s = std::to_string(n / 100);
    if (n % 100) {
        s += '.';
        if (n % 100 < 10)
            s += '0';
        s += std::to_string(n % 100);
    }
    return s;
}
bool Check::month(const std::string &s) {
    long long y, m;
    return s.size() == 7 && s[4] == '-' && number(s.substr(0, 4), y, 1900, 9999) &&
           number(s.substr(5, 2), m, 1, 12);
}
int Check::days(const std::string &s) {
    if (!month(s))
        return 0;
    long long y, m;
    number(s.substr(0, 4), y, 1900, 9999);
    number(s.substr(5, 2), m, 1, 12);
    int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0))
        d[1] = 29;
    return d[m - 1];
}
bool Check::date(const std::string &s) {
    long long d;
    return s.size() == 10 && s[7] == '-' && month(s.substr(0, 7)) &&
           number(s.substr(8, 2), d, 1, days(s.substr(0, 7)));
}
int Check::day(const std::string &s) {
    long long n = 0;
    if (date(s))
        number(s.substr(8, 2), n, 1, 31);
    return static_cast<int>(n);
}
std::string Check::nextMonth(const std::string &s) {
    if (!month(s))
        return "";
    long long y, m;
    number(s.substr(0, 4), y, 1900, 9999);
    number(s.substr(5, 2), m, 1, 12);
    m++;
    if (m == 13) {
        y++;
        m = 1;
    }
    return std::to_string(y) + "-" + (m < 10 ? "0" : "") + std::to_string(m);
}
std::string Check::monthEnd(const std::string &s) {
    return month(s) ? s + "-" + std::to_string(days(s)) : "";
}
std::string Check::dueDate(const std::string &s, int n) {
    return s + "-" + (n < 10 ? "0" : "") + std::to_string(n);
}
bool Check::contains(const std::string &s, const std::string &key) {
    std::string a = s, b = key;
    for (unsigned i = 0; i < a.size(); i++)
        if (a[i] >= 'A' && a[i] <= 'Z')
            a[i] += 32;
    for (unsigned i = 0; i < b.size(); i++)
        if (b[i] >= 'A' && b[i] <= 'Z')
            b[i] += 32;
    return a.find(b) != std::string::npos;
}
long long Check::rent(long long gia, const std::string &tu, const std::string &den) {
    if (!date(tu) || !date(den) || tu > den || tu.substr(0, 7) != den.substr(0, 7))
        return 0;
    int n = days(tu.substr(0, 7));
    return (gia * (day(den) - day(tu) + 1) + n / 2) / n;
}

static int ordinal(const std::string &s) {
    long long y, m;
    Check::number(s.substr(0, 4), y, 1900, 9999);
    Check::number(s.substr(5, 2), m, 1, 12);
    int total = static_cast<int>(365 * (y - 1) + (y - 1) / 4 - (y - 1) / 100 + (y - 1) / 400);
    for (int i = 1; i < m; i++)
        total += Check::days(s.substr(0, 4) + "-" + (i < 10 ? "0" : "") + std::to_string(i));
    return total + Check::day(s);
}
int Check::distance(const std::string &from, const std::string &to) {
    return Check::date(from) && Check::date(to) ? ordinal(to) - ordinal(from) : 0;
}
