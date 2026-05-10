#pragma once
#include "IChatManager.h"
#include "Message.h" 
#include <string>
#include <vector>
#include <algorithm>

class FileChatManager : public IChatManager
{
private:
    std::string messagesDir;

    std::string getUnreadMessagesFilename(int userId) const;
    std::string getMessageHistoryFilename(int userId) const;
    std::string getCurrentTimestamp() const;
    int getNextMessageId(int userId) const;

public:
    FileChatManager(const std::string &directory = "messages");

    bool sendMessage(int fromUserId, int toUserId, const std::string &content) override;
    bool broadcastMessage(int fromUserId, const std::string &content, const std::vector<int> &allUserIds) override;
    std::vector<Message> getUnreadMessages(int userId) override;
    std::vector<Message> getMessageHistory(int userId, int otherUserId = -1) override;
    bool markAsRead(int userId, int messageId) override;
    void displayConversation(int user1Id, int user2Id) override;
};