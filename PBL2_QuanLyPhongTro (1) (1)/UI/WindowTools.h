#ifndef WINDOW_TOOLS_H
#define WINDOW_TOOLS_H
#include <windows.h>
#include <string>
namespace WindowTools {
std::string read(HWND edit);
bool confirm(HWND parent, const std::string &text);
void result(HWND parent, bool success, const std::string &text);
std::string chooseFile(HWND parent, bool save, const char *suggested);
std::string folderOf(const std::string &path);
bool sameFolder(const std::string &a, const std::string &b);
} // namespace WindowTools
#endif
