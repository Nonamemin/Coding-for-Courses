// =====================================================================
//  MyString.h —— 封装 C-字符串（类声明头文件）
// =====================================================================
#ifndef MYSTRING_H
#define MYSTRING_H

#include <iostream>
#include <cstring>
#include <string>
using namespace std;

class MyString
{
    // 友元函数：左操作数不是 MyString 对象（如 cout、cin 或常量字符串），用 friend 重载
    friend ostream& operator<<(ostream& out, const MyString& s);
    friend istream& operator>>(istream& in, MyString& s);
    friend MyString operator+(const MyString& s1, const MyString& s2);

private:
    char* p;    // 指向动态分配的字符数组（以 '\0' 结尾）
    int   len;  // 字符串有效长度（不含 '\0'）

public:
    // 1. 四大函数（构造、深拷贝构造、析构、深赋值）
    MyString(const char* str = "");
    MyString(const MyString& s);
    ~MyString();
    MyString& operator=(const MyString& s);

    // 2. 基础成员函数
    int length() const;                         // 获取长度
    bool empty() const;                         // 判断是否为空串
    const char* c_str() const;                  // 返回 C 风格字符串指针
    MyString substr(int pos, int n) const;      // 截取子串（越界抛异常）

    // 3. 成员运算符重载
    char& operator[](int index);                // 下标访问（可修改，越界抛异常）
    const char& operator[](int index) const;    // 常对象下标访问（只读）
    MyString& operator+=(const MyString& s);    // 追加字符串

    bool operator==(const MyString& s) const;   // 6 个关系比较运算符
    bool operator!=(const MyString& s) const;
    bool operator< (const MyString& s) const;
    bool operator<=(const MyString& s) const;
    bool operator> (const MyString& s) const;
    bool operator>=(const MyString& s) const;
};

#endif
