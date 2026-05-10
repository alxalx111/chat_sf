#include "../../include/core/FileChatManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <locale>
#include <sys/stat.h>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <sys/stat.h>
#endif

FileChatManager::FileChatManager(const std::string &directory) : messagesDir(directory)
{
#ifdef _WIN32
    _mkdir(messagesDir.c_str());
#else
    mkdir(messagesDir.c_str(), 0755);
#endif
}

std::string FileChatManager::getUnreadMessagesFilename(int userId) const
{
    return messagesDir + "/unread_" + std::to_string(userId) + ".dat";
}

std::string FileChatManager::getMessageHistoryFilename(int userId) const
{
    return messagesDir + "/history_" + std::to_string(userId) + ".dat";
}

std::string FileChatManager::getCurrentTimestamp() const
{
    auto now = std::time(nullptr);

    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));

    return std::string(buffer);
}

int FileChatManager::getNextMessageId(int userId) const
{
    std::ifstream file(getMessageHistoryFilename(userId), std::ios::binary);
    if (!file.is_open())
        return 1;

    std::string line;
    int maxId = 0;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;
        std::istringstream iss(line);
        int id;
        iss >> id;
        if (id > maxId)
            maxId = id;
    }
    return maxId + 1;
}

bool FileChatManager::sendMessage(int fromUserId, int toUserId, const std::string &content)
{
    if (content.empty())
        return false;

    std::string timestamp = getCurrentTimestamp();
    int messageId = getNextMessageId(fromUserId);

    std::ofstream senderHistory(getMessageHistoryFilename(fromUserId), std::ios::app | std::ios::binary);
    if (senderHistory.is_open())
    {
        senderHistory << messageId << "|" << fromUserId << "|" << toUserId << "|"
                      << timestamp << "|1|" << content << "\n";
        senderHistory.close();
    }

    std::ofstream receiverHistory(getMessageHistoryFilename(toUserId), std::ios::app | std::ios::binary);
    if (receiverHistory.is_open())
    {
        receiverHistory << messageId << "|" << fromUserId << "|" << toUserId << "|"
                        << timestamp << "|0|" << content << "\n";
        receiverHistory.close();
    }

    std::ofstream unreadFile(getUnreadMessagesFilename(toUserId), std::ios::app | std::ios::binary);
    if (unreadFile.is_open())
    {
        unreadFile << messageId << "|" << fromUserId << "|" << toUserId << "|"
                   << timestamp << "|0|" << content << "\n";
        unreadFile.close();
    }

    return true;
}

bool FileChatManager::broadcastMessage(int fromUserId, const std::string &content, const std::vector<int> &allUserIds)
{
    if (content.empty() || allUserIds.empty())
        return false;

    std::string timestamp = getCurrentTimestamp();
    int messageId = getNextMessageId(fromUserId);
    bool success = true;

    for (int toUserId : allUserIds)
    {
        if (toUserId == fromUserId)
            continue;

        std::ofstream senderHistory(getMessageHistoryFilename(fromUserId), std::ios::app | std::ios::binary);
        if (senderHistory.is_open())
        {
            senderHistory << messageId << "|" << fromUserId << "|" << toUserId << "|"
                          << timestamp << "|1|" << content << "\n";
            senderHistory.close();
        }

        std::ofstream receiverHistory(getMessageHistoryFilename(toUserId), std::ios::app | std::ios::binary);
        if (receiverHistory.is_open())
        {
            receiverHistory << messageId << "|" << fromUserId << "|" << toUserId << "|"
                            << timestamp << "|0|" << content << "\n";
            receiverHistory.close();
        }
        else
        {
            success = false;
        }

        std::ofstream unreadFile(getUnreadMessagesFilename(toUserId), std::ios::app | std::ios::binary);
        if (unreadFile.is_open())
        {
            unreadFile << messageId << "|" << fromUserId << "|" << toUserId << "|"
                       << timestamp << "|0|" << content << "\n";
            unreadFile.close();
        }
        else
        {
            success = false;
        }

        messageId++;
    }

    return success;
}

