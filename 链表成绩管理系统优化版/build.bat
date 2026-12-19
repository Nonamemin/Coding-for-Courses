@echo off
rem ============================================================
rem  Build script for the optimized linked-list student system
rem  ASCII only: .bat files with non-ASCII text break under
rem  some console code pages (e.g. CP936 in Chinese Windows)
rem ============================================================
cd /d "%~dp0"

echo [1/3] Compiling student_system ...
g++ -std=c++17 -O2 -Wall -Wextra src\Student.cpp src\main.cpp -I include -o student_system.exe
if errorlevel 1 goto fail

echo [2/3] Compiling linkedlist_test ...
g++ -std=c++17 -O2 -Wall -Wextra bench\linkedlist_test.cpp -I include -o linkedlist_test.exe
if errorlevel 1 goto fail

echo [3/3] Compiling benchmark ...
g++ -std=c++17 -O2 -Wall -Wextra bench\benchmark.cpp -I include -o benchmark.exe
if errorlevel 1 goto fail

echo.
echo ===== Build OK =====
echo   student_system.exe      - run the menu system
echo   linkedlist_test.exe     - 32 self-test checks for LinkedList
echo   benchmark.exe           - performance comparison
echo.
goto end

:fail
echo.
echo *** Build failed. Check g++ is in PATH. ***
exit /b 1

:end
endlocal
