#include "../../include/core/DatabaseUserStorage.h"
#include <iostream>

DatabaseUserStorage::DatabaseUserStorage(const std::string& connectionString)
    : connectionString(connectionString) {
}

bool DatabaseUserStorage::loadUsers(std::vector<std::shared_ptr<User>>& users, int& nextId) {
    // TODO: Реализовать загрузку из БД
    std::cout << "Загрузка пользователей из БД: " << connectionString << std::endl;

    // Временная реализация для демонстрации
    users.clear();
    nextId = 1;

    // Загружаем тестовых пользователей (в реальности - из БД)
    auto admin = std::make_shared<User>(1, "admin", "Администратор",
        "d033e22ae348aeb5660fc2140aec35850c4da997", "admin");
    users.push_back(admin);

    std::cout << "Загружено пользователей из БД: " << users.size() << " (демо)" << std::endl;
    return true;
}

bool DatabaseUserStorage::saveUsers(const std::vector<std::shared_ptr<User>>& users, int nextId) {
    // TODO: Реализовать сохранение в БД
    std::cout << "Сохранение пользователей в БД: " << connectionString << std::endl;
    std::cout << "Сохранено пользователей: " << users.size() << " (демо)" << std::endl;
    std::cout << "Следующий ID: " << nextId << " (демо)" << std::endl; // Используем параметр

    return true;
}

std::string DatabaseUserStorage::getStorageInfo() const {
    return "Database storage: " + connectionString;
}