@echo off
echo ========================================
echo Firewall Configuration for RAT System
echo ========================================
echo.
echo This script will add firewall rules to allow:
echo - Port 8080 (Web Controller)
echo - Port 5656 (RAT Server)
echo.
echo You need Administrator privileges to run this.
echo.
pause

echo.
echo Adding firewall rule for Web Controller (Port 8080)...
netsh advfirewall firewall add rule name="RAT Web Controller" dir=in action=allow protocol=TCP localport=8080

if %errorlevel%==0 (
    echo [OK] Web Controller port opened
) else (
    echo [ERROR] Failed to open Web Controller port
    echo Please run this script as Administrator
)

echo.
echo Adding firewall rule for RAT Server (Port 5656)...
netsh advfirewall firewall add rule name="RAT Server" dir=in action=allow protocol=TCP localport=5656

if %errorlevel%==0 (
    echo [OK] RAT Server port opened
) else (
    echo [ERROR] Failed to open RAT Server port
    echo Please run this script as Administrator
)

echo.
echo ========================================
echo Configuration completed!
echo ========================================
echo.
echo You can now access the Web Controller from other devices.
echo.
pause
