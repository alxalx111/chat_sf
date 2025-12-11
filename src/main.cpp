#include <iostream>
#include <string>
#include <locale>
#include <memory>
#include "../include/core/User.h"
#include "../include/core/UserManager.h"
#include "../include/utils/utils.h"
#include "../include/core/chat.h"
#include "../include/core/Config.h"
#include "../include/gui/UIManager.h"
#include "../include/core/AuthManager.h"
#include "../include/core/ChatService.h"

using namespace std;

// Используем макрос определенный в CMake
#ifdef DATA_PATH
const std::string dataPath = DATA_PATH;
#else
const std::string dataPath = "data";  // default
#endif

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "");

    // Загрузка конфигурации
    std::string configFile = dataPath + "/configs/chat.cfg";
    std::cout << "Config path: " << configFile << std::endl;
    if (argc > 1) {
        configFile = argv[1];
    }

    // Создаем конфиг с передачей dataPath
    Config config(dataPath);
    if (!config.loadFromFile(configFile)) {
        UIManager::showErrorMessage("загрузки конфигурационного файла: " + configFile);
        return 1;
    }

    // Получаем параметры из конфигурации (уже с добавленным dataPath где нужно)
    string storageType = config.getStorageType();
    string connectionString = config.getConnectionString(); // Уже содержит dataPath для file
    string chatServerType = config.getChatServerType();
    string chatServerConnectionString = config.getChatServerConnectionString(); // Уже содержит dataPath для file

    // Отображаем информацию о конфигурации
    UIManager::showConfigInfo(storageType, connectionString);
    UIManager::showChatServerInfo(chatServerType, chatServerConnectionString);

    // Показываем справку если запрошено
    if (argc > 1 && (string(argv[1]) == "-h" || string(argv[1]) == "--help")) {
        UIManager::showUsage(argv[0]);
        return 0;
    }

    UserManager userManager;
    shared_ptr<User> loggedInUser = nullptr;

    // Инициализируем хранилище пользователей
    if (!userManager.initializeStorage(storageType, connectionString)) {
        UIManager::showErrorMessage("инициализации хранилища пользователей!");
        return 1;
    }

    // Создаем менеджер аутентификации
    AuthManager authManager(userManager);

    int mainChoice;
    bool running = true;

    while (running) {
        UIManager::showMainMenu();
        mainChoice = UIManager::getSafeIntInput("");

        switch (mainChoice) {
        case 1: {
            // Вход в систему
            if (authManager.loginUser(loggedInUser)) {
                ChatService chatService(loggedInUser, userManager, chatServerType, chatServerConnectionString);
                chatService.start();
                loggedInUser = nullptr;
            }
            break;
        }
        case 2: {
            // Регистрация
            if (authManager.registerNewUser()) {
                UIManager::showInfoMessage("\nТеперь вы можете войти в систему.");
            }
            break;
        }
        case 3: {
            // Выход из программы
            UIManager::showInfoMessage("До свидания!");
            running = false;
            break;
        }
        default: {
            UIManager::showErrorMessage("Неверный выбор! Пожалуйста, выберите 1, 2 или 3.");
            break;
        }
        }
    }

    return 0;
}