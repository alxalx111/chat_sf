#pragma once
#include <string>
#include <vector>
#include <iostream>

class User {
private:
    int id;
    std::string username;
    std::string fullName;
    std::string passwordHash;
    std::string role;
    bool isActive;

public:
    User(int userId, const std::string& uname, const std::string& fname,
        const std::string& pwdHash, const std::string& userRole = "user");
    User();

    // Геттеры
    int getId() const;
    std::string getUsername() const;
    std::string getFullName() const;
    std::string getRole() const;
    bool getIsActive() const;

    // Сеттеры
    void setUsername(const std::string& uname);
    void setFullName(const std::string& fname);
    void setRole(const std::string& userRole);
    void setIsActive(bool active);

    // Методы для работы с паролем
    void setPasswordHash(const std::string& pwdHash);
    bool verifyPassword(const std::string& pwdHash) const;

    // Вспомогательные методы для проверки ролей
    bool isAdmin() const;
    bool isRegularUser() const;

    // Методы для сериализации
    std::string serialize() const;
    bool deserialize(const std::string& data);

    // Методы для отображения информации
    void displayInfo() const;
    void displayShortInfo() const;

    virtual ~User() = default;
};