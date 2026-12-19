#include "Student.h"
#include "LinkedList.h"
#include "console_utf8.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

static LinkedList<Student> g_db;
static LinkedList<Student> g_undo;
static bool                g_hasUndo = false;

static const std::vector<std::string> g_courses = {"数学", "英语", "程序设计"};

static void printLine()
{
    std::cout << "------------------------------------------------------------\n";
}

static bool readDouble(double& out)
{
    std::string line;
    if (!std::getline(std::cin, line)) {
        return false;
    }
    std::istringstream is(line);
    if (!(is >> out)) {
        return false;
    }
    return true;
}

static void printHead()
{
    std::cout << std::left
              << std::setw(12) << "学号"
              << std::setw(12) << "姓名"
              << std::setw(12) << "班级"
              << std::setw(8)  << "总分"
              << std::setw(8)  << "平均"
              << "及格\n";
    printLine();
}

static void printRow(const Student& s)
{
    std::ostringstream os;
    os << std::fixed << std::setprecision(1)
       << std::left << std::setw(12) << s.id()
       << std::setw(12) << s.name()
       << std::setw(12) << s.cls()
       << std::setw(8)  << s.total()
       << std::setw(8)  << s.average()
       << (s.pass() ? "是" : "否");
    std::cout << os.str() << "\n";
}

static void printAll()
{
    if (g_db.empty()) {
        std::cout << "（当前没有任何学生记录）\n";
        return;
    }
    printHead();
    g_db.for_each([](const Student& s) { printRow(s); });
    printLine();
    std::cout << "共 " << g_db.size() << " 条记录。\n";
}

static LinkedList<Student>::iterator findById(const std::string& id)
{
    return g_db.find_if([&id](const Student& s) { return s.id() == id; });
}

static void inputScores(Student& s)
{
    for (const std::string& c : g_courses) {
        if (s.hasCourse(c)) {
            continue;
        }
        std::cout << "  " << c << " 成绩: ";
        double v = 0.0;
        if (!readDouble(v) || v < 0.0 || v > 100.0) {
            std::cout << "  成绩非法，按 0 分处理。\n";
            v = 0.0;
        }
        s.setScore(c, v);
    }
}

static void showStats()
{
    if (g_db.empty()) {
        std::cout << "（没有数据，无法统计）\n";
        return;
    }

    double sumAvg = 0.0;
    const Student* best = nullptr;
    const Student* worst = nullptr;
    int passCnt = 0;
    int failCnt = 0;

    for (LinkedList<Student>::const_iterator it = g_db.begin(); it != g_db.end(); ++it) {
        sumAvg += it->average();
        if (best == nullptr || *best < *it) {
            best = &(*it);
        }
        if (worst == nullptr || *it < *worst) {
            worst = &(*it);
        }
        if (it->pass()) {
            ++passCnt;
        }
        if (it->failCount() > 0) {
            ++failCnt;
        }
    }

    std::size_t n = g_db.size();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "学生人数        : " << n << "\n";
    std::cout << "班级平均分      : " << sumAvg / static_cast<double>(n) << "\n";
    std::cout << "最高平均分      : " << best->average() << "（" << best->name() << "）\n";
    std::cout << "最低平均分      : " << worst->average() << "（" << worst->name() << "）\n";
    std::cout << "全部及格人数    : " << passCnt << "\n";
    std::cout << "存在不及格人数  : " << failCnt << "\n";
    std::cout << "及格率          : "
              << 100.0 * static_cast<double>(passCnt) / static_cast<double>(n) << " %\n";

    std::cout << "\n单科统计：\n";
    std::cout << std::left << std::setw(12) << "课程" << std::setw(10) << "平均"
              << std::setw(10) << "最高" << std::setw(10) << "最低" << "及格率\n";
    for (const std::string& c : g_courses) {
        double sum = 0.0;
        double hi = -1.0;
        double lo = 101.0;
        int p = 0;
        int cnt = 0;
        for (LinkedList<Student>::const_iterator it = g_db.begin(); it != g_db.end(); ++it) {
            double v = 0.0;
            if (!it->getScore(c, v)) {
                continue;
            }
            sum += v;
            if (v > hi) hi = v;
            if (v < lo) lo = v;
            if (v >= 60.0) ++p;
            ++cnt;
        }
        if (cnt == 0) {
            continue;
        }
        std::cout << std::left << std::setw(12) << c
                  << std::setw(10) << sum / cnt
                  << std::setw(10) << hi
                  << std::setw(10) << lo
                  << (100.0 * p / cnt) << " %\n";
    }

    int seg[5] = {0, 0, 0, 0, 0};
    for (LinkedList<Student>::const_iterator it = g_db.begin(); it != g_db.end(); ++it) {
        double a = it->average();
        if (a < 60.0)      ++seg[0];
        else if (a < 70.0) ++seg[1];
        else if (a < 80.0) ++seg[2];
        else if (a < 90.0) ++seg[3];
        else               ++seg[4];
    }
    std::cout << "\n平均分成绩段分布：\n";
    std::cout << "  <60: " << seg[0] << "   60-69: " << seg[1]
              << "   70-79: " << seg[2] << "   80-89: " << seg[3]
              << "   90-100: " << seg[4] << "\n";
    std::cout.unsetf(std::ios::fixed);
}

