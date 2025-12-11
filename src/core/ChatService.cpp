#include "../../include/core/ChatService.h"

ChatService::ChatService(std::shared_ptr<User> user, UserManager& userManager,
    const std::string& serverType, const std::string& connectionString)
    : user(user), userManager(userManager), inChat(false) {

    chatManager = ChatServerFactory::createChatServer(serverType, connectionString);
}

void ChatService::start() {
    inChat = true;
    UIManager::showWelcomeMessage(user->getFullName());

    while (inChat) {
        UIManager::showChatInterface();
        int choice = UIManager::getSafeIntInput("");

        switch (choice) {
        case 1:
            sendMessageToUser();
            break;
        case 2:
            sendMessageToAllUsers();
            break;
        case 3:
            readUnreadMessages();
            break;
        case 4:
            showConversationHistory();
            break;
        case 5:
            UIManager::displayUsersList(userManager, user->getId());
            break;
        case 6:
            UIManager::showInfoMessage("Выход из чата...");
            inChat = false;
            break;
        default:
            UIManager::showErrorMessage("Неверный выбор! Выберите от 1 до 6.");
        }
    }
}

void ChatService::stop() {
    inChat = false;
}

void ChatService::sendMessageToUser() {
    UIManager::displayUsersList(userManager, user->getId());

    int toUserId = UIManager::getSafeIntInput("\nВведите ID пользователя, которому хотите отправить сообщение: ");

    auto toUser = userManager.getUserById(toUserId);
    if (!toUser || toUser->getId() == user->getId()) {
        UIManager::showErrorMessage("пользователь с таким ID не найден!");
        return;
    }

    std::string message = UIManager::getInputLine("Сообщение для " + toUser->getFullName() + ": ");

    if (message.empty()) {
        UIManager::showErrorMessage("сообщение не может быть пустым!");
        return;
    }

    if (chatManager->sendMessage(user->getId(), toUserId, message)) {
        UIManager::showSuccessMessage("Сообщение отправлено!");
    }
    else {
        UIManager::showErrorMessage("отправки сообщения!");
    }
}

void ChatService::sendMessageToAllUsers() {
    std::string message = UIManager::getInputLine("Сообщение для всех пользователей: ");

    if (message.empty()) {
        UIManager::showErrorMessage("сообщение не может быть пустым!");
        return;
    }

    // Получаем список всех ID пользователей
    auto allUsers = userManager.getAllUsers();
    std::vector<int> userIds;
    for (const auto& userPtr : allUsers) {
        if (userPtr->getId() != user->getId()) { // Исключаем текущего пользователя
            userIds.push_back(userPtr->getId());
        }
    }

    if (userIds.empty()) {
        UIManager::showInfoMessage("Нет других пользователей для отправки сообщения.");
        return;
    }

    if (chatManager->broadcastMessage(user->getId(), message, userIds)) {
        UIManager::showSuccessMessage("Сообщение отправлено всем пользователям!");
    }
    else {
        UIManager::showErrorMessage("отправки сообщения всем пользователям!");
    }
}

void ChatService::readUnreadMessages() {
    auto unreadMessages = chatManager->getUnreadMessages(user->getId());

    if (unreadMessages.empty()) {
        UIManager::showInfoMessage("Нет непрочитанных сообщений.");
        return;
    }

    UIManager::showSectionHeader("НЕПРОЧИТАННЫЕ СООБЩЕНИЯ");
    for (const auto& msg : unreadMessages) {
        auto fromUser = userManager.getUserById(msg.fromUserId);
        std::string fromName = fromUser ? fromUser->getFullName() : "Неизвестный";

        std::cout << "[" << msg.timestamp << "] От " << fromName << ": " << msg.content << "\n";

        // Помечаем как прочитанное
        chatManager->markAsRead(user->getId(), msg.id);

        // Предлагаем ответить
        if (UIManager::getConfirmation("Ответить? (y/n): ")) {
            std::string response = UIManager::getInputLine("Ваш ответ: ");

            if (!response.empty()) {
                chatManager->sendMessage(user->getId(), msg.fromUserId, response);
                UIManager::showSuccessMessage("Ответ отправлен!");
            }
        }
        std::cout << "---\n";
    }
}

void ChatService::showConversationHistory() {
    UIManager::displayUsersList(userManager, user->getId());

    int otherUserId = UIManager::getSafeIntInput("\nВведите ID пользователя для просмотра истории: ");

    auto otherUser = userManager.getUserById(otherUserId);
    if (!otherUser || otherUser->getId() == user->getId()) {
        UIManager::showErrorMessage("пользователь с таким ID не найден!");
        return;
    }

    chatManager->displayConversation(user->getId(), otherUserId);

    // Предлагаем отправить сообщение после просмотра истории
    if (UIManager::getConfirmation("\nОтправить сообщение? (y/n): ")) {
        std::string message = UIManager::getInputLine("Сообщение для " + otherUser->getFullName() + ": ");

        if (!message.empty()) {
            chatManager->sendMessage(user->getId(), otherUserId, message);
            UIManager::showSuccessMessage("Сообщение отправлено!");
        }
    }
}
