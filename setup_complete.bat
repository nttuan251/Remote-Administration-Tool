@echo off
setlocal enabledelayedexpansion
title Complete RAT System Setup
color 0B

echo.
echo ====================================================
echo    RAT System - Complete Setup Wizard
echo ====================================================
echo.
echo This wizard will help you setup the complete system:
echo   1. Check compiler installation (MinGW)
echo   2. Build Server and Client (C++)
echo   3. Check Node.js installation
echo   4. Setup Web Client
echo.
echo ====================================================
echo.
pause

REM ========================================
REM Step 1: Check MinGW
REM ========================================
echo.
echo [STEP 1/4] Checking C++ Compiler (MinGW)...
echo.

where g++ >nul 2>&1
if errorlevel 1 (
    echo [X] g++ compiler NOT FOUND!
    echo.
    echo Please install MinGW-w64:
    echo.
    echo Option 1 - MSYS2 ^(Recommended^):
    echo   1. Download: https://www.msys2.org/
    echo   2. Install MSYS2
    echo   3. Open MSYS2 terminal, run:
    echo      pacman -Syu
    echo      pacman -S mingw-w64-x86_64-gcc
    echo   4. Add to PATH: C:\msys64\mingw64\bin
    echo.
    echo Option 2 - WinLibs:
    echo   1. Download: https://winlibs.com/
    echo   2. Extract to C:\mingw64
    echo   3. Add to PATH: C:\mingw64\bin
    echo.
    set /p skip_build="Do you want to skip C++ build for now? (Y/N): "
    if /i "!skip_build!"=="Y" (
        echo [!] Skipping C++ build...
        goto CHECK_NODE
    ) else (
        echo.
        echo Please install compiler first, then run this script again.
        pause
        exit /b 1
    )
) else (
    echo [OK] Compiler found!
    g++ --version 2>nul | findstr /C:"gcc" 2>nul
)

REM ========================================
REM Step 2: Build C++ Server and Client
REM ========================================
echo.
echo [STEP 2/4] Building Server and Client...
echo.

set /p do_build="Do you want to build now? (Y/N): "
if /i "!do_build!"=="Y" (
    call build_all.bat
    if errorlevel 1 (
        echo.
        echo [X] Build failed!
        echo Please check errors above and try again.
        pause
        exit /b 1
    )
    echo.
    echo [OK] Server and Client built successfully!
) else (
    echo [!] Skipping build. You can build later with: build_all.bat
)

REM ========================================
REM Step 3: Check Node.js
REM ========================================
:CHECK_NODE
echo.
echo [STEP 3/4] Checking Node.js...
echo.

where node >nul 2>&1
if errorlevel 1 (
    echo [X] Node.js NOT FOUND!
    echo.
    echo Please install Node.js:
    echo   1. Download: https://nodejs.org/ ^(LTS version^)
    echo   2. Run installer
    echo   3. Restart this script
    echo.
    set /p skip_web="Do you want to skip Web Client setup? (Y/N): "
    if /i "!skip_web!"=="Y" (
        echo [!] Skipping Web Client setup...
        goto SUMMARY
    ) else (
        echo.
        echo Please install Node.js first, then run this script again.
        pause
        exit /b 1
    )
) else (
    echo [OK] Node.js found!
    node --version
)

REM ========================================
REM Step 4: Setup Web Client
REM ========================================
echo.
echo [STEP 4/4] Setting up Web Client...
echo.

if exist "web_client\node_modules" (
    echo [!] Web Client already setup (node_modules exists)
    set /p reinstall="Do you want to reinstall? (Y/N): "
    if /i "!reinstall!"=="N" (
        echo [OK] Using existing installation
        goto SUMMARY
    )
)

set /p do_setup="Do you want to setup Web Client now? (Y/N): "
if /i "!do_setup!"=="Y" (
    cd web_client
    echo Installing dependencies...
    call npm install
    if errorlevel 1 (
        echo [X] npm install failed!
        cd ..
        pause
        exit /b 1
    )
    cd ..
    echo [OK] Web Client setup complete!
) else (
    echo [!] Skipping Web Client setup. You can setup later with:
    echo    cd web_client
    echo    npm install
)

REM ========================================
REM Summary
REM ========================================
:SUMMARY
echo.
echo.
echo ====================================================
echo    SETUP COMPLETE!
echo ====================================================
echo.

REM Check what's ready
set cpp_ready=0
set web_ready=0

if exist "server\server.exe" (
    set cpp_ready=1
    echo [OK] C++ Server: READY
) else (
    echo [ ] C++ Server: Not built yet
)

if exist "client\client.exe" (
    echo [OK] C++ Client: READY
) else (
    echo [ ] C++ Client: Not built yet
)

if exist "web_client\node_modules" (
    set web_ready=1
    echo [OK] Web Client: READY
) else (
    echo [ ] Web Client: Not setup yet
)

echo.
echo ====================================================
echo    NEXT STEPS
echo ====================================================
echo.

if !cpp_ready!==1 (
    if !web_ready!==1 (
        echo You can start the complete system:
        echo   1. Run: start_system.bat
        echo   2. Choose option 3 ^(Start BOTH^)
        echo   3. Open browser: http://localhost:8080
        echo   4. Enter server IP and connect!
        echo.
        echo Or start individually:
        echo   - Server: cd server and run server.exe
        echo   - Web:    cd web_client and run npm start
    )
)

if !cpp_ready!==0 (
    echo To build C++ components:
    echo   - Run: build_all.bat
    echo.
)
if !web_ready!==0 (
    echo To setup Web Client:
    echo   - cd web_client
    echo   - npm install
    echo.
)

echo ====================================================
echo.
echo Would you like to start the system now?
set /p start_now="Start now? (Y/N): "
if /i "!start_now!"=="Y" (
    start_system.bat
) else (
    echo.
    echo Goodbye! Run start_system.bat when ready.
)

echo.
pause
