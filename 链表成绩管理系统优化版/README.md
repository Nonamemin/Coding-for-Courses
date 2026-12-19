# 基于自定义链表类模板的学生成绩管理系统（优化版）

本版本在初版基础上完成了容器层的自实现与多项优化：

- 用自实现 **`LinkedList<T>`** 替换 `std::list<Student>`
- 用 **原地归并排序** 替换「转 vector 再 std::sort」
- 新增按班级筛选、姓名模糊搜索、单科统计、成绩段分布、撤销删除
- 修复 Windows 控制台中文乱码与双击窗口闪退问题

> 源码中的注释已全部删除，代码含义见 [docs/代码讲解.md](docs/代码讲解.md) 与 [docs/项目报告.md](docs/项目报告.md)。

## 目录结构

```
链表成绩管理系统优化版/
├─ include/
│  ├─ LinkedList.h        自定义双向链表模板
│  ├─ Student.h           数据域类
│  └─ console_utf8.h      Windows 控制台 UTF-8 修复
├─ src/
│  ├─ Student.cpp         数据域实现
│  └─ main.cpp            菜单交互（15 项功能）
├─ bench/
│  ├─ linkedlist_test.cpp 链表模板自测（32 项）
│  └─ benchmark.cpp       与旧方案的性能对比
├─ docs/
│  ├─ 项目报告.md         完整项目报告
│  └─ 代码讲解.md         逐文件代码讲解
├─ students.txt           测试数据（6 名学生）
├─ build.bat              Windows 一键编译
└─ Makefile               Linux/macOS 一键编译
```

## 编译

### Windows

```bat
build.bat
```

生成 `student_system.exe`、`linkedlist_test.exe`、`benchmark.exe`。

### Linux / macOS

```bash
make            # 编译全部
make test       # 运行链表模板自测
make bench      # 运行性能对比
make clean
```

### 手工编译

```bash
g++ -std=c++17 -O2 -Wall -Wextra src/Student.cpp src/main.cpp -I include -o student_system
g++ -std=c++17 -O2 -Wall -Wextra bench/linkedlist_test.cpp -I include -o linkedlist_test
g++ -std=c++17 -O2 -Wall -Wextra bench/benchmark.cpp -I include -o benchmark
```

## 运行

```bash
./student_system          # 进入菜单
./linkedlist_test         # 链表模板自测：32 项通过
./benchmark               # 性能对比
```

## 测试数据

`students.txt` 含 6 名学生，覆盖：优秀、良好、恰好 60 分及格线、部分不及格、接近满分、严重不及格。
菜单里选择 `11` 即可读入。

## 文档

- [docs/项目报告.md](docs/项目报告.md)：架构、核心设计、优化点、性能对比、测试结果
- [docs/代码讲解.md](docs/代码讲解.md)：逐文件、逐模块的代码说明