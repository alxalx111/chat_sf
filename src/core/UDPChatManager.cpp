#include "../../include/core/UDPChatManager.h"
#include <iostream>
#include <sstream>
#include <cstring>
#include <chrono>
#include <thread>

#ifdef _WIN32
class WinsockInit
{
public:
    WinsockInit()
    {
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);
    }
    ~WinsockInit()
    {
        WSACleanup();
    }
};
static WinsockInit winsock_init;
#endif

UDPChatManager::UDPChatManager(const std::string &serverAddress, int port)
    : userId(-1), running(true)
{

    socket_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_fd == INVALID_SOCKET)
    {
        throw std::runtime_error("Failed to create UDP socket");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(serverAddress.c_str());
    server_addr.sin_port = htons(port);

    // Запускаем поток для приема сообщений
    receive_thread = std::thread(&UDPChatManager::receiveLoop, this);

    std::cout << "[UDP] ChatManager initialized for server " << serverAddress << ":" << port << std::endl;
}

UDPChatManager::~UDPChatManager()
{
    running = false;
    if (userId != -1)
    {
        sendToServer("LOGOUT", std::to_string(userId));
        std::cout << "[UDP] User " << userId << " logged out" << std::endl;
    }
    if (receive_thread.joinable())
    {
        receive_thread.join();
    }
    closesocket(socket_fd);
}

bool UDPChatManager::sendToServer(const std::string &command, const std::string &data)
{
    std::string packet = command + "|" + data;
    int sent = sendto(socket_fd, packet.c_str(), (int)packet.length(), 0,
                      (struct sockaddr *)&server_addr, sizeof(server_addr));

    if (sent == SOCKET_ERROR)
    {
#ifdef _WIN32
        std::cerr << "[UDP] Send error: " << WSAGetLastError() << std::endl;
#else
        std::cerr << "[UDP] Send error" << std::endl;
#endif
        return false;
    }

    std::cout << "[UDP] Sent to server: " << command << "|" << data.substr(0, 50) << std::endl;
    return true;
}

void UDPChatManager::receiveLoop()
{
    char buffer[4096];
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);

    std::cout << "[UDP] Receive loop started" << std::endl;

    while (running)
    {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recvfrom(socket_fd, buffer, sizeof(buffer) - 1, 0,
                             (struct sockaddr *)&from_addr, &from_len);

        if (bytes > 0 && bytes != SOCKET_ERROR)
        {
            buffer[bytes] = '\0';
            std::string packet(buffer);

            std::cout << "[UDP] Received from server: " << packet.substr(0, 100) << std::endl;

            std::istringstream iss(packet);
            std::string type;
            std::getline(iss, type, '|');

            if (type == "MSG")
            {
                std::string fromStr, toStr, content, timestamp;
                std::getline(iss, fromStr, '|');
                std::getline(iss, toStr, '|');
                std::getline(iss, content, '|');
                std::getline(iss, timestamp, '|');

                int fromId = std::stoi(fromStr);
                int toId = std::stoi(toStr);

                Message msg(0, fromId, toId, content, timestamp, false);

                {
                    std::lock_guard<std::mutex> lock(messages_mutex);
                    incoming_messages.push(msg);
                }

                std::cout << "[UDP] New message from " << fromId << " to " << toId << ": " << content << std::endl;
            }
            else if (type == "REGISTER_OK")
            {
                std::cout << "[UDP] Successfully registered on server" << std::endl;
            }
            else if (type == "ERROR")
            {
                std::string errorMsg;
                std::getline(iss, errorMsg, '|');
                std::cerr << "[UDP] Server error: " << errorMsg << std::endl;
            }
            else
            {
                std::cout << "[UDP] Unknown packet type: " << type << std::endl;
            }
        }
        else if (bytes == SOCKET_ERROR)
        {
#ifdef _WIN32
            if (WSAGetLastError() != WSAEWOULDBLOCK)
            {
                std::cerr << "[UDP] Receive error: " << WSAGetLastError() << std::endl;
            }
#else
            // ignore
#endif
        }
    }

    std::cout << "[UDP] Receive loop ended" << std::endl;
}

std::string UDPChatManager::getCurrentTimestamp() const
{
    auto now = std::time(nullptr);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buffer);
}

bool UDPChatManager::sendMessage(int fromUserId, int toUserId, const std::string &content)
{
    if (userId == -1)
    {
        std::cerr << "[UDP] User not registered on server" << std::endl;
        return false;
    }

    if (fromUserId != userId)
    {
        std::cerr << "[UDP] Warning: fromUserId mismatch!" << std::endl;
    }

    std::string data = std::to_string(fromUserId) + "|" +
                       std::to_string(toUserId) + "|" +
                       content + "|" +
                       getCurrentTimestamp();

    std::cout << "[UDP] Sending message from " << fromUserId << " to " << toUserId << std::endl;
    return sendToServer("SEND", data);
}

bool UDPChatManager::broadcastMessage(int fromUserId, const std::string &content, const std::vector<int> &allUserIds)
{
    if (userId == -1)
    {
        std::cerr << "[UDP] User not registered on server" << std::endl;
        return false;
    }

    std::string data = std::to_string(fromUserId) + "|" + content + "|" + getCurrentTimestamp();

    std::cout << "[UDP] Broadcasting from " << fromUserId << ": " << content << std::endl;
    return sendToServer("BROADCAST", data);
}

std::vector<Message> UDPChatManager::getUnreadMessages(int userId)
{
    std::vector<Message> messages;

    if (this->userId == -1)
    {
        std::cerr << "[UDP] Cannot get unread messages: user not set" << std::endl;
        return messages;
    }

    std::cout << "[UDP] Getting unread messages for user " << this->userId << std::endl;

    // Регистрируемся на сервере
    if (!sendToServer("REGISTER", std::to_string(this->userId)))
    {
        std::cerr << "[UDP] Failed to register on server" << std::endl;
        return messages;
    }

    // Ждем ответ от сервера
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Собираем все полученные сообщения
    {
        std::lock_guard<std::mutex> lock(messages_mutex);
        while (!incoming_messages.empty())
        {
            messages.push_back(incoming_messages.front());
            incoming_messages.pop();
        }
    }

    std::cout << "[UDP] Retrieved " << messages.size() << " unread messages" << std::endl;
    return messages;
}

std::vector<Message> UDPChatManager::getMessageHistory(int userId, int otherUserId)
{
    // История не хранится в UDP режиме
    std::cout << "[UDP] History not available in UDP mode. Use file mode for history." << std::endl;
    return std::vector<Message>();
}

bool UDPChatManager::markAsRead(int userId, int messageId)
{
    // В UDP режиме не отслеживаем статус прочтения на сервере
    std::cout << "[UDP] Mark as read: user " << userId << ", message " << messageId << " (ignored)" << std::endl;
    return true;
}

void UDPChatManager::displayConversation(int user1Id, int user2Id)
{
    std::cout << "\n=== Conversation History ===\n";
    std::cout << "History is not stored in UDP mode.\n";
    std::cout << "Switch to file mode (chat_server_type=file) for message history.\n";
    std::cout << "===========================\n";
}