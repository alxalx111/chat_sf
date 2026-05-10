#include "../../include/core/ChatServerFactory.h"
#include "../../include/core/FileChatManager.h"
#include "../../include/core/UDPChatManager.h" 
#include <stdexcept>
#include <iostream>

std::unique_ptr<IChatManager> ChatServerFactory::createChatServer(
    const std::string &serverType,
    const std::string &connectionString)
{
    if (serverType == "file")
    {
        return std::make_unique<FileChatManager>(connectionString);
    }
    else if (serverType == "network")
    {
        size_t pos = connectionString.find(':');
        if (pos == std::string::npos)
        {
            throw std::invalid_argument("Invalid network connection string. Expected: ip:port");
        }

        std::string ip = connectionString.substr(0, pos);
        int port = std::stoi(connectionString.substr(pos + 1));

        std::cout << "Creating UDP Chat Manager for " << ip << ":" << port << std::endl;
        return std::make_unique<UDPChatManager>(ip, port);
    }
    else
    {
        throw std::invalid_argument("Unknown chat server type: " + serverType);
    }
}