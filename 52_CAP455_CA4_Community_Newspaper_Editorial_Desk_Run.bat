@echo off
setlocal
cd /d "%~dp0"
if not exist "build" mkdir "build"
if not exist "data" mkdir "data"
echo Compiling CA 4 C++ Program (Unit VI: Exceptions, Templates, STL & Full CRUD)...
g++ -std=c++11 -Wall -Wextra "src\52_CAP455_CA4_Community_Newspaper_Editorial_Desk.cpp" -o "build\newspaper_ca4.exe"
if errorlevel 1 (
    echo.
    echo Compilation failed. Ensure MinGW g++ is installed and in your PATH.
    pause
    exit /b 1
)
echo Compilation successful! Running program...
echo.
"build\newspaper_ca4.exe"
pause
