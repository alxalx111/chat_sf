#include "../../include/core/ChatServerFactory.h"
#include <stdexcept>

std::unique_ptr<ChatManager> ChatServerFactory::createChatServer(const std::string& serverType,
    const std::string& connectionString) {
    if (serverType == "file") {
        return std::make_unique<ChatManager>(connectionString);
    }
    else if (serverType == "network") {
        // Парсим connectionString для network (формат: ip:port)
        size_t pos = connectionString.find(':');
        if (pos == std::string::npos) {
            throw std::invalid_argument("Invalid network connection string format. Expected: ip:port");
        }

        std::string ip = connectionString.substr(0, pos);
        int port = std::stoi(connectionString.substr(pos + 1));

        // Здесь создаем сетевой чат-менеджер
        // return std::make_unique<NetworkChatManager>(ip, port);

        // Временно возвращаем файловый менеджер, пока не реализован сетевой
        std::cout << "Network chat server requested for " << ip << ":" << port << std::endl;
        return std::make_unique<ChatManager>("messages"); 
    }
    else {
        throw std::invalid_argument("Unknown chat server type: " + serverType);
    }
}