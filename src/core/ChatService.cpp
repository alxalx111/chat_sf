#include "../../include/core/ChatService.h"
#include "../../include/core/UDPChatManager.h"

ChatService::ChatService(std::shared_ptr<User> user, UserManager &userManager,
                         const std::string &serverType, const std::string &connectionString)
    : user(user), userManager(userManager), inChat(false)
{
    chatManager = ChatServerFactory::createChatServer(serverType, connectionString);

    // Если это UDP менеджер - устанавливаем ID пользователя
    auto *udpMgr = dynamic_cast<UDPChatManager *>(chatManager.get());
    if (udpMgr)
    {
        udpMgr->setUserId(user->getId());
        std::cout << "\n[CHAT] UDP mode activated" << std::endl;
        std::cout << "[CHAT] User ID: " << user->getId() << std::endl;
        std::cout << "[CHAT] Username: " << user->getUsername() << std::endl;
    }
    else
    {
        std::cout << "\n[CHAT] File mode activated" << std::endl;
    }
}

void ChatService::start()
{
    inChat = true;
    UIManager::showWelcomeMessage(user->getFullName());

    // Регистрируемся на сервере и получаем непрочитанные сообщения
    std::cout << "[CHAT] Checking for pending messages..." << std::endl;
    auto pending = chatManager->getUnreadMessages(user->getId());
    if (!pending.empty())
    {
        std::cout << "\n[!] You have " << pending.size() << " pending message(s)!" << std::endl;
    }

    while (inChat)
    {
        UIManager::showChatInterface();
        int choice = UIManager::getSafeIntInput("");

        switch (choice)
        {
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
            UIManager::showInfoMessage("Exiting chat...");
            inChat = false;
            break;
        default:
            UIManager::showErrorMessage("Invalid choice! Choose from 1 to 6.");
        }
    }
}

void ChatService::stop()
{
    inChat = false;
}

void ChatService::sendMessageToUser()
{
    UIManager::displayUsersList(userManager, user->getId());

    int toUserId = UIManager::getSafeIntInput("\nEnter the ID of the user to send message to: ");

    auto toUser = userManager.getUserById(toUserId);
    if (!toUser || toUser->getId() == user->getId())
    {
        UIManager::showErrorMessage("User with this ID not found!");
        return;
    }

    std::string message = UIManager::getInputLine("Message to " + toUser->getFullName() + ": ");

    if (message.empty())
    {
        UIManager::showErrorMessage("Message cannot be empty!");
        return;
    }

    std::cout << "[CHAT] Sending message from " << user->getId() << " to " << toUserId << std::endl;

    if (chatManager->sendMessage(user->getId(), toUserId, message))
    {
        UIManager::showSuccessMessage("Message sent!");
    }
    else
    {
        UIManager::showErrorMessage("Message sending failed!");
    }
}

void ChatService::sendMessageToAllUsers()
{
    std::string message = UIManager::getInputLine("Message to all users: ");

    if (message.empty())
    {
        UIManager::showErrorMessage("Message cannot be empty!");
        return;
    }

    auto allUsers = userManager.getAllUsers();
    std::vector<int> userIds;
    for (const auto &userPtr : allUsers)
    {
        if (userPtr->getId() != user->getId())
        {
            userIds.push_back(userPtr->getId());
        }
    }

    if (userIds.empty())
    {
        UIManager::showInfoMessage("No other users to send message to.");
        return;
    }

    std::cout << "[CHAT] Broadcasting from " << user->getId() << " to " << userIds.size() << " users" << std::endl;

    if (chatManager->broadcastMessage(user->getId(), message, userIds))
    {
        UIManager::showSuccessMessage("Message sent to all users!");
    }
    else
    {
        UIManager::showErrorMessage("Failed to send message to all users!");
    }
}

void ChatService::readUnreadMessages()
{
    std::cout << "[CHAT] Reading unread messages for user " << user->getId() << std::endl;

    auto unreadMessages = chatManager->getUnreadMessages(user->getId());

    if (unreadMessages.empty())
    {
        UIManager::showInfoMessage("No unread messages.");
        return;
    }

    UIManager::showSectionHeader("UNREAD MESSAGES");
    for (const auto &msg : unreadMessages)
    {
        auto fromUser = userManager.getUserById(msg.fromUserId);
        std::string fromName = fromUser ? fromUser->getFullName() : "Unknown (ID: " + std::to_string(msg.fromUserId) + ")";

        std::cout << "[" << msg.timestamp << "] From " << fromName << ": " << msg.content << "\n";

        // Mark as read
        chatManager->markAsRead(user->getId(), msg.id);

        // Offer to reply
        if (UIManager::getConfirmation("Reply? (y/n): "))
        {
            std::string response = UIManager::getInputLine("Your reply: ");

            if (!response.empty())
            {
                if (chatManager->sendMessage(user->getId(), msg.fromUserId, response))
                {
                    UIManager::showSuccessMessage("Reply sent!");
                }
                else
                {
                    UIManager::showErrorMessage("Failed to send reply!");
                }
            }
        }
        std::cout << "---\n";
    }
}

void ChatService::showConversationHistory()
{
    UIManager::displayUsersList(userManager, user->getId());

    int otherUserId = UIManager::getSafeIntInput("\nEnter user ID to view conversation history: ");

    auto otherUser = userManager.getUserById(otherUserId);
    if (!otherUser || otherUser->getId() == user->getId())
    {
        UIManager::showErrorMessage("User with this ID not found!");
        return;
    }

    chatManager->displayConversation(user->getId(), otherUserId);

    // Offer to send a message after viewing history
    if (UIManager::getConfirmation("\nSend a message? (y/n): "))
    {
        std::string message = UIManager::getInputLine("Message to " + otherUser->getFullName() + ": ");

        if (!message.empty())
        {
            if (chatManager->sendMessage(user->getId(), otherUserId, message))
            {
                UIManager::showSuccessMessage("Message sent!");
            }
            else
            {
                UIManager::showErrorMessage("Failed to send message!");
            }
        }
    }
}