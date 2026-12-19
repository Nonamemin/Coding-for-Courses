#ifndef CONSOLE_UTF8_H
#define CONSOLE_UTF8_H

#include <iostream>

#ifdef _WIN32
#  include <windows.h>

inline void initConsoleUtf8()
{

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::ios::sync_with_stdio(false);
}
#else
inline void initConsoleUtf8()
{
    std::ios::sync_with_stdio(false);
}
#endif

#endif
