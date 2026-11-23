@echo off
setlocal
cd /d "%~dp0"
if not exist "build" mkdir "build"
if not exist "data" mkdir "data"
echo Compiling CA 2 C++ Program...
g++ -std=c++11 -Wall -Wextra "src\52_CAP455_CA2_Community_Newspaper_Editorial_Desk.cpp" -o "build\newspaper_ca2.exe"
if errorlevel 1 (
    echo.
    echo Compilation failed. Please make sure MinGW g++ is in your PATH.
    pause
    exit /b 1
)
echo Compilation successful! Running program...
echo.
"build\newspaper_ca2.exe"
pause
