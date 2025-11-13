@echo off
echo ========================================
echo Building RAT Server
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
echo Compiling server...
echo.

g++ -std=c++11 -Wall -O2 -c main.cpp -o main.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c server.cpp -o server.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c keylogger.cpp -o keylogger.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c process_manager.cpp -o process_manager.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c registry_manager.cpp -o registry_manager.o
if errorlevel 1 goto ERROR

g++ -std=c++11 -Wall -O2 -c screenshot.cpp -o screenshot.o
if errorlevel 1 goto ERROR

echo.
echo Linking...
g++ main.o server.o keylogger.o process_manager.o registry_manager.o screenshot.o -o server.exe -lws2_32 -lgdi32
if errorlevel 1 goto ERROR

echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo server.exe has been created.
echo You can run it with: server.exe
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
