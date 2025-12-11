#pragma once
#include "User.h"
#include "UserStorage.h"
#include <memory>
#include <vector>
#include <string>

class UserManager {
private:
    std::vector<std::shared_ptr<User>> users;
    int nextId;
    std::unique_ptr<UserStorage> storage;

public:
    UserManager();

    // Основные методы управления пользователями
    bool addUser(const std::string& username, const std::string& fullName,
        const std::string& passwordHash, const std::string& role = "user");
    std::shared_ptr<User> getUserById(int id) const;
    std::shared_ptr<User> getUserByUsername(const std::string& username) const;
    std::vector<std::shared_ptr<User>> getUsersByFullName(const std::string& fullName) const;
    bool deleteUser(int id);
    std::vector<std::shared_ptr<User>> getAllUsers() const;
    std::vector<std::shared_ptr<User>> getUsersByRole(const std::string& role) const;
    std::shared_ptr<User> authenticate(const std::string& username,
        const std::string& passwordHash);
    size_t getUserCount() const;
    bool updateUser(int id, const std::string& newUsername,
        const std::string& newFullName, const std::string& newRole);
    bool updateFullName(int id, const std::string& newFullName);

    // Методы для работы с хранилищем (с использованием шаблонов)
    bool initializeStorage(const std::string& storageType, const std::string& connectionString);
    bool saveUsers();
    void setStorage(std::unique_ptr<UserStorage> newStorage);

    // Вспомогательные методы
    int getNextId() const { return nextId; }
    void setNextId(int id) { nextId = id; }
    std::string getStorageInfo() const;
};