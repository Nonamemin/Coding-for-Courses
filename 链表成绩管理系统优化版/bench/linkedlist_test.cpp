#include "LinkedList.h"

#include <algorithm>
#include <iostream>
#include <list>
#include <string>
#include <vector>

static int g_pass = 0;
static int g_fail = 0;

static void check(bool ok, const std::string& what)
{
    if (ok) {
        ++g_pass;
    } else {
        ++g_fail;
        std::cout << "  [FAIL] " << what << "\n";
    }
}

template <typename T>
static std::vector<T> toVec(const LinkedList<T>& l)
{
    std::vector<T> v;
    for (typename LinkedList<T>::const_iterator it = l.begin(); it != l.end(); ++it) {
        v.push_back(*it);
    }
    return v;
}

static void test_basic()
{
    std::cout << "[1] 基本操作\n";
    LinkedList<int> l;
    check(l.empty(), "初始为空");
    check(l.size() == 0, "初始 size 为 0");

    l.push_back(1);
    l.push_back(2);
    l.push_front(0);
    check(l.size() == 3, "push 后 size 为 3");
    check(l.front() == 0 && l.back() == 2, "front/back 正确");

    std::vector<int> v = toVec(l);
    check(v == std::vector<int>({0, 1, 2}), "顺序为 0 1 2");

    l.pop_front();
    l.pop_back();
    check(l.size() == 1 && l.front() == 1, "pop_front/pop_back 正确");
}

static void test_iterator_erase()
{
    std::cout << "[2] 迭代器与 erase\n";
    LinkedList<int> l;
    for (int i = 0; i < 5; ++i) {
        l.push_back(i);
    }

    for (LinkedList<int>::iterator it = l.begin(); it != l.end(); ++it) {
        if (*it == 2) {
            it = l.erase(it);
            break;
        }
    }
    check(l.size() == 4, "erase 后 size 为 4");
    std::vector<int> v = toVec(l);
    check(v == std::vector<int>({0, 1, 3, 4}), "erase 后顺序正确");

    int sum = 0;
    for (int x : l) {
        sum += x;
    }
    check(sum == 8, "范围 for 求和为 8");
}

static void test_predicates()
{
    std::cout << "[3] find_if / remove_if / for_each\n";
    LinkedList<int> l({1, 2, 3, 4, 5, 6});

    LinkedList<int>::iterator it = l.find_if([](int x) { return x > 3; });
    check(it != l.end() && *it == 4, "find_if 找到第一个 >3 的元素 4");

    check(l.find(99) == l.end(), "find 不存在的值返回 end");

    std::size_t removed = l.remove_if([](int x) { return x % 2 == 0; });
    check(removed == 3, "remove_if 删掉 3 个偶数");
    check(toVec(l) == std::vector<int>({1, 3, 5}), "remove_if 后剩 1 3 5");

    int cnt = 0;
    l.for_each([&cnt](int) { ++cnt; });
    check(cnt == 3, "for_each 遍历 3 个元素");
}

static void test_sort()
{
    std::cout << "[4] 原地归并排序\n";
    LinkedList<int> l({5, 1, 4, 2, 8, 3, 7, 6});
    l.sort();
    check(toVec(l) == std::vector<int>({1, 2, 3, 4, 5, 6, 7, 8}), "升序排序正确");

    {
        LinkedList<int> d({3, 1, 4, 1, 5, 9, 2, 6});
        d.sort(std::greater<int>());
        check(toVec(d) == std::vector<int>({9, 6, 5, 4, 3, 2, 1, 1}), "降序排序正确");
    }

    LinkedList<int> e;
    e.sort();
    check(e.empty(), "空表排序不崩溃");

    LinkedList<int> one({42});
    one.sort();
    check(one.size() == 1 && one.front() == 42, "单元素排序正确");

    LinkedList<int> s({1, 2, 3, 4, 5});
    s.sort();
    check(toVec(s) == std::vector<int>({1, 2, 3, 4, 5}), "已有序表排序后不变");

    LinkedList<int> r({5, 4, 3, 2, 1});
    r.sort();
    check(toVec(r) == std::vector<int>({1, 2, 3, 4, 5}), "逆序表排序正确");

    LinkedList<int> dup({3, 1, 3, 2, 3, 1});
    dup.sort();
    check(toVec(dup) == std::vector<int>({1, 1, 2, 3, 3, 3}), "含重复值排序正确");
}

static void test_copy_move()
{
    std::cout << "[5] 拷贝 / 移动语义\n";
    LinkedList<int> a({1, 2, 3});
    LinkedList<int> b(a);
    check(b.size() == 3 && toVec(b) == toVec(a), "拷贝构造结果一致");
    b.push_back(4);
    check(a.size() == 3, "修改副本不影响原表（深拷贝）");

    LinkedList<int> c;
    c = a;
    check(toVec(c) == toVec(a), "拷贝赋值结果一致");
    c.push_front(0);
    check(a.front() == 1, "拷贝赋值后互不影响");

    LinkedList<int>& ref = c;
    c = ref;
    check(c.size() == 4, "自赋值后 size 不变");

    LinkedList<int> d(std::move(a));
    check(d.size() == 3 && toVec(d) == std::vector<int>({1, 2, 3}), "移动构造接管数据");
    check(a.empty(), "移动构造后源表为空");

    LinkedList<int> e;
    e = std::move(d);
    check(e.size() == 3, "移动赋值后目标有 3 个元素");
    check(d.empty(), "移动赋值后源表为空");
}

static void test_vs_std_list()
{
    std::cout << "[6] 与 std::list 行为一致性\n";
    std::vector<int> src = {5, 3, 8, 1, 9, 2, 7, 4, 6, 0};

    LinkedList<int> ll;
    std::list<int> sl;
    for (int x : src) {
        ll.push_back(x);
        sl.push_back(x);
    }
    ll.sort();
    sl.sort();

    std::vector<int> v1 = toVec(ll);
    std::vector<int> v2(sl.begin(), sl.end());
    check(v1 == v2, "排序结果与 std::list::sort 一致");

    ll.remove_if([](int x) { return x % 2 == 0; });
    sl.remove_if([](int x) { return x % 2 == 0; });
    std::vector<int> v3 = toVec(ll);
    std::vector<int> v4(sl.begin(), sl.end());
    check(v3 == v4, "remove_if 结果与 std::list 一致");
}

int main()
{
    std::cout << "========== LinkedList<T> 自测 ==========\n\n";
    test_basic();
    test_iterator_erase();
    test_predicates();
    test_sort();
    test_copy_move();
    test_vs_std_list();
    std::cout << "\n通过 " << g_pass << " 项，失败 " << g_fail << " 项\n";
    return g_fail == 0 ? 0 : 1;
}
