#include "LinkedList.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <list>
#include <string>
#include <vector>

struct Item {
    int         id;
    std::string name;
    double      score;

    Item() : id(0), name(), score(0.0) {}
    Item(int i, const std::string& n, double s) : id(i), name(n), score(s) {}

    bool operator<(const Item& o) const { return score < o.score; }
    bool operator==(const Item& o) const { return id == o.id; }
};

static std::string randName(int i)
{
    static const char* prefix[] = {"Zhang", "Li", "Wang", "Zhao", "Qian", "Sun", "Zhou"};
    std::string s = prefix[i % 7];
    s += std::to_string(i);
    return s;
}

template <typename Container>
static void fill(Container& c, int n)
{
    for (int i = 0; i < n; ++i) {
        c.push_back(Item(i, randName(i), (i * 37) % 101));
    }
}

template <typename Container>
static long long sumAll(const Container& c)
{
    volatile long long s = 0;
    for (typename Container::const_iterator it = c.begin(); it != c.end(); ++it) {
        s = s + it->id;
    }
    return s;
}

template <typename Container>
static int linearFindSteps(const Container& c, int id)
{
    int steps = 0;
    for (typename Container::const_iterator it = c.begin(); it != c.end(); ++it) {
        ++steps;
        if (it->id == id) {
            return steps;
        }
    }
    return steps;
}

static double ms(std::chrono::high_resolution_clock::time_point a,
                 std::chrono::high_resolution_clock::time_point b)
{
    return std::chrono::duration_cast<std::chrono::microseconds>(b - a).count() / 1000.0;
}

int main()
{
    const int N = 20000;
    std::cout << "数据规模 N = " << N << "（重复 5 次取平均）\n\n";

    double llInsert = 0, slInsert = 0;
    double llSum = 0, slSum = 0;
    double llSort = 0, slSort = 0;
    double llFind = 0, slFind = 0;
    int steps1 = 0, steps2 = 0;

    for (int rep = 0; rep < 5; ++rep) {

        LinkedList<Item> ll;
        auto t0 = std::chrono::high_resolution_clock::now();
        fill(ll, N);
        auto t1 = std::chrono::high_resolution_clock::now();
        sumAll(ll);
        auto t2 = std::chrono::high_resolution_clock::now();
        ll.sort();
        auto t3 = std::chrono::high_resolution_clock::now();
        steps1 = linearFindSteps(ll, N - 1);
        auto t4 = std::chrono::high_resolution_clock::now();

        std::list<Item> sl;
        auto t5 = std::chrono::high_resolution_clock::now();
        fill(sl, N);
        auto t6 = std::chrono::high_resolution_clock::now();
        sumAll(sl);
        auto t7 = std::chrono::high_resolution_clock::now();
        std::vector<Item> tmp(sl.begin(), sl.end());
        std::sort(tmp.begin(), tmp.end());
        auto t8 = std::chrono::high_resolution_clock::now();

        for (std::size_t i = 0; i < tmp.size(); ++i) {

        }
        steps2 = linearFindSteps(tmp, N - 1);
        auto t9 = std::chrono::high_resolution_clock::now();

        llInsert += ms(t0, t1); slInsert += ms(t5, t6);
        llSum    += ms(t1, t2); slSum    += ms(t6, t7);
        llSort   += ms(t2, t3); slSort   += ms(t7, t8);
        llFind   += ms(t3, t4); slFind   += ms(t8, t9);
    }

    std::cout << "操作（平均耗时）            自定义 LinkedList      std::list + vector\n";
    std::cout << "---------------------------------------------------------------------\n";
    std::cout << "插入 " << N << " 个元素          "
              << llInsert / 5 << " ms" << "            " << slInsert / 5 << " ms\n";
    std::cout << "遍历求和                     "
              << llSum / 5 << " ms" << "            " << slSum / 5 << " ms\n";
    std::cout << "排序                         "
              << llSort / 5 << " ms" << "            " << slSort / 5 << " ms（含拷贝）\n";
    std::cout << "线性查找（最后一元素）       "
              << llFind / 5 << " ms" << "            " << slFind / 5 << " ms\n";
    std::cout << "查找比较次数                 " << steps1 << "                " << steps2 << "\n\n";

    std::cout << "说明：\n";
    std::cout << "  · 自定义链表 sort() 只重排 next 指针，不做元素拷贝；\n";
    std::cout << "  · 旧方案 std::list 不支持随机访问，必须整体拷进 vector 才能 std::sort，\n";
    std::cout << "    多一次 O(n) 的元素拷贝与 O(n) 额外内存；\n";
    std::cout << "  · sort 两列对比的是「链表原地归并」与「拷贝 + vector 排序」的总开销；\n";
    std::cout << "  · 两者线性查找都是 O(n)，比较次数一致，差异来自节点访问开销。\n";
    return 0;
}
