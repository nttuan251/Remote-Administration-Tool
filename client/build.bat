@echo off
echo ========================================
echo Building RAT Client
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
    pause
    exit /b 1
)

echo [OK] Compiler found
echo.
echo Compiling client...
echo.

g++ -std=c++11 -Wall -O2 -c main.cpp -o main.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c client.cpp -o client.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c ui_helper.cpp -o ui_helper.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c feature_handler.cpp -o feature_handler.o
if errorlevel 1 goto ERROR

echo.
echo Linking...
g++ main.o client.o ui_helper.o feature_handler.o -o client.exe -lws2_32
if errorlevel 1 goto ERROR

echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo client.exe has been created.
echo You can run it with: client.exe
echo.
pause
exit /b 0

:ERROR
echo.
echo ========================================
echo Build failed!
echo ========================================
echo.
echo Please check the error messages above.
echo.
pause
exit /b 1
