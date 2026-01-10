#include "../../include/core/AuthManager.h"
#include "../../include/gui/UIManager.h"
#include <algorithm>
#include <unordered_set>
#include <vector>

AuthManager::AuthManager(UserManager& userManager)
    : userManager_(userManager) {
}


bool AuthManager::registerNewUser() {
    UIManager::showRegistrationHeader();

    std::string username = getValidUsername();
    std::string fullName = getValidFullName();

    // Используем проверку сложности пароля при регистрации
    std::string password = getValidPassword(true); // true - требовать сложный пароль

    if (!confirmPassword(password)) {
        UIManager::showErrorMessage("Регистрация отменена: пароли не совпадают!");
        return false;
    }

    // Регистрируем нового пользователя
    if (userManager_.addUser(username, fullName, simpleHash(password))) {
        UIManager::showSuccessMessage("Пользователь успешно зарегистрирован!");

        // Сохраняем всех пользователей через UserManager
        if (userManager_.saveUsers()) {
            UIManager::showSuccessMessage("Данные сохранены");
        }
        else {
            UIManager::showErrorMessage("сохранения данных!");
        }
        return true;
    }
    else {
        UIManager::showErrorMessage("регистрации пользователя!");
        return false;
    }
}

bool AuthManager::loginUser(std::shared_ptr<User>& loggedInUser) {
    UIManager::showLoginHeader();

    std::string username = UIManager::getInputLine("Введите имя пользователя: ");
    std::string password = UIManager::getInputLine("Введите пароль: ");

    std::vector<std::string> fields = { username, password };
    if (std::any_of(fields.begin(), fields.end(),
        [](const std::string& s) { return s.empty(); })) {
        UIManager::showErrorMessage("Все поля должны быть заполнены!");
        return false;
    }

    // Пытаемся аутентифицировать пользователя
    loggedInUser = userManager_.authenticate(username, simpleHash(password));

    if (loggedInUser) {
        UIManager::showSuccessMessage("Авторизация успешна!");
        return true;
    }
    else {
        UIManager::showErrorMessage("Неверное имя пользователя или пароль!");
        return false;
    }
}

std::string AuthManager::getValidUsername() {
    while (true) {
        std::string username = UIManager::getInputLine("Введите имя пользователя (3-20 символов, только буквы/цифры/_): ");

        if (!isValidUsername(username)) {
            UIManager::showErrorMessage("Неверный формат имени пользователя!");
            std::cout << " - Должно быть от 3 до 20 символов\n";
            std::cout << " - Только буквы, цифры и символ _\n";
            continue;
        }

        if (userManager_.getUserByUsername(username)) {
            UIManager::showErrorMessage("Имя пользователя уже занято!");
        }
        else {
            return username;
        }
    }
}

std::string AuthManager::getValidFullName() {
    while (true) {
        std::string fullName = UIManager::getInputLine("Введите полное имя (не может быть пустым): ");

        // Используем алгоритм STL для проверки пустоты
        if (std::all_of(fullName.begin(), fullName.end(), [](char c) {
            return std::isspace(static_cast<unsigned char>(c));
            }) || fullName.empty()) {
            UIManager::showErrorMessage("Полное имя не может быть пустым!");
        }
        else {
            return fullName;
        }
    }
}


std::string AuthManager::getValidPassword(bool requireStrongPassword) {
    while (true) {
        std::string password = UIManager::getInputLine(
            requireStrongPassword ?
            "Введите пароль (минимум 8 символов): " :
            "Введите пароль (минимум 6 символов): "
        );

        if (!isValidPassword(password, requireStrongPassword)) {
            if (requireStrongPassword) {
                UIManager::showErrorMessage("Пароль слишком короткий! Минимум 8 символов.");
            }
            else {
                UIManager::showErrorMessage("Пароль слишком короткий! Минимум 6 символов.");
            }
        }
        else if (requireStrongPassword && !isStrongPassword(password)) {
            UIManager::showErrorMessage("Пароль слишком слабый! Требования:\n" +
                getPasswordRequirements());
        }
        else {
            return password;
        }
    }
}


bool AuthManager::confirmPassword(const std::string& password) {
    std::string passwordConfirm = UIManager::getInputLine("Подтвердите пароль: ");
    return password == passwordConfirm;
}