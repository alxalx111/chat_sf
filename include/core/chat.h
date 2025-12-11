#pragma once
#include "User.h"
#include <string>
#include <vector>
#include <memory>
#include <algorithm> // для std::sort

struct Message {
    int id;
    int fromUserId;
    int toUserId;
    std::string content;
    std::string timestamp;
    bool isRead;

    Message(int msgId, int from, int to, const std::string& msg, const std::string& time, bool read = false)
        : id(msgId), fromUserId(from), toUserId(to), content(msg), timestamp(time), isRead(read) {
    }
};

class ChatManager {
private:
    std::string messagesDir;

    std::string getUnreadMessagesFilename(int userId) const;
    std::string getMessageHistoryFilename(int userId) const;
    std::string getCurrentTimestamp() const;
    int getNextMessageId(int userId) const;

public:
    ChatManager(const std::string& directory = "messages");

    bool sendMessage(int fromUserId, int toUserId, const std::string& content);
    bool broadcastMessage(int fromUserId, const std::string& content, const std::vector<int>& allUserIds);
    std::vector<Message> getUnreadMessages(int userId);
    std::vector<Message> getMessageHistory(int userId, int otherUserId = -1);
    bool markAsRead(int userId, int messageId);
    void displayConversation(int user1Id, int user2Id);
};