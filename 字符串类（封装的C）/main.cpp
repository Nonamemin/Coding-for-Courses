#include "MyString.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    // 1. 构造、拷贝、赋值
    std::cout << "[1] 构造 / 拷贝 / 赋值" << std::endl;
    MyString s0;
    MyString s1("Hello");
    MyString s2 = s1;
    s2[0] = 'h';

    std::cout << "s0.length() = " << s0.length() << ", empty = " << s0.empty() << std::endl;
    std::cout << "s1 = " << s1 << ", s2 = " << s2 << std::endl;

    MyString s3;
    s3 = s1;
    s3 = s3;
    std::cout << "s3 = " << s3 << std::endl;

    // 2. 拼接
    std::cout << "\n[2] + / +=" << std::endl;
    MyString s4 = s1 + " World";
    MyString s5 = "Hi, " + s4;
    s4 += "!";
    std::cout << "s4 = " << s4 << std::endl;
    std::cout << "s5 = " << s5 << std::endl;

    // 3. 比较
    std::cout << "\n[3] 比较运算符" << std::endl;
    MyString a("apple"), b("banana"), c("apple");
    std::cout << std::boolalpha;
    std::cout << "a == c : " << (a == c) << std::endl;
    std::cout << "a != b : " << (a != b) << std::endl;
    std::cout << "a <  b : " << (a <  b) << std::endl;
    std::cout << "b >  a : " << (b >  a) << std::endl;

    // 4. 成员函数
    std::cout << "\n[4] length / c_str / substr" << std::endl;
    std::cout << "s4.length() = " << s4.length() << std::endl;
    std::cout << "strlen(s4.c_str()) = " << std::strlen(s4.c_str()) << std::endl;
    std::cout << "s4.substr(6, 5) = " << s4.substr(6, 5) << std::endl;

    // 5. 越界异常
    std::cout << "\n[5] 异常处理" << std::endl;
    try {
        std::cout << s1[10] << std::endl;
    } catch (const char* msg) {
        std::cout << "catch: " << msg << std::endl;
    }

    try {
        std::cout << s1.substr(-1, 3) << std::endl;
    } catch (const char* msg) {
        std::cout << "catch: " << msg << std::endl;
    }

    return 0;
}
