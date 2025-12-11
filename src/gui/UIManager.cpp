#include "../../include/gui/UIManager.h"

int UIManager::getSafeIntInput(const std::string& prompt) {
    if (!prompt.empty()) {
        std::cout << prompt;
    }

    int value;
    while (true) {
        if (std::cin >> value) {
            break;
        }
        else {
            std::cin.clear();
            clearInputBuffer();
            std::cout << "Ошибка: пожалуйста, введите число: ";
        }
    }
    clearInputBuffer();
    return value;
}

void UIManager::showWelcomeMessage(const std::string& fullName) {
    std::cout << "\n========================================\n";
    std::cout << "   " << fullName << "! Добро пожаловать в чат!\n";
    std::cout << "========================================\n\n";
}

void UIManager::showChatInterface() {
    std::cout << "\n=== ЧАТ-ИНТЕРФЕЙС ===\n";
    std::cout << "1. Отправить сообщение пользователю\n";
    std::cout << "2. Отправить сообщение всем пользователям\n"; // Новый пункт
    std::cout << "3. Прочитать непрочитанные сообщения\n";
    std::cout << "4. История переписки с пользователем\n";
    std::cout << "5. Список пользователей\n";
    std::cout << "6. Выйти\n";
    std::cout << "Выберите действие: ";
}

void UIManager::showMainMenu() {
    std::cout << "\n=== ГЛАВНОЕ МЕНЮ ЧАТА ===\n";
    std::cout << "1. Войти в систему\n";
    std::cout << "2. Зарегистрироваться\n";
    std::cout << "3. Выйти из программы\n";
    std::cout << "Выберите действие: ";
}

void UIManager::showRegistrationHeader() {
    std::cout << "\n=== РЕГИСТРАЦИЯ НОВОГО ПОЛЬЗОВАТЕЛЯ ===\n";
}

void UIManager::showLoginHeader() {
    std::cout << "\n=== АВТОРИЗАЦИЯ ===\n";
}

void UIManager::showSectionHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

void UIManager::displayUsersList(const UserManager& userManager, int currentUserId) {
    auto allUsers = userManager.getAllUsers();

    showSectionHeader("СПИСОК ПОЛЬЗОВАТЕЛЕЙ");
    for (const auto& user : allUsers) {
        if (user->getId() != currentUserId) {
            std::cout << "ID: " << user->getId() << " | " << user->getUsername();
            std::cout << " (" << user->getFullName() << ")";
            if (user->isAdmin()) {
                std::cout << " [ADMIN]";
            }
            std::cout << "\n";
        }
    }
}

void UIManager::showConfigInfo(const std::string& storageType,
    const std::string& connectionString) {
    std::cout << "=== КОНФИГУРАЦИЯ ХРАНИЛИЩА ===\n";
    std::cout << "Тип хранилища: " << storageType << "\n";
    std::cout << "Строка подключения: " << connectionString << "\n";
    std::cout << "========================================\n\n";
}

void UIManager::showChatServerInfo(const std::string& serverType, const std::string& connectionString) {
    std::cout << "=== КОНФИГУРАЦИЯ ЧАТ-СЕРВЕРА ===\n";
    std::cout << "Тип сервера: " << serverType << "\n";
    std::cout << "Строка подключения: " << connectionString << "\n";

    if (serverType == "file") {
        std::cout << "Описание: Локальное файловое хранилище сообщений\n";
    }
    else if (serverType == "network") {
        std::cout << "Описание: Сетевой чат-сервер\n";
    }

    std::cout << "========================================\n\n";
}

std::string UIManager::getInputLine(const std::string& prompt) {
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    return input;
}

bool UIManager::getConfirmation(const std::string& prompt) {
    std::string answer;
    std::cout << prompt;
    std::getline(std::cin, answer);
    return (answer == "y" || answer == "Y");
}

void UIManager::showErrorMessage(const std::string& message) {
    std::cout << "Ошибка: " << message << "\n";
}

void UIManager::showSuccessMessage(const std::string& message) {
    std::cout << message << "\n";
}

void UIManager::showInfoMessage(const std::string& message) {
    std::cout << message << "\n";
}

void UIManager::showWarningMessage(const std::string& message) {
    std::cout << "Предупреждение: " << message << "\n";
}

void UIManager::showUsage(const std::string& programName) {
    std::cout << "Использование: " << programName << " [конфигурационный_файл]\n";
    std::cout << "  конфигурационный_файл - необязательный параметр, файл конфигурации\n";
    std::cout << "                         по умолчанию: chat.cfg\n";
    std::cout << "\nПараметры конфигурационного файла:\n";
    std::cout << "  storage_type              - тип хранилища: file или db\n";
    std::cout << "  connection_string         - строка подключения\n";
    std::cout << "                              для file: путь к файлу users.dat\n";
    std::cout << "                              для db: postgresql://user:password@host:port/database\n";
    std::cout << "  chat_server_type          - тип чат-сервера: file или network\n";
    std::cout << "  chat_server_connection_string - строка подключения чат-сервера\n";
    std::cout << "                              для file: путь к директории сообщений\n";
    std::cout << "                              для network: ip:port (например, 192.168.1.100:8080)\n";
}

void UIManager::clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}