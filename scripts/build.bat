@echo off
cd /d "%~dp0.."

echo === Building Chat Application ===

REM Очистите старую сборку
echo Cleaning old build...
if exist build (
    rmdir /s /q build
    if errorlevel 1 (
        echo ERROR: Failed to remove build directory
        pause
        exit /b 1
    )
)

REM Создаем новую папку сборки
echo Creating build directory...
mkdir build
if errorlevel 1 (
    echo ERROR: Failed to create build directory
    pause
    exit /b 1
)

cd build

REM Конфигурируем (для Windows)
echo Configuring with CMake...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo ERROR: CMake configuration failed
    pause
    exit /b 1
)

REM Собираем
echo Building project...
cmake --build . --config Debug
if errorlevel 1 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo Build completed successfully!
cd ..
pause