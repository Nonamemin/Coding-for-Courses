// =====================================================================
//  main.cpp —— MyString 类功能与异常处理测试程序
// =====================================================================
#include "MyString.h"
#ifdef _WIN32
#include <windows.h>    // 用于设置 Windows 控制台 UTF-8 编码，防止中文乱码
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    cout << "===== 1. 测试四大函数（构造、深拷贝、赋值） =====" << endl;
    MyString s0;                            // 默认构造空串
    MyString s1("Hello");                   // 转换构造
    MyString s2 = s1;                       // 深拷贝构造
    s2[0] = 'h';                            // 修改副本首字母，验证不影响原对象 s1

    cout << "空串 s0 长度: " << s0.length() << ", empty(): " << s0.empty() << endl;
    cout << "原串 s1: " << s1 << " (修改副本 s2 后 s1 不变，深拷贝成功)" << endl;
    cout << "副本 s2: " << s2 << endl;

    MyString s3;
    s3 = s1;                                // 深赋值运算
    s3 = s3;                                // 自赋值安全测试
    cout << "赋值后 s3: " << s3 << endl;

    cout << "\n===== 2. 测试拼接运算符（+ 与 +=） =====" << endl;
    MyString s4 = s1 + " World";            // 对象 + C字符串
    MyString s5 = "Hi, " + s4;              // C字符串 + 对象（依赖友元 operator+）
    s4 += "!";                              // 追加 +=
    cout << "s1 + \" World\" 再 += \"!\" => " << s4 << endl;
    cout << "\"Hi, \" + s4             => " << s5 << endl;

    cout << "\n===== 3. 测试关系比较运算符 =====" << endl;
    MyString a("apple"), b("banana"), c("apple");
    cout << boolalpha;                      // 让 bool 输出为 true / false
    cout << "\"apple\" == \"apple\"  : " << (a == c) << endl;
    cout << "\"apple\" != \"banana\" : " << (a != b) << endl;
    cout << "\"apple\" <  \"banana\" : " << (a <  b) << endl;
    cout << "\"banana\" > \"apple\"  : " << (b >  a) << endl;

    cout << "\n===== 4. 测试常用成员函数（length / c_str / substr） =====" << endl;
    cout << "s4 长度 length(): " << s4.length() << endl;
    cout << "s4 转 C 字符串 strlen(s4.c_str()): " << strlen(s4.c_str()) << endl;
    cout << "s4.substr(6, 5) 截取子串: " << s4.substr(6, 5) << endl;

    cout << "\n===== 5. 测试异常处理（try - catch 越界保护） =====" << endl;
    try
    {
        cout << "尝试访问 s1[10]..." << endl;
        cout << s1[10] << endl;             // 触发下标越界异常
    }
    catch (const char* msg)
    {
        cout << "成功捕获异常 -> " << msg << endl;
    }

    try
    {
        cout << "尝试截取 s1.substr(-1, 3)..." << endl;
        cout << s1.substr(-1, 3) << endl;   // 触发子串越界异常
    }
    catch (const char* msg)
    {
        cout << "成功捕获异常 -> " << msg << endl;
    }

    // 如需交互测试键盘输入 operator>>，可取消下方 4 行注释：
    // MyString input;
    // cout << "\n请输入一个字符串: ";
    // cin >> input;
    // cout << "你输入的是: " << input << " (长度 " << input.length() << ")" << endl;

    cout << "\n===== 全部测试正常结束 =====" << endl;
    return 0;
}
