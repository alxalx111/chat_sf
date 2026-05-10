@echo off
echo ========================================
echo Building UDP Chat Server
echo ========================================

if not exist "udp_chat_server.cpp" (
    echo ERROR: udp_chat_server.cpp not found!
    echo Make sure this batch file is in the 'server' folder
    pause
    exit /b 1
)

echo Compiling udp_chat_server.cpp...
g++ udp_chat_server.cpp -o udp_server.exe -lws2_32 -std=c++11

if %errorlevel% equ 0 (
    echo.
    echo ========================================
    echo Build successful!
    echo Executable: udp_server.exe
    echo ========================================
    echo.
    echo To run the server, type: udp_server.exe
) else (
    echo.
    echo ========================================
    echo Build FAILED!
    echo Check errors above
    echo ========================================
)

pause