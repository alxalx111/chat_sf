@echo off
echo ========================================
echo Starting UDP Chat Server
echo ========================================
echo.

if not exist "udp_server.exe" (
    echo ERROR: udp_server.exe not found!
    echo Please run build_udp_server.bat first
    pause
    exit /b 1
)

echo Server is running on port 7777
echo Press Ctrl+C to stop the server
echo.
echo ========================================

udp_server.exe

pause