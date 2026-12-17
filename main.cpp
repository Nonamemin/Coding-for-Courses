#include "MyVec.hpp"
#include <cassert>
#include <sstream>

int main() {
    Vector<double> a{ 3.0, 1.0, 2.0 };
    Vector<double> b{ 1.0, 2.0, 3.0 };
    std::cout << "[1] a = " << a << " b = " << b << " get=" << a.get() << "\n";
    assert(a.get() == 3 && a.dim() == 3);

    std::cout << "[2] a * b = " << (a * b) << "\n";
    assert(a * b == 11.0);               // 3*1 + 1*2 + 2*3

    a.sort();
    std::cout << "[3] sort(a) = " << a << "\n";
    assert(a[0] == 1.0 && a[2] == 3.0);

    const Vector<double>& ca = a;
    std::cout << "[4] const access: ca[0]=" << ca[0]
        << " x=" << ca.x() << " y=" << ca.y() << " z=" << ca.z()
        << " get=" << ca.get() << "\n";
    assert(ca[1] == 2.0 && ca.x() == 1.0 && ca.get() == 3);

    double sum = 0;
    for (double v : ca) sum += v;
    std::cout << "[5] const range-for sum = " << sum << "\n";
    assert(sum == 6.0);

    Vector<double> c = a - b;
    std::cout << "[6] a - b = " << c << "\n";
    assert(c[0] == 0.0 && c[1] == 0.0 && c[2] == 0.0);

    Vector<double> d(a);
    d[0] = 99.0;
    std::cout << "[7] d = " << d << " a = " << a << "\n";
    assert(a[0] == 1.0);                 // 深拷贝

    Vector<double> e;
    e = d;
    assert(e[0] == 99.0);
    e.add_dim(2);
    std::cout << "[8] e.add_dim(2) get=" << e.get() << "\n";
    assert(e.get() == 5);
    e.delete_dim(4);
    std::cout << "[9] e.delete_dim(4) get=" << e.get() << " e=" << e << "\n";
    assert(e.get() == 1 && e[0] == 99.0);

    Vector<double> f(3);
    std::istringstream in("4 5 6");
    in >> f;
    std::ostringstream out;
    out << f;
    std::cout << "[10] in/out = \"" << out.str() << "\"\n";
    assert(out.str() == "4 5 6 ");

    try {
        a* Vector<double>(2);
        std::cout << "[11] expected throw\n";
    }
    catch (const std::invalid_argument& ex) {
        std::cout << "[11] caught: " << ex.what() << "\n";
    }

    try {
        ca[5];
        std::cout << "[12] expected throw\n";
    }
    catch (const std::invalid_argument& ex) {
        std::cout << "[12] caught: " << ex.what() << "\n";
    }

    try {
        Vector<double> bad(0);
        std::cout << "[13] expected throw\n";
    }
    catch (const std::invalid_argument& ex) {
        std::cout << "[13] caught: " << ex.what() << "\n";
    }

    std::cout << "All tests passed\n";
}