static void filterByClass()
{
    std::cout << "要筛选的班级: ";
    std::string cls;
    std::getline(std::cin, cls);
    if (cls.empty()) {
        std::cout << "已取消。\n";
        return;
    }

    bool found = false;
    for (LinkedList<Student>::const_iterator it = g_db.begin(); it != g_db.end(); ++it) {
        if (it->cls() == cls) {
            if (!found) {
                printHead();
                found = true;
            }
            printRow(*it);
        }
    }
    if (!found) {
        std::cout << "该班级没有学生记录。\n";
    }
}

static void searchByName()
{
    std::cout << "姓名关键字（可包含的部分）: ";
    std::string key;
    std::getline(std::cin, key);
    if (key.empty()) {
        std::cout << "已取消。\n";
        return;
    }

    bool found = false;
    for (LinkedList<Student>::const_iterator it = g_db.begin(); it != g_db.end(); ++it) {
        if (it->name().find(key) != std::string::npos) {
            if (!found) {
                printHead();
                found = true;
            }
            printRow(*it);
        }
    }
    if (!found) {
        std::cout << "没有找到匹配的学生。\n";
    }
}

static void eraseStudent()
{
    std::cout << "要删除的学号: ";
    std::string id;
    std::getline(std::cin, id);
    if (id.empty()) {
        std::cout << "已取消。\n";
        return;
    }

    LinkedList<Student>::iterator it = findById(id);
    if (it == g_db.end()) {
        std::cout << "未找到该学号。\n";
        return;
    }

    g_undo.clear();
    g_undo.push_back(*it);
    g_hasUndo = true;

    g_db.erase(it);
    std::cout << "删除成功。（可输入 13 撤销）\n";
}

static void undoErase()
{
    if (!g_hasUndo || g_undo.empty()) {
        std::cout << "没有可撤销的删除操作。\n";
        return;
    }
    g_db.push_back(g_undo.front());
    g_undo.clear();
    g_hasUndo = false;
    std::cout << "已撤销，学生记录已恢复到表尾。\n";
}

static void loadSample()
{
    g_db.clear();
    const char* ids[]   = {"2024000001", "2024000002", "2024000003"};
    const char* names[] = {"ZhangSan", "LiSi", "WangWu"};
    const char* clss[]  = {"计算机1班", "软件1班", "计算机1班"};
    double sc[][3] = {{92, 85, 88}, {78, 90, 72}, {60, 60, 60}};

    for (int i = 0; i < 3; ++i) {
        Student s(ids[i], names[i], clss[i]);
        s.setScore("数学", sc[i][0]);
        s.setScore("英语", sc[i][1]);
        s.setScore("程序设计", sc[i][2]);
        g_db.push_back(std::move(s));
    }
    std::cout << "已载入 3 条示例数据。\n";
}

static void saveToFile()
{
    std::ofstream out("students.txt");
    if (!out) {
        std::cout << "无法写文件。\n";
        return;
    }
    g_db.for_each([&out](const Student& s) {
        out << s.toLine() << "\n";
    });
    std::cout << "已保存 " << g_db.size() << " 条到 students.txt。\n";
}

static void loadFromFile()
{
    std::ifstream in("students.txt");
    if (!in) {
        std::cout << "无法读文件。\n";
        return;
    }
    int cnt = 0;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        Student s;
        if (s.fromLine(line)) {
            g_db.push_back(std::move(s));
            ++cnt;
        }
    }
    std::cout << "已读取 " << cnt << " 条记录。\n";
}

