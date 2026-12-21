#include "MyString.h"

MyString::MyString(const char* str) {
    if (str == nullptr) str = "";
    len = std::strlen(str);
    p = new char[len + 1];
    std::strcpy(p, str);
}

MyString::MyString(const MyString& s) {
    len = s.len;
    p = new char[len + 1];
    std::strcpy(p, s.p);
}

MyString::~MyString() {
    delete[] p;
    p = nullptr;
    len = 0;
}

MyString& MyString::operator=(const MyString& s) {
    if (this == &s) return *this; // 防止自赋值
    delete[] p;
    len = s.len;
    p = new char[len + 1];
    std::strcpy(p, s.p);
    return *this;
}

int MyString::length() const {
    return len;
}

bool MyString::empty() const {
    return len == 0;
}

const char* MyString::c_str() const {
    return p;
}

MyString MyString::substr(int pos, int n) const {
    if (pos < 0 || pos > len || n < 0)
        throw "substr: index out of range";

    if (pos + n > len)
        n = len - pos;

    char* temp = new char[n + 1];
    for (int i = 0; i < n; i++)
        temp[i] = p[pos + i];
    temp[n] = '\0';

    MyString sub(temp);
    delete[] temp;
    return sub;
}

char& MyString::operator[](int index) {
    if (index < 0 || index >= len)
        throw "operator[]: index out of range";
    return p[index];
}

const char& MyString::operator[](int index) const {
    if (index < 0 || index >= len)
        throw "operator[]: index out of range";
    return p[index];
}

// 先在新空间拼接，再释放旧空间，兼容 s += s
MyString& MyString::operator+=(const MyString& s) {
    int newLen = len + s.len;
    char* temp = new char[newLen + 1];
    std::strcpy(temp, p);
    std::strcat(temp, s.p);

    delete[] p;
    p = temp;
    len = newLen;
    return *this;
}

bool MyString::operator==(const MyString& s) const { return std::strcmp(p, s.p) == 0; }
bool MyString::operator!=(const MyString& s) const { return std::strcmp(p, s.p) != 0; }
bool MyString::operator< (const MyString& s) const { return std::strcmp(p, s.p) <  0; }
bool MyString::operator<=(const MyString& s) const { return std::strcmp(p, s.p) <= 0; }
bool MyString::operator> (const MyString& s) const { return std::strcmp(p, s.p) >  0; }
bool MyString::operator>=(const MyString& s) const { return std::strcmp(p, s.p) >= 0; }

MyString operator+(const MyString& s1, const MyString& s2) {
    MyString res(s1);
    res += s2;
    return res;
}

std::ostream& operator<<(std::ostream& out, const MyString& s) {
    out << s.p;
    return out;
}

std::istream& operator>>(std::istream& in, MyString& s) {
    std::string temp;
    in >> temp;
    s = MyString(temp.c_str());
    return in;
}
