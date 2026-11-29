@echo off
setlocal
cd /d "%~dp0"
title CampusFlow - Console Application
if not exist build mkdir build
where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ was not found. Install MSYS2 UCRT64 GCC and add its bin folder to PATH.
  pause
  exit /b 1
)
echo Building the original C++ console application...
g++ -std=c++11 -O2 src\console\Student_Information_System.cpp -o build\CampusFlowConsole.exe
if errorlevel 1 (
  echo BUILD FAILED.
  pause
  exit /b 1
)
echo Starting CampusFlow console application...
build\CampusFlowConsole.exe
pause
