#ifndef MYSTRING_H
#define MYSTRING_H

#include <iostream>
#include <cstring>
#include <string>

class MyString {
    friend std::ostream& operator<<(std::ostream& out, const MyString& s);
    friend std::istream& operator>>(std::istream& in, MyString& s);
    friend MyString operator+(const MyString& s1, const MyString& s2);

public:
    MyString(const char* str = "");
    MyString(const MyString& s);
    ~MyString();
    MyString& operator=(const MyString& s);

    int length() const;
    bool empty() const;
    const char* c_str() const;
    MyString substr(int pos, int n) const;

    char& operator[](int index);
    const char& operator[](int index) const;
    MyString& operator+=(const MyString& s);

    bool operator==(const MyString& s) const;
    bool operator!=(const MyString& s) const;
    bool operator< (const MyString& s) const;
    bool operator<=(const MyString& s) const;
    bool operator> (const MyString& s) const;
    bool operator>=(const MyString& s) const;

private:
    char* p;
    int len;
};

#endif
