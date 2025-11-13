@echo off
echo ========================================
echo Remote Administration Tool - Quick Start
echo ========================================
echo.
echo Choose an option:
echo 1. Run Server
echo 2. Run Client
echo 3. Exit
echo.
set /p choice="Enter your choice (1-3): "

if "%choice%"=="1" (
    echo.
    echo Starting Server...
    cd server
    start server.exe
    cd ..
) else if "%choice%"=="2" (
    echo.
    echo Starting Client...
    cd client
    start client.exe
    cd ..
) else if "%choice%"=="3" (
    exit
) else (
    echo Invalid choice!
    pause
)
