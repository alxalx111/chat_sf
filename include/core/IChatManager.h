#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Message.h" 

class IChatManager
{
public:
    virtual ~IChatManager() = default;

    virtual bool sendMessage(int fromUserId, int toUserId, const std::string &content) = 0;
    virtual bool broadcastMessage(int fromUserId, const std::string &content, const std::vector<int> &allUserIds) = 0;
    virtual std::vector<Message> getUnreadMessages(int userId) = 0;
    virtual std::vector<Message> getMessageHistory(int userId, int otherUserId = -1) = 0;
    virtual bool markAsRead(int userId, int messageId) = 0;
    virtual void displayConversation(int user1Id, int user2Id) = 0;
};