@echo off
cd /d "%~dp0.."

echo === Starting Chat Application ===

REM Проверяем существование собранного приложения
if not exist "build\bin\Debug\chat.exe" (
    echo ERROR: Application not found. Please run build.bat first.
    pause
    exit /b 1
)

REM Запускаем
echo Starting application...
build\bin\Debug\chat.exe

pause