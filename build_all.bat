@echo off
title Build All - RAT System
color 0A

echo ========================================
echo Building RAT System (Server + Client)
echo ========================================
echo.

REM Check if g++ is available
where g++ >nul 2>&1
if errorlevel 1 (
    echo [ERROR] g++ compiler not found!
    echo.
    echo Please install MinGW-w64:
    echo 1. Download from: https://www.msys2.org/
    echo 2. Install MSYS2
    echo 3. Run: pacman -S mingw-w64-x86_64-gcc
    echo 4. Add to PATH: C:\msys64\mingw64\bin
    echo.
    echo Or download directly from:
    echo https://sourceforge.net/projects/mingw-w64/
    echo.
    pause
    exit /b 1
)

echo [OK] Compiler found: g++
echo.

REM Stop running processes
echo ========================================
echo Stopping running processes...
echo ========================================
taskkill /F /IM server.exe 2>nul
taskkill /F /IM client.exe 2>nul
echo [OK] Process cleanup complete
echo.
echo.

REM Clean all object files
echo ========================================
echo [0/3] Cleaning old object files...
echo ========================================
echo Removing *.o files from server...
del /Q server\*.o 2>nul
echo Removing *.o files from client...
del /Q client\*.o 2>nul
echo [OK] Clean complete
echo.
echo.

REM Build Server
echo ========================================
echo [1/3] Building Server...
echo ========================================
cd server
call build.bat
if errorlevel 1 (
    cd ..
    echo.
    echo [ERROR] Server build failed!
    pause
    exit /b 1
)
cd ..

echo.
echo.

REM Build Client
echo ========================================
echo [2/3] Building Client...
echo ========================================
cd client
call build.bat
if errorlevel 1 (
    cd ..
    echo.
    echo [ERROR] Client build failed!
    pause
    exit /b 1
)
cd ..

echo.
echo.
echo ========================================
echo BUILD COMPLETE!
echo ========================================
echo.
echo Created files:
echo   server\server.exe  - RAT Server
echo   client\client.exe  - Console Client
echo.
echo Next steps:
echo 1. Run server\server.exe on target machine
echo 2. Run client\client.exe to control
echo    OR use Web Client (see web_client folder)
echo.
echo ========================================
pause
