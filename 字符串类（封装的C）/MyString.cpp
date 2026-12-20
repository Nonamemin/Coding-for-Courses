// =====================================================================
//  MyString.cpp —— 封装 C-字符串（成员函数与友元函数实现）
// =====================================================================
#include "MyString.h"

// ================= 1. 四大函数 =================

// 默认构造 + 转换构造函数
MyString::MyString(const char* str)
{
    if (str == NULL) str = "";      // 防止传入空指针崩溃
    len = strlen(str);
    p = new char[len + 1];          // 多申请 1 字节存放 '\0'
    strcpy(p, str);
}

// 深拷贝构造函数
MyString::MyString(const MyString& s)
{
    len = s.len;
    p = new char[len + 1];          // 独立申请新空间，避免浅拷贝共享内存
    strcpy(p, s.p);
}

// 析构函数
MyString::~MyString()
{
    delete[] p;                     // 与 new char[...] 配对使用 delete[]
    p = NULL;
    len = 0;
}

// 深赋值运算符（标准四步走）
MyString& MyString::operator=(const MyString& s)
{
    if (this == &s) return *this;   // ① 检查自赋值（如 a = a）
    delete[] p;                     // ② 释放当前对象原有的旧空间
    len = s.len;                    // ③ 按新长度申请空间并拷贝内容
    p = new char[len + 1];
    strcpy(p, s.p);
    return *this;                   // ④ 返回自身引用，支持连续赋值 a = b = c
}

// ================= 2. 基础成员函数 =================

int MyString::length() const
{
    return len;
}

bool MyString::empty() const
{
    return len == 0;
}

const char* MyString::c_str() const
{
    return p;
}

// 截取从下标 pos 开始、长度为 n 的子串
MyString MyString::substr(int pos, int n) const
{
    if (pos < 0 || pos > len || n < 0)
        throw "substr 错误：起始下标或长度越界！";

    if (pos + n > len)
        n = len - pos;              // 超出剩余长度则自动截取到末尾

    char* temp = new char[n + 1];
    for (int i = 0; i < n; i++)
        temp[i] = p[pos + i];
    temp[n] = '\0';

    MyString sub(temp);
    delete[] temp;
    return sub;
}

// ================= 3. 成员运算符重载 =================

char& MyString::operator[](int index)
{
    if (index < 0 || index >= len)
        throw "operator[] 错误：数组下标越界！";
    return p[index];                // 返回引用，支持 s[0] = 'H' 左值修改
}

const char& MyString::operator[](int index) const
{
    if (index < 0 || index >= len)
        throw "operator[] 错误：数组下标越界！";
    return p[index];
}

// 字符串追加（先在新空间拼好再释放旧空间，即使 s += s 也安全）
MyString& MyString::operator+=(const MyString& s)
{
    int newLen = len + s.len;
    char* temp = new char[newLen + 1];
    strcpy(temp, p);
    strcat(temp, s.p);

    delete[] p;
    p = temp;
    len = newLen;
    return *this;
}

// 关系比较运算符（直接调用 C 语言 strcmp 按字典序比较）
bool MyString::operator==(const MyString& s) const { return strcmp(p, s.p) == 0; }
bool MyString::operator!=(const MyString& s) const { return strcmp(p, s.p) != 0; }
bool MyString::operator< (const MyString& s) const { return strcmp(p, s.p) <  0; }
bool MyString::operator<=(const MyString& s) const { return strcmp(p, s.p) <= 0; }
bool MyString::operator> (const MyString& s) const { return strcmp(p, s.p) >  0; }
bool MyString::operator>=(const MyString& s) const { return strcmp(p, s.p) >= 0; }

// ================= 4. 友元函数 =================

// 拼接两个字符串（复用 +=）
MyString operator+(const MyString& s1, const MyString& s2)
{
    MyString res(s1);
    res += s2;
    return res;                     // 局部对象按值返回
}

// 流输出
ostream& operator<<(ostream& out, const MyString& s)
{
    out << s.p;
    return out;
}

// 流输入（遇到空格或回车结束）
istream& operator>>(istream& in, MyString& s)
{
    string temp;
    in >> temp;
    s = MyString(temp.c_str());     // 借助深赋值运算符存入 s
    return in;
}
