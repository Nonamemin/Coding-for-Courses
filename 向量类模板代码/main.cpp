#include <iostream>
#include <stdexcept>
#include "MyVector.h"
#include "Vector.h"
using namespace std;


struct TestStats
{
    int passed;
    int failed;

    TestStats(): passed(0),failed(0) {}
};

template <class E,class F>
void expectThrow(TestStats& stats,const char* name,F action)
{
    try
    {
        action();
        cout << "FAIL " << name << " (no exception)" << endl;
        stats.failed++;
    }
    catch (const E& e)
    {
        cout << "PASS " << name << " -> " << e.what() << endl;
        stats.passed++;
    }
    catch (...)
    {
        cout << "FAIL " << name << " (wrong exception)" << endl;
        stats.failed++;
    }
}

void checkResult(TestStats& stats,const char* name, bool ok)
{
    if (ok)
    {
        cout << "PASS " << name << endl;
        stats.passed++;
    }
    else
    {
        cout << "FAIL " << name << endl;
        stats.failed++;
    }
}

void testComplex()
{
    MyVector<Complex> v1 = {Complex(1,2), Complex(3,4), Complex(5,6)};
    MyVector<Complex> v2 = {Complex(2,1), Complex(4,3), Complex(6,5)};
    Complex scalar(2,0);

    cout << "v1 = " << v1 << endl;
    cout << "v2 = " << v2 << endl;
    cout << "scalar = " << scalar << endl;
    cout << "------------------------" << endl;

    MyVector<Complex> v_add = v1 + v2;
    cout << "v1 + v2 = " << v_add << endl;
    MyVector<Complex> v_sub = v1 - v2;
    cout << "v1 - v2 = " << v_sub << endl;

    Complex v_dot = v1 * v2;
    cout << "v1 · v2 = " << v_dot << endl;

    // 向量与标量乘法（左乘+右乘）
    MyVector<Complex> v_mul1 = v1 * scalar;
    MyVector<Complex> v_mul2 = scalar * v1;
    cout << "v1 * scalar = " << v_mul1 << endl;
    cout << "scalar * v1 = " << v_mul2 << endl;

    // 向量与标量除法
    MyVector<Complex> v_div = v1 / scalar;
    cout << "v1 / scalar = " << v_div << endl;

    // 向量累加
    MyVector<Complex> v_acc = v1;
    v_acc += v2;
    cout << "v1 += v2 → " << v_acc << endl;

    // 向量相等判断
    cout << "v1 == v2 ? " << (v1 == v2 ? "Yes" : "No") << endl;
    cout << "v_add == v_acc ? " << (v_add == v_acc ? "Yes" : "No") << endl;
}
void testMyVector()
{
    try
    {
        MyVector<int> a(3);
        a[0] = 1; a[1] = 2; a[2] = 3;
        MyVector<int> b(3);
        b[0] = 4; b[1] = 5; b[2] = 6;

        cout << "a = " << a << endl;
        cout << "b = " << b << endl;
        MyVector<int> c = a + b;
        cout << "a + b = " << c << endl;

        a += b;
        cout << "a += b 之后 a = " << a << endl;

        cout << (a == c ? "a == c" : "a != c") << endl;

        // 测试缩放
        a.resize(5);
        a[3] = 100;
        a[4] = 200;
        cout << "resize 之后 a = " << a << "，维数：" << a.getdim() << endl;

        // 下面两行用来触发异常
        MyVector<int> x(2), y(3);
        //MyVector<int> z = x + y;
        cout << a[99];
    }
    catch (const invalid_argument& e)
    {
        cout << "invalid_argument: " << e.what() << endl;
    }
    catch (const out_of_range& e)
    {
        cout << "out_of_range: " << e.what() << endl;
    }
    catch (const runtime_error& e)
    {
        cout << "runtime_error: " << e.what() << endl;
    }
}
void testString()
{
    String str1 = "Hello", str2 = str1, str3;
    cout << "str1 = \"" << str1
         << "\"\nstr2 = \"" << str2
         << "\"\nstr3 = \"" << str3 << "\"" << endl;

    str3 = str2;
    str1 = "C++ program.";
    str2 = str3 + ", world!";
    cout << "str1 = \"" << str1
         << "\"\nstr2 = \"" << str2
         << "\"\nstr3 = \"" << str3 << "\"" << endl;

    cout << "\n清除对象的数据（即调整长度到0）..." << endl;
    str1.resize(0);
    str2.resize(0);
    str3.resize(0);
    cout << "str1 = \"" << str1
         << "\"\nstr2 = \"" << str2
         << "\"\nstr3 = \"" << str3 << "\"" << endl;
}

