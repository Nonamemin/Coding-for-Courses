#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED
#include <iostream>
#include <cstring>
using namespace std;

template<typename T>
class VECTOR
{
public:
    virtual ~VECTOR() = default;
    virtual size_t size() const = 0;
    virtual T& at(size_t idx) = 0;
    virtual const T& at(size_t idx) const = 0;
    virtual void push_back(const T& val) = 0;
    virtual void resize(size_t newLen) = 0;
};

template<typename T>
ostream& operator<<(ostream& os, const VECTOR<T>& v)
{
    for (size_t i = 0; i < v.size(); i++)
    {
        os << v.at(i);
    }
    return os;
}

template<typename T>
istream& operator>>(istream& is, VECTOR<T>& v)
{
    T tmp;
    while (is >> tmp)
    {
        v.push_back(tmp);
    }
    return is;
}

class String : public VECTOR<char>
{
private:
    char* data;
    size_t len;

public:
    String() : data(nullptr), len(0) {}
    String(const char* s) : data(nullptr), len(0)
    {
        if (s == nullptr) return;
        len = strlen(s);
        data = new char[len];
        for (size_t i = 0; i < len; ++i)
        {
            data[i] = s[i];
        }
    }
    String(const String& other) : data(nullptr), len(0)
    {
        len = other.len;
        data = new char[len];
        for (size_t i = 0; i < len; ++i)
        {
            data[i] = other.data[i];
        }
    }
    String& operator=(const String& other)
    {
        if (this == &other) return *this;
        delete[] data;
        len = other.len;
        data = new char[len];
        for (size_t i = 0; i < len; ++i)
        {
            data[i] = other.data[i];
        }
        return *this;
    }
    String operator+(const String& other) const
    {
        String res;
        res.len = len + other.len;
        res.data = new char[res.len];
        size_t pos = 0;
        for (size_t i = 0; i < len; ++i)
            res.data[pos++] = data[i];
        for (size_t i = 0; i < other.len; ++i)
            res.data[pos++] = other.data[i];
        return res;
    }

    size_t size() const override
    {
        return len;
    }
    char& at(size_t idx) override
    {
        return data[idx];
    }
    const char& at(size_t idx) const override
    {
        return data[idx];
    }

    void push_back(const char& val) override
    {
        char* newData = new char[len + 1];
        for (size_t i = 0; i < len; ++i)
        {
            newData[i] = data[i];
        }
        newData[len] = val;
        delete[] data;
        data = newData;
        len++;
    }

    void resize(size_t newLen) override
    {
        if (newLen == len)
            return;
        char* newData = new char[newLen];
        size_t copyLen = (newLen < len) ? newLen : len;
        for (size_t i = 0; i < copyLen; ++i)
        {
            newData[i] = data[i];
        }
        for (size_t i = copyLen; i < newLen; ++i)
        {
            newData[i] = '\0';
        }
        delete[] data;
        data = newData;
        len = newLen;
    }

    ~String() override
    {
        delete[] data;
        len = 0;
    }
};

#endif // VECTOR_H_INCLUDED
