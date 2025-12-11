#pragma once

#include <iostream>
#include <string>
#include <limits>
#include "../core/UserManager.h"

class UIManager {
public:
    // Безопасный ввод чисел
    static int getSafeIntInput(const std::string& prompt = "");

    // Отображение различных интерфейсов
    static void showWelcomeMessage(const std::string& fullName);
    static void showChatInterface();
    static void showMainMenu();
    static void showRegistrationHeader();
    static void showLoginHeader();
    static void showSectionHeader(const std::string& title);

    // Работа со списком пользователей
    static void displayUsersList(const UserManager& userManager, int currentUserId);

    // Вывод информации о конфигурации
    static void showConfigInfo(const std::string& storageType,
        const std::string& connectionString);

    // Вывод информации о чат-сервере
    static void showChatServerInfo(const std::string& serverType, const std::string& connectionString);

    // Утилиты ввода
    static std::string getInputLine(const std::string& prompt);
    static bool getConfirmation(const std::string& prompt);

    // Вывод сообщений различного типа
    static void showErrorMessage(const std::string& message);
    static void showSuccessMessage(const std::string& message);
    static void showInfoMessage(const std::string& message);
    static void showWarningMessage(const std::string& message);

    // Справка по использованию
    static void showUsage(const std::string& programName);

private:
    static void clearInputBuffer();
};