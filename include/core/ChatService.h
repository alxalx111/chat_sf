#pragma once

#include <memory>
#include <string>
#include "User.h"
#include "UserManager.h"
#include "IChatManager.h"
#include "../gui/UIManager.h"
#include "ChatServerFactory.h"

class ChatService
{
private:
    std::shared_ptr<User> user;
    UserManager &userManager;
    std::unique_ptr<IChatManager> chatManager;
    bool inChat;

    void sendMessageToUser();
    void sendMessageToAllUsers();
    void readUnreadMessages();
    void showConversationHistory();

public:
    ChatService(std::shared_ptr<User> user, UserManager &userManager,
                const std::string &serverType, const std::string &connectionString);
    void start();
    void stop();
};