static void runMenu()
{
    while (true) {
        std::cout << "\n=========== 学生成绩管理系统（自定义链表版） ===========\n";
        std::cout << " 1. 添加学生         2. 删除学生（可撤销）\n";
        std::cout << " 3. 修改学生信息     4. 按学号查询\n";
        std::cout << " 5. 显示全部         6. 按平均分排序（原地归并）\n";
        std::cout << " 7. 统计信息         8. 录入各科成绩\n";
        std::cout << " 9. 载入示例数据    10. 保存到文件\n";
        std::cout << "11. 从文件读取      12. 按班级筛选\n";
        std::cout << "13. 撤销删除        14. 按姓名模糊搜索\n";
        std::cout << " 0. 退出\n";
        std::cout << "请选择: ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            break;
        }
        int choice = -1;
        {
            std::istringstream is(line);
            if (!(is >> choice)) {
                std::cout << "输入无效，请重新选择。\n";
                continue;
            }
        }

        switch (choice) {
        case 0:
            std::cout << "已退出。\n";
            return;

        case 1: {
            std::vector<std::string> parts;
            std::string seg;
            std::string s;
            std::getline(std::cin, s);
            if (s.empty()) {
                std::cout << "已取消。\n";
                break;
            }
            {
                std::istringstream is(s);
                while (is >> seg) {
                    parts.push_back(seg);
                }
            }
            if (parts.size() < 3) {
                std::cout << "需要学号、姓名、班级三个字段（姓名中的空格请用 _ 代替）。\n";
                break;
            }
            if (findById(parts[0]) != g_db.end()) {
                std::cout << "学号已存在，添加失败。\n";
                break;
            }

            std::string name = parts[1];
            for (std::size_t i = 0; i < name.size(); ++i) {
                if (name[i] == '_') name[i] = ' ';
            }
            Student st(parts[0], name, parts[2]);
            inputScores(st);
            g_db.push_back(std::move(st));
            std::cout << "添加成功。\n";
            break;
        }
        case 2:
            eraseStudent();
            break;

        case 3: {
            std::cout << "要修改的学号: ";
            std::string id;
            std::getline(std::cin, id);
            LinkedList<Student>::iterator it = findById(id);
            if (it == g_db.end()) {
                std::cout << "未找到该学号。\n";
                break;
            }
            std::cout << "当前: " << *it << "\n";
            std::cout << "新姓名（直接回车不改，可含空格）: ";
            std::string v;
            std::getline(std::cin, v);
            if (!v.empty()) {
                it->setName(v);
            }
            std::cout << "新班级（直接回车不改）: ";
            std::getline(std::cin, v);
            if (!v.empty()) {
                it->setCls(v);
            }
            std::cout << "修改成功。\n";
            break;
        }
        case 4: {
            std::cout << "学号: ";
            std::string id;
            std::getline(std::cin, id);
            LinkedList<Student>::iterator it = findById(id);
            if (it == g_db.end()) {
                std::cout << "未找到该学号。\n";
            } else {
                std::cout << *it << "\n";
            }
            break;
        }
        case 5:
            printAll();
            break;

        case 6:
            g_db.sort(std::greater<Student>());
            std::cout << "已按平均分降序（原地链表归并排序，未拷贝元素）。\n";
            printAll();
            break;

        case 7:
            showStats();
            break;

        case 8: {
            std::cout << "学号: ";
            std::string id;
            std::getline(std::cin, id);
            LinkedList<Student>::iterator it = findById(id);
            if (it == g_db.end()) {
                std::cout << "未找到该学号。\n";
            } else {
                inputScores(*it);
                std::cout << "录入完成。\n";
            }
            break;
        }
        case 9:
            loadSample();
            break;

        case 10:
            saveToFile();
            break;

        case 11:
            loadFromFile();
            break;

        case 12:
            filterByClass();
            break;

        case 13:
            undoErase();
            break;

        case 14:
            searchByName();
            break;

        default:
            std::cout << "无效选项。\n";
            break;
        }
    }
}

int main()
{
    initConsoleUtf8();

    std::cout << "============================================================\n";
    std::cout << "  学生成绩管理系统（自定义链表 LinkedList<Student>）\n";
    std::cout << "  容器：自实现双向链表模板，带 O(1) 尾插、O(n log n) 归并排序\n";
    std::cout << "============================================================\n";

    runMenu();
    return 0;
}
