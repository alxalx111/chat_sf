@echo off
cd /d "%~dp0.."

echo Cleaning previous VS solution...
rmdir /s /q vs_build 2>nul

echo Generating clean Visual Studio solution...
mkdir vs_build 2>nul
cd vs_build

:: Генерируем решение
cmake -G "Visual Studio 17 2022" -A x64 .. ^
  -DCMAKE_SUPPRESS_REGENERATION=ON ^
  -DCMAKE_VS_INCLUDE_INSTALL_TO_DEFAULT_BUILD:BOOL=OFF

if %errorlevel% equ 0 (
    echo.
    echo ✅ VS solution generated!
    echo 📂 Solution location: %CD%
    echo.
    
    :: Удаляем ALL_BUILD из .sln файла
    echo Removing ALL_BUILD from solution file...
    powershell -Command "(gc 'chat.sln') | ? { $_ -notmatch 'ALL_BUILD' } | Out-File -Encoding ASCII 'chat_temp.sln'"
    move /y chat_temp.sln chat.sln >nul
    
    :: Удаляем ALL_BUILD файлы
    del ALL_BUILD.* 2>nul
    del ZERO_CHECK.* 2>nul
    
    :: Удаляем ненужные папки .dir
    rmdir /s /q ALL_BUILD.dir 2>nul
    rmdir /s /q ZERO_CHECK.dir 2>nul
    
    :: Проверяем что файл решения существует и чист
    if exist "chat.sln" (
        echo ✅ Clean solution file created
        echo 🚀 Opening solution...
        start chat.sln
    ) else (
        echo ❌ Solution file not found!
    )
) else (
    echo.
    echo ❌ CMake generation failed!
)

pause