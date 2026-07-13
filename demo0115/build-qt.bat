@echo off
chcp 65001 >nul
REM ============================================
REM 在 Cursor 中构建 Qt 项目 - 排除 c:\mingw 干扰
REM 用法：在 Cursor 终端运行 .\build-qt.bat
REM ============================================

REM 仅使用 Qt 64 位工具链，完全排除系统 PATH 中的 c:\mingw
set "PATH=D:\Qt\5.14.2\mingw73_64\bin;D:\Qt\Tools\mingw730_64\bin"

cd /d "%~dp0"

echo [1/3] 清理...
"D:\Qt\Tools\mingw730_64\bin\mingw32-make.exe" -f Makefile clean 2>nul
if exist Makefile.Release del /q release\*.o release\*.cpp 2>nul

echo [2/3] 运行 qmake...
"D:\Qt\5.14.2\mingw73_64\bin\qmake.exe" demo0115.pro -spec win32-g++

echo [3/3] 编译...
"D:\Qt\Tools\mingw730_64\bin\mingw32-make.exe"

if exist release\demo0115.exe (
    echo.
    echo ===== 编译成功 =====
    if not exist release\images mkdir release\images
    copy /Y resources\images\PixPin_2026-03-08_21-12-38.png release\images\ >nul 2>&1
    copy /Y resources\images\PixPin_2026-03-08_21-11-09.png release\images\ >nul 2>&1
    echo 运行: .\release\demo0115.exe
    start "" "%~dp0release\demo0115.exe"
) else (
    echo.
    echo ===== 编译失败 =====
)
echo.
pause
