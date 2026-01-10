#include "../../include/utils/utils.h"
#include <cctype>
#include <unordered_set>
#include <algorithm>
#include <string>

std::string simpleHash(const std::string& password) {
    return std::to_string(std::hash<std::string>{}(password));
}

bool isValidUsername(const std::string& username) {
    // Имя пользователя должно быть от 3 до 20 символов
    if (username.length() < 3 || username.length() > 20) {
        return false;
    }

    // Создаем множество допустимых символов
    static const std::unordered_set<char> allowedChars = []() {
        std::unordered_set<char> chars;

        // Добавляем буквы
        for (char c = 'a'; c <= 'z'; ++c) chars.insert(c);
        for (char c = 'A'; c <= 'Z'; ++c) chars.insert(c);

        // Добавляем цифры
        for (char c = '0'; c <= '9'; ++c) chars.insert(c);

        // Добавляем специальные символы
        chars.insert('_');

        return chars;
        }();

    // Используем containsOnlyCharsFrom для проверки
    return containsOnlyCharsFrom(username, allowedChars);
}

bool isValidPassword(const std::string& password, bool requireStrong) {
    // Базовое требование: минимум 6 символов
    // Если требуется сложный пароль - минимум 8 символов
    int minLength = requireStrong ? 8 : 6;
    return password.length() >= minLength;
}

bool isStrongPassword(const std::string& password) {
    if (password.length() < 8) return false;

    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;

    for (char c : password) {
        if (std::isupper(static_cast<unsigned char>(c))) hasUpper = true;
        else if (std::islower(static_cast<unsigned char>(c))) hasLower = true;
        else if (std::isdigit(static_cast<unsigned char>(c))) hasDigit = true;
        else hasSpecial = true;
    }

    // Требуем как минимум 3 из 4 типов символов
    std::vector<bool> checks = { hasUpper, hasLower, hasDigit, hasSpecial };
    int trueCount = std::count(checks.begin(), checks.end(), true);

    return trueCount >= 3;
}

std::string getPasswordRequirements() {
    return "- Минимум 8 символов\n"
        "- Должен содержать символы 3 из 4 категорий:\n"
        "  • Заглавные буквы (A-Z)\n"
        "  • Строчные буквы (a-z)\n"
        "  • Цифры (0-9)\n"
        "  • Специальные символы (!@#$%^&* и т.д.)";
}

template<typename Container>
bool containsOnlyCharsFrom(const std::string& str, const Container& allowedChars) {
    return std::all_of(str.begin(), str.end(), [&allowedChars](char c) {
        return std::find(allowedChars.begin(), allowedChars.end(), c) != allowedChars.end();
        });
}

// Явная инстанциация для часто используемых контейнеров
template bool containsOnlyCharsFrom<std::vector<char>>(const std::string&, const std::vector<char>&);
template bool containsOnlyCharsFrom<std::unordered_set<char>>(const std::string&, const std::unordered_set<char>&);