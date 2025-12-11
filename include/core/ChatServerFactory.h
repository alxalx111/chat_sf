#pragma once

#include <memory>
#include <string>
#include "chat.h"

class ChatServerFactory {
public:
    static std::unique_ptr<ChatManager> createChatServer(const std::string& serverType,
        const std::string& connectionString);
};