#ifndef MYVECTOR_H_INCLUDED
#define MYVECTOR_H_INCLUDED

#include <iostream>
#include <stdexcept>
#include <initializer_list>

class Complex
{
private:
    double re, im;
public:
    Complex(double r = 0, double i = 0) : re(r), im(i) {}

    Complex operator+(const Complex& b) const
    {
        return Complex(re + b.re, im + b.im);
    }

    Complex operator-(const Complex& b) const
    {
        return Complex(re - b.re, im - b.im);
    }

    Complex operator*(const Complex& b) const
    {
        return Complex(re * b.re - im * b.im, re * b.im + im * b.re);
    }

    Complex operator/(const Complex& b) const
    {
        double den = b.re * b.re + b.im * b.im;
        if (den == 0)
            throw std::runtime_error("复数除零");
        return Complex((re * b.re + im * b.im) / den,
                       (im * b.re - re * b.im) / den);
    }

    Complex& operator+=(const Complex& b)
    {
        re += b.re;
        im += b.im;
        return *this;
    }

    Complex& operator-=(const Complex& b)
    {
        re -= b.re;
        im -= b.im;
        return *this;
    }

    bool operator==(const Complex& b) const
    {
        return re == b.re && im == b.im;
    }

    bool operator!=(const Complex& b) const
    {
        return !(*this == b);
    }

    friend std::ostream& operator<<(std::ostream& out, const Complex& c)
    {
        if (c.re == 0)
        {
            if (c.im == 0)
                out << 0;
            else if (c.im == 1)
                out << "i";
            else if (c.im == -1)
                out << "-i";
            else
                out << c.im << "i";
        }
        else
        {
            if (c.im > 0)
            {
                out << c.re << "+";
                if (c.im == 1)
                    out << "i";
                else
                    out << c.im << "i";
            }
            else if (c.im == 0)
                out << c.re;
            else
            {
                if (c.im != -1)
                    out << c.re << c.im << "i";
                else
                    out << c.re << "-i";
            }
        }
        return out;
    }
};

// ============================================================
// 向量类模板 MyVector
// 说明：类模板的成员函数必须定义在头文件中，否则使用该模板的
//       每个 .cpp 都无法在编译期完成实例化（会出现链接错误）。
//       定义在类体内的成员函数隐式 inline，因此不会重复定义。
// ============================================================
template <typename T>
class MyVector
{
private:
    T* data;
    int dim;
public:
    MyVector() : data(nullptr), dim(0) {}

    MyVector(int d) : dim(d)
    {
        if (d < 0)
            throw std::invalid_argument("维度不能为负数");
        data = new T[d];
    }

    MyVector(const MyVector<T>& other) : dim(other.dim)
    {
        data = new T[dim];
        for (int i = 0; i < dim; i++)
            data[i] = other.data[i];
    }

    MyVector(std::initializer_list<T> il)
    {
        dim = static_cast<int>(il.size());
        data = new T[dim];
        int idx = 0;
        for (const T& val : il)
            data[idx++] = val;
    }

    ~MyVector()
    {
        dim = 0;
        delete[] data;
        data = nullptr;
    }

    MyVector<T>& operator=(const MyVector<T>& other)
    {
        if (this == &other)
            return *this;
        delete[] data;
        dim = other.dim;
        data = new T[dim];
        for (int i = 0; i < dim; i++)
            data[i] = other.data[i];
        return *this;
    }

    int getdim() const
    {
        return dim;
    }

    void resize(int newdim)
    {
        if (newdim < 0)
            throw std::invalid_argument("新维数不能为负数");
        T* newdata = new T[newdim];
        int vlen = newdim < dim ? newdim : dim;
        for (int i = 0; i < vlen; i++)
            newdata[i] = data[i];
        delete[] data;
        dim = newdim;
        data = newdata;
    }

    T& operator[](int idx)
    {
        if (idx < 0 || idx >= dim)
            throw std::out_of_range("下标越界");
        return data[idx];
    }

    const T& operator[](int idx) const
    {
        if (idx < 0 || idx >= dim)
            throw std::out_of_range("下标越界");
        return data[idx];
    }

    MyVector<T>& operator+=(const MyVector<T>& v)
    {
        if (dim != v.dim)
            throw std::runtime_error("向量维数不同，无法相加");
        for (int i = 0; i < dim; i++)
            data[i] += v.data[i];
        return *this;
    }

    MyVector<T>& operator-=(const MyVector<T>& v)
    {
        if (dim != v.dim)
            throw std::runtime_error("向量维数不同，无法相减");
        for (int i = 0; i < dim; i++)
            data[i] -= v.data[i];
        return *this;
    }

    T operator*(const MyVector<T>& v) const
    {
        if (dim != v.dim)
            throw std::runtime_error("向量维数不同，无法点乘");
        T sum = 0;
        for (int i = 0; i < dim; i++)
            sum += data[i] * v.data[i];
        return sum;
    }

    MyVector<T> operator*(const T& v) const
    {
        MyVector<T> ret = *this;
        for (int i = 0; i < dim; i++)
            ret[i] = v * data[i];
        return ret;
    }

    friend MyVector<T> operator*(const T& s, const MyVector<T>& v)
    {
        MyVector<T> ret(v.dim);
        for (int i = 0; i < v.dim; i++)
            ret[i] = s * v.data[i];
        return ret;
    }

    MyVector<T> operator+(const MyVector<T>& v) const
    {
        MyVector<T> ret = *this;
        ret += v;
        return ret;
    }

    MyVector<T> operator-(const MyVector<T>& v) const
    {
        MyVector<T> ret = *this;
        ret -= v;
        return ret;
    }

    MyVector<T> operator/(const T& s) const
    {
        MyVector<T> ret = *this;
        for (int i = 0; i < dim; i++)
            ret[i] = data[i] / s;
        return ret;
    }

    bool operator==(const MyVector<T>& v) const
    {
        if (dim != v.dim)
            return false;
        for (int i = 0; i < dim; i++)
        {
            if (data[i] != v.data[i])
                return false;
        }
        return true;
    }

    bool operator!=(const MyVector<T>& v) const
    {
        return !(*this == v);
    }

    friend std::ostream& operator<<(std::ostream& out, const MyVector<T>& v)
    {
        out << "(";
        for (int i = 0; i < v.dim; i++)
        {
            if (i > 0)
                out << ",";
            out << v.data[i];
        }
        out << ")";
        return out;
    }

    friend std::istream& operator>>(std::istream& in, MyVector<T>& v)
    {
        for (int i = 0; i < v.dim; i++)
            in >> v.data[i];
        return in;
    }
};

#endif // MYVECTOR_H_INCLUDED
