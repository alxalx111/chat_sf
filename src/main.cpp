#include <windows.h>
#include <iostream>
#include <string>
#include <locale>
#include <memory>
#include "../include/core/User.h"
#include "../include/core/UserManager.h"
#include "../include/utils/utils.h"
#include "../include/core/FileChatManager.h"
#include "../include/core/Config.h"
#include "../include/gui/UIManager.h"
#include "../include/core/AuthManager.h"
#include "../include/core/ChatService.h"

using namespace std;


#ifdef DATA_PATH
const std::string dataPath = DATA_PATH;
#else
const std::string dataPath = "data";
#endif

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");
    
    std::string configFile = dataPath + "/configs/chat.cfg";
    if (argc > 1)
    {
        configFile = argv[1];
    }

    Config config(dataPath);
    if (!config.loadFromFile(configFile))
    {
        UIManager::showErrorMessage("Failed to load configuration file: " + configFile);
        return 1;
    }

    string storageType = config.getStorageType();
    string connectionString = config.getConnectionString();
    string chatServerType = config.getChatServerType();
    string chatServerConnectionString = config.getChatServerConnectionString();

    UIManager::showConfigInfo(storageType, connectionString);
    UIManager::showChatServerInfo(chatServerType, chatServerConnectionString);

    if (argc > 1 && (string(argv[1]) == "-h" || string(argv[1]) == "--help"))
    {
        UIManager::showUsage(argv[0]);
        return 0;
    }

    UserManager userManager;
    shared_ptr<User> loggedInUser = nullptr;

    if (!userManager.initializeStorage(storageType, connectionString))
    {
        UIManager::showErrorMessage("Failed to initialize user storage!");
        return 1;
    }

    AuthManager authManager(userManager);

    int mainChoice;
    bool running = true;

    while (running)
    {
        UIManager::showMainMenu();
        mainChoice = UIManager::getSafeIntInput("");

        switch (mainChoice)
        {
        case 1:
        {
            if (authManager.loginUser(loggedInUser))
            {
                ChatService chatService(loggedInUser, userManager, chatServerType, chatServerConnectionString);
                chatService.start();
                loggedInUser = nullptr;
            }
            break;
        }
        case 2:
        {
            if (authManager.registerNewUser())
            {
                UIManager::showInfoMessage("\nYou can now log in to the system.");
            }
            break;
        }
        case 3:
        {
            UIManager::showInfoMessage("Goodbye!");
            running = false;
            break;
        }
        default:
        {
            UIManager::showErrorMessage("Invalid choice! Please select 1, 2 or 3.");
            break;
        }
        }
    }

    return 0;
}