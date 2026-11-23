@echo off
setlocal
cd /d "%~dp0"
if not exist "build" mkdir "build"
if not exist "data" mkdir "data"
echo Compiling CA 3 C++ Program (Units IV - V: Reuse & Delete)...
g++ -std=c++11 -Wall -Wextra "src\52_CAP455_CA3_Community_Newspaper_Editorial_Desk.cpp" -o "build\newspaper_ca3.exe"
if errorlevel 1 (
    echo.
    echo Compilation failed. Ensure MinGW g++ is in your PATH.
    pause
    exit /b 1
)
echo Compilation successful! Running program...
echo.
"build\newspaper_ca3.exe"
pause
