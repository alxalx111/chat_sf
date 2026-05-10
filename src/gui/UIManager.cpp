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
            std::cout << "Error: please enter a number: ";
        }
    }
    clearInputBuffer();
    return value;
}

void UIManager::showWelcomeMessage(const std::string& fullName) {
    std::cout << "\n========================================\n";
    std::cout << "   Welcome to the chat, " << fullName << "!\n";
    std::cout << "========================================\n\n";
}

void UIManager::showChatInterface() {
    std::cout << "\n=== CHAT INTERFACE ===\n";
    std::cout << "1. Send message to user\n";
    std::cout << "2. Send message to all users\n";
    std::cout << "3. Read unread messages\n";
    std::cout << "4. Conversation history with user\n";
    std::cout << "5. User list\n";
    std::cout << "6. Exit\n";
    std::cout << "Select action: ";
}

void UIManager::showMainMenu() {
    std::cout << "\n=== MAIN MENU ===\n";
    std::cout << "1. Log in\n";
    std::cout << "2. Register\n";
    std::cout << "3. Exit program\n";
    std::cout << "Select action: ";
}

void UIManager::showRegistrationHeader() {
    std::cout << "\n=== NEW USER REGISTRATION ===\n";
}

void UIManager::showLoginHeader() {
    std::cout << "\n=== AUTHORIZATION ===\n";
}

void UIManager::showSectionHeader(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

void UIManager::displayUsersList(const UserManager& userManager, int currentUserId) {
    auto allUsers = userManager.getAllUsers();

    showSectionHeader("USER LIST");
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
    std::cout << "=== STORAGE CONFIGURATION ===\n";
    std::cout << "Storage type: " << storageType << "\n";
    std::cout << "Connection string: " << connectionString << "\n";
    std::cout << "========================================\n\n";
}

void UIManager::showChatServerInfo(const std::string& serverType, const std::string& connectionString) {
    std::cout << "=== CHAT SERVER CONFIGURATION ===\n";
    std::cout << "Server type: " << serverType << "\n";
    std::cout << "Connection string: " << connectionString << "\n";

    if (serverType == "file") {
        std::cout << "Description: Local file message storage\n";
    }
    else if (serverType == "network") {
        std::cout << "Description: Network chat server\n";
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
    std::cout << "Error: " << message << "\n";
}

void UIManager::showSuccessMessage(const std::string& message) {
    std::cout << message << "\n";
}

void UIManager::showInfoMessage(const std::string& message) {
    std::cout << message << "\n";
}

void UIManager::showWarningMessage(const std::string& message) {
    std::cout << "Warning: " << message << "\n";
}

void UIManager::showUsage(const std::string& programName) {
    std::cout << "Usage: " << programName << " [config_file]\n";
    std::cout << "  config_file - optional parameter, configuration file\n";
    std::cout << "                default: chat.cfg\n";
    std::cout << "\nConfiguration file parameters:\n";
    std::cout << "  storage_type              - storage type: file or db\n";
    std::cout << "  connection_string         - connection string\n";
    std::cout << "                              for file: path to users.dat\n";
    std::cout << "                              for db: postgresql://user:password@host:port/database\n";
    std::cout << "  chat_server_type          - chat server type: file or network\n";
    std::cout << "  chat_server_connection_string - chat server connection string\n";
    std::cout << "                              for file: path to messages directory\n";
    std::cout << "                              for network: ip:port (e.g., 192.168.1.100:8080)\n";
}

void UIManager::clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}