#!/bin/bash

# Переходим в корневую папку проекта
cd "$(dirname "$0")/.."

echo "=== Starting Chat Application ==="

# Проверяем существование собранного приложения
if [ ! -f "build/chat" ]; then
    echo "ERROR: Application not found. Please run build.sh first."
    exit 1
fi

# Запускаем
echo "Starting application..."
./build/chat