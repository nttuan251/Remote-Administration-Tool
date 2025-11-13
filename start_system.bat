@echo off
setlocal enabledelayedexpansion
title RAT Complete System Starter
color 0A

echo ========================================
echo RAT Complete System Starter
echo ========================================
echo.
echo This script will help you start:
echo 1. RAT Server (C++)
echo 2. Web Controller (Node.js)
echo.
echo ========================================
echo.

:MENU
echo Choose an option:
echo.
echo [1] Start Web Controller only
echo [2] Start RAT Server only  
echo [3] Start BOTH (Web Controller + RAT Server)
echo [4] Setup Web Client (first time only)
echo [5] Build Server and Client (C++)
echo [6] Exit
echo.
set /p choice="Enter your choice (1-6): "

if "%choice%"=="1" goto WEB_ONLY
if "%choice%"=="2" goto SERVER_ONLY
if "%choice%"=="3" goto BOTH
if "%choice%"=="4" goto SETUP
if "%choice%"=="5" goto BUILD
if "%choice%"=="6" goto END
echo Invalid choice. Please try again.
echo.
goto MENU

:SETUP
echo.
echo ========================================
echo Setting up Web Client...
echo ========================================
cd web_client
call setup.bat
cd ..
echo.
echo Setup completed!
echo.
pause
goto MENU

:WEB_ONLY
echo.
echo ========================================
echo Starting Web Controller...
echo ========================================
echo.
echo Web Interface will be available at:
echo - Local: http://localhost:8080
echo - Network: http://YOUR-IP:8080
echo.
start "RAT Web Controller" cmd /k "cd web_client && npm start"
echo.
echo Web Controller started in new window!
echo.
pause
goto END

:SERVER_ONLY
echo.
echo ========================================
echo Starting RAT Server...
echo ========================================
echo.
if not exist "server\server.exe" (
    echo WARNING: server.exe not found!
    echo.
    set /p "build_choice=Do you want to build it now? (Y/N): "
    if /i "!build_choice!"=="Y" (
        call build_all.bat
        if errorlevel 1 (
            echo Build failed!
            pause
            goto MENU
        )
    ) else (
        echo.
        echo Please build the server first:
        echo   1. Choose option 5 to build
        echo   2. Or run: build_all.bat
        echo   2. Or run: build_all.bat
        echo.
        pause
        goto MENU
    )
)
start "RAT Server" cmd /k "cd server && server.exe"
echo.
echo RAT Server started in new window!
echo Server is listening on port 5656
echo.
pause
goto END

:BOTH
echo.
echo ========================================
echo Starting Complete RAT System...
echo ========================================
echo.

REM Check if server.exe exists
if not exist "server\server.exe" (
    echo WARNING: server.exe not found!
    echo.
    set /p "build_choice=Do you want to build it now? (Y/N): "
    if /i "!build_choice!"=="Y" (
        call build_all.bat
        if errorlevel 1 (
            echo Build failed!
            pause
            goto MENU
        )
    ) else (
        echo.
        echo Please build the server first ^(option 5^).
        echo.
        pause
        goto MENU
    )
)

REM Check if web_client is setup
if not exist "web_client\node_modules" (
    echo WARNING: Web Client not setup!
    echo.
    set /p "setup_choice=Do you want to setup now? (Y/N): "
    if /i "!setup_choice!"=="Y" (
        cd web_client
        call setup.bat
        cd ..
    ) else (
        echo.
        echo Please run option 4 first to setup Web Client.
        echo.
        pause
        goto MENU
    )
)

echo Starting RAT Server...
start "RAT Server" cmd /k "cd server && server.exe"
timeout /t 2 /nobreak >nul

echo Starting Web Controller...
start "RAT Web Controller" cmd /k "cd web_client && npm start"
timeout /t 2 /nobreak >nul

echo.
echo ========================================
echo Both components started!
echo ========================================
echo.
echo RAT Server: Listening on port 5656
echo Web Controller: http://localhost:8080
echo.
echo NEXT STEPS:
echo 1. Open your browser
echo 2. Go to: http://localhost:8080
echo 3. Enter server IP (127.0.0.1 if same machine)
echo 4. Click "Kết nối"
echo 5. Start controlling!
echo.
echo ========================================
pause
goto END

:BUILD
echo.
echo ========================================
echo Building Server and Client...
echo ========================================
call build_all.bat
if errorlevel 1 (
    echo.
    echo Build failed! Please check the errors above.
    pause
    goto MENU
)
echo.
echo Build completed successfully!
pause
goto MENU

:END
echo.
echo Goodbye!
timeout /t 2 /nobreak >nul
exit
