#pragma once
#include <string>

struct Message
{
    int id;
    int fromUserId;
    int toUserId;
    std::string content;
    std::string timestamp;
    bool isRead;

    // Конструктор с параметрами
    Message(int msgId, int from, int to, const std::string &msg, const std::string &time, bool read = false)
        : id(msgId), fromUserId(from), toUserId(to), content(msg), timestamp(time), isRead(read)
    {
    }

    // Конструктор по умолчанию
    Message() : id(0), fromUserId(0), toUserId(0), isRead(false) {}
};