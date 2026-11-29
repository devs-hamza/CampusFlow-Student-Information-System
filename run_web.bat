@echo off
setlocal
cd /d "%~dp0"
title CampusFlow - Web Application
if not exist build mkdir build

where g++ >nul 2>nul
if errorlevel 1 (
  echo ERROR: g++ was not found. Install MSYS2 UCRT64 GCC and add its bin folder to PATH.
  pause
  exit /b 1
)

echo Building CampusFlow web server...
where windres >nul 2>nul
if not errorlevel 1 (
  windres resources\campusflow.rc -O coff -o build\campusflow_icon.o
  if not errorlevel 1 (
    g++ -std=c++11 -O2 src\server.cpp build\campusflow_icon.o -o build\CampusFlow.exe -lws2_32
    if not errorlevel 1 goto launch
  )
  echo Icon build unavailable; retrying without the icon resource.
)
g++ -std=c++11 -O2 src\server.cpp -o build\CampusFlow.exe -lws2_32
if errorlevel 1 goto failed

:launch
echo.
echo CampusFlow is starting at http://127.0.0.1:8080
echo Keep this window open. Press Ctrl+C to stop the server.
start "" cmd /c "timeout /t 2 /nobreak >nul & start http://127.0.0.1:8080"
build\CampusFlow.exe
exit /b %errorlevel%

:failed
echo.
echo BUILD FAILED. Check your C++ compiler installation.
pause
exit /b 1
