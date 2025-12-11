#include "../../include/core/FileUserStorage.h"
#include <iostream>

FileUserStorage::FileUserStorage(const std::string& filename) : filename(filename) {}

bool FileUserStorage::loadUsers(std::vector<std::shared_ptr<User>>& users, int& nextId) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Файл '" << filename << "' не найден. Будет создан новый." << std::endl;
        return false;
    }

    users.clear();

    // Читаем nextId
    std::string line;
    if (!std::getline(file, line)) {
        std::cout << "Ошибка: файл пустой или поврежден" << std::endl;
        file.close();
        return false;
    }

    try {
        nextId = std::stoi(line);
    }
    catch (const std::exception& e) {
        std::cout << "Ошибка чтения nextId: " << e.what() << std::endl;
        file.close();
        return false;
    }

    // Читаем пользователей
    int userCount = 0;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        auto user = std::make_shared<User>();
        if (user->deserialize(line)) {
            users.push_back(user);
            userCount++;
        }
        else {
            std::cout << "Ошибка десериализации пользователя: " << line << std::endl;
        }
    }

    file.close();
    std::cout << "Загружено пользователей из файла: " << userCount << std::endl;
    return true;
}

bool FileUserStorage::saveUsers(const std::vector<std::shared_ptr<User>>& users, int nextId) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "ОШИБКА: Не удалось открыть файл '" << filename << "' для записи" << std::endl;
        return false;
    }

    // Сохраняем nextId первой строкой
    file << nextId << std::endl;

    // Сохраняем каждого пользователя
    for (const auto& user : users) {
        file << user->serialize() << std::endl;
    }

    file.close();

    if (file.fail()) {
        std::cout << "Ошибка при сохранении файла '" << filename << "'" << std::endl;
        return false;
    }

    std::cout << "Сохранено пользователей в файл: " << users.size() << std::endl;
    return true;
}

std::string FileUserStorage::getStorageInfo() const {
    return "File storage: " + filename;
}