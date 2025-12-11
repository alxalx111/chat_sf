#include "../../include/utils/utils.h"
#include <cctype>

std::string simpleHash(const std::string& password) {
    return std::to_string(std::hash<std::string>{}(password));
}

bool isValidUsername(const std::string& username) {
    // Имя пользователя должно быть от 3 до 20 символов
    // и содержать только буквы, цифры и подчеркивания
    if (username.length() < 3 || username.length() > 20) {
        return false;
    }

    for (char c : username) {
        if (!std::isalnum(c) && c != '_') {
            return false;
        }
    }

    return true;
}

bool isValidPassword(const std::string& password) {
    // Пароль должен быть не менее 6 символов
    return password.length() >= 6;
}