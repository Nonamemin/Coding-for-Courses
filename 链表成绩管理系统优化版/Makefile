# ==========================================================
# 基于自定义链表类模板的学生成绩管理系统（优化版）
# 用法：
#   make         编译全部
#   make test    运行链表模板自测（32 项）
#   make bench   运行性能对比
#   make clean   清理
# ==========================================================
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -I include

all: student_system linkedlist_test benchmark

student_system: src/Student.cpp src/main.cpp include/Student.h include/LinkedList.h include/console_utf8.h
	$(CXX) $(CXXFLAGS) src/Student.cpp src/main.cpp -o student_system

linkedlist_test: bench/linkedlist_test.cpp include/LinkedList.h
	$(CXX) $(CXXFLAGS) bench/linkedlist_test.cpp -o linkedlist_test

benchmark: bench/benchmark.cpp include/LinkedList.h
	$(CXX) $(CXXFLAGS) bench/benchmark.cpp -o benchmark

test: linkedlist_test
	@./linkedlist_test

bench: benchmark
	@./benchmark

clean:
	rm -f student_system linkedlist_test benchmark
	rm -f *.exe

.PHONY: all test bench clean