void testReliability(TestStats& stats)
{
    // 维数为负
    expectThrow<invalid_argument>(stats,"R1 negative dimension", []
    {
        MyVector<int> v(-1);
    });

    // 负下标
    expectThrow<out_of_range>(stats,"R2 negative index", []
    {
        MyVector<int> v(2);
        (void)v[-1];
    });

    // 上界越界
    expectThrow<out_of_range>(stats,"R3 upper index", []
    {
        MyVector<int> v(2);
        (void)v[2];
    });

    // 扩容为负长度
    expectThrow<invalid_argument>(stats,"R4 negative resize", []
    {
        MyVector<int> v(2);
        v.resize(-1);
    });

    // 不同维数相加
    expectThrow<runtime_error>(stats,"R5 add dimension mismatch", []
    {
        MyVector<int> a(2),b(3);
        (void)(a + b);
    });

    // 不同维数相减
    expectThrow<runtime_error>(stats,"R6 subtract dimension mismatch", []
    {
        MyVector<int> a(2),b(3);
        (void)(a - b);
    });

    // 不同维数点乘
    expectThrow<runtime_error>(stats,"R7 dot dimension mismatch", []
    {
        MyVector<int> a(2),b(3);
        (void)(a * b);
    });

    // 复数除零
    expectThrow<runtime_error>(stats,"R8 complex division by zero", []
    {
        Complex a(1,1),b(0,0);
        (void)(a / b);
    });
}

void testOther(TestStats& stats)
{
    // MyVector 的深拷贝
    {
        MyVector<int> a(2);
        a[0] = 1;
        a[1] = 2;
        MyVector<int> b = a;
        b[0] = 9;
        checkResult(stats,"O1 vector deep copy", a[0] == 1 && b[0] == 9);
    }

    // String 的深拷贝
    {
        String a("abc");
        String b = a;
        b.at(0) = 'x';
        checkResult(stats,"O2 string deep copy",a.at(0) == 'a' && b.at(0) == 'x');
    }

    // String 扩容后的零填充
    {
        String s("ab");
        s.push_back('c');
        s.resize(5);
        checkResult(stats, "O3 string resize padding",
                    s.size() == 5 &&
                    s.at(0) == 'a' && s.at(1) == 'b' && s.at(2) == 'c' &&
                    s.at(3) == '\0' && s.at(4) == '\0');
    }

    // 通过抽象基类引用调用 String 的重写函数
    {
        String s("C++");
        VECTOR<char>& base = s;
        base.push_back('!');
        base.resize(6);
        checkResult(stats, "O4 abstract polymorphism",
                    base.size() == 6 &&
                    base.at(0) == 'C' && base.at(1) == '+' && base.at(2) == '+' &&
                    base.at(3) == '!' && base.at(4) == '\0' && base.at(5) == '\0');
    }
}

int main()
{
    // 原有测试
    cout << "In testComplex..." << endl;
    testComplex();
    cout << endl << "In testMyVector..." << endl;
    testMyVector();
    cout << endl << "In testString..." << endl;
    testString();

    // 补充测试
    TestStats stats;
    cout << endl << "In testReliability..." << endl;
    testReliability(stats);
    cout << endl << "In testOther..." << endl;
    testOther(stats);

    cout << endl << "Supplemental tests summary: pass=" << stats.passed << " fail=" << stats.failed << endl;
    return stats.failed == 0 ? 0 : 1;
}
