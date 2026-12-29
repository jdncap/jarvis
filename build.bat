@echo off
g++ -std=c++17 -O2 -Wall main.cpp -o jarvis.exe -mwindows -luser32 -lgdi32 -lpsapi
if %errorlevel% neq 0 exit /b %errorlevel%
echo Build succeeded: jarvis.exe