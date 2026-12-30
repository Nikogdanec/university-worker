@echo off
setlocal
cd /d "%~dp0"
where cl >nul 2>nul || call "%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" -arch=x64
if errorlevel 1 exit /b 1
set "opts=/nologo /std:c++17 /EHsc /utf-8 /W4 /D_CRT_SECURE_NO_WARNINGS"
cl %opts% main.cpp worker.cpp /Fe:university.exe || exit /b 1
cl %opts% tests.cpp worker.cpp /Fe:tests.exe || exit /b 1
tests.exe