std::vector<Message> FileChatManager::getUnreadMessages(int userId)
{
    std::vector<Message> messages;
    std::ifstream file(getUnreadMessagesFilename(userId), std::ios::binary);

    if (!file.is_open())
        return messages;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        std::istringstream iss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(iss, token, '|'))
        {
            tokens.push_back(token);
        }

        if (tokens.size() >= 6)
        {
            try
            {
                int id = std::stoi(tokens[0]);
                int from = std::stoi(tokens[1]);
                int to = std::stoi(tokens[2]);
                bool read = (tokens[4] == "1");

                messages.push_back(Message(id, from, to, tokens[5], tokens[3], read));
            }
            catch (const std::exception &e)
            {
                std::cout << "Error reading message: " << e.what() << std::endl;
            }
        }
    }
    file.close();

    return messages;
}

std::vector<Message> FileChatManager::getMessageHistory(int userId, int otherUserId)
{
    std::vector<Message> messages;
    std::ifstream file(getMessageHistoryFilename(userId), std::ios::binary);

    if (!file.is_open())
        return messages;

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty())
            continue;

        std::istringstream iss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(iss, token, '|'))
        {
            tokens.push_back(token);
        }

        if (tokens.size() >= 6)
        {
            try
            {
                int id = std::stoi(tokens[0]);
                int from = std::stoi(tokens[1]);
                int to = std::stoi(tokens[2]);
                bool read = (tokens[4] == "1");

                if (otherUserId == -1 || from == otherUserId || to == otherUserId)
                {
                    messages.push_back(Message(id, from, to, tokens[5], tokens[3], read));
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "Error reading history: " << e.what() << std::endl;
            }
        }
    }
    file.close();

    return messages;
}

bool FileChatManager::markAsRead(int userId, int messageId)
{
    auto history = getMessageHistory(userId);
    std::ofstream historyFile(getMessageHistoryFilename(userId), std::ios::binary);

    if (!historyFile.is_open())
        return false;

    for (auto &msg : history)
    {
        if (msg.id == messageId)
        {
            msg.isRead = true;
        }
        historyFile << msg.id << "|" << msg.fromUserId << "|" << msg.toUserId << "|"
                    << msg.timestamp << "|" << (msg.isRead ? "1" : "0") << "|" << msg.content << "\n";
    }
    historyFile.close();

    auto unread = getUnreadMessages(userId);
    std::ofstream unreadFile(getUnreadMessagesFilename(userId), std::ios::binary);

    if (!unreadFile.is_open())
        return false;

    for (auto &msg : unread)
    {
        if (msg.id != messageId)
        {
            unreadFile << msg.id << "|" << msg.fromUserId << "|" << msg.toUserId << "|"
                       << msg.timestamp << "|" << (msg.isRead ? "1" : "0") << "|" << msg.content << "\n";
        }
    }
    unreadFile.close();

    return true;
}

void FileChatManager::displayConversation(int user1Id, int user2Id)
{
    auto history = getMessageHistory(user1Id, user2Id);

    if (history.empty())
    {
        std::cout << "Conversation history is empty.\n";
        return;
    }

    std::sort(history.begin(), history.end(), [](const Message &a, const Message &b)
              { return a.id < b.id; });

    std::cout << "\n=== Conversation History ===\n";
    for (const auto &msg : history)
    {
        std::string direction = (msg.fromUserId == user1Id) ? "You ->" : "-> You";
        std::string readStatus = msg.isRead ? "[READ]" : "[UNREAD]";

        std::cout << "[" << msg.timestamp << "] " << direction << ": " << msg.content;
        if (msg.fromUserId != user1Id)
        {
            std::cout << " " << readStatus;
        }
        std::cout << "\n";

        if (msg.fromUserId != user1Id && !msg.isRead)
        {
            markAsRead(user1Id, msg.id);
        }
    }
}