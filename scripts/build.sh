#!/bin/bash

# Переходим в корневую папку проекта
cd "$(dirname "$0")/.."

echo "=== Building Chat Application ==="

# Очистите старую сборку
echo "Cleaning old build..."
rm -rf build

# Создаем новую папку сборки
echo "Creating build directory..."
mkdir build
cd build

# Конфигурируем (для Linux)
echo "Configuring with CMake..."
cmake ..

# Собираем
echo "Building project..."
cmake --build .

# Возвращаемся в исходную директорию
cd ..

echo "Build completed successfully!"