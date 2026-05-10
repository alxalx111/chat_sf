#pragma once

#include <memory>
#include <string>
#include "IChatManager.h" 

class ChatServerFactory
{
public:
    static std::unique_ptr<IChatManager> createChatServer( // ← ИЗМЕНИТЬ ТИП
        const std::string &serverType,
        const std::string &connectionString);
};