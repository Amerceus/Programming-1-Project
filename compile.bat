@echo off
setlocal

cd /d "%~dp0"

set "GCC=D:\CodeBlocks\MinGW\bin\gcc.exe"
if not exist "%GCC%" (
    set "GCC=gcc"
)

"%GCC%" -g *.c -o main.exe
if errorlevel 1 (
    echo.
    echo Compilation failed.
    exit /b 1
)

.\main.exe

echo.
echo Compilation successful: main.exe
