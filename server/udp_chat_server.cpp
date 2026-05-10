#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <cstring>
#include <thread>
#include <queue>
#include <mutex>
#include <atomic>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#define close closesocket
#else
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
typedef int SOCKET;
#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#endif

#define PORT 7777
#define BUFFER_SIZE 4096

struct ClientInfo
{
    struct sockaddr_in addr;
    socklen_t addr_len;
    int userId;
};

std::map<int, ClientInfo> online_users;
std::map<int, std::queue<std::string>> pending_messages;
std::mutex users_mutex;
SOCKET g_socket_fd; // Глобальный сокет для отправки

void sendToClient(const ClientInfo &client, const std::string &message)
{
    int sent = sendto(g_socket_fd, message.c_str(), (int)message.length(), 0,
                      (struct sockaddr *)&client.addr, client.addr_len);

    if (sent == SOCKET_ERROR)
    {
#ifdef _WIN32
        std::cerr << "[SERVER] Send error: " << WSAGetLastError() << std::endl;
#else
        std::cerr << "[SERVER] Send error" << std::endl;
#endif
    }
    else
    {
        std::cout << "[SERVER] Sent to user " << client.userId << ": " << message.substr(0, 50) << std::endl;
    }
}

void broadcastToAll(const std::string &message, int excludeUserId = -1)
{
    std::lock_guard<std::mutex> lock(users_mutex);
    std::cout << "[SERVER] Broadcasting to " << online_users.size() << " users" << std::endl;

    for (auto &pair : online_users)
    {
        if (pair.first != excludeUserId)
        {
            sendToClient(pair.second, message);
        }
    }
}

void processPacket(const std::string &packet, ClientInfo client, SOCKET socket_fd)
{
    std::istringstream iss(packet);
    std::string command;
    std::getline(iss, command, '|');

    std::cout << "[SERVER] Received command: " << command << std::endl;

    if (command == "REGISTER")
    {
        std::string userIdStr;
        std::getline(iss, userIdStr, '|');
        int userId = std::stoi(userIdStr);

        client.userId = userId;

        {
            std::lock_guard<std::mutex> lock(users_mutex);
            online_users[userId] = client;
            std::cout << "[SERVER] Online users: ";
            for (auto &p : online_users)
                std::cout << p.first << " ";
            std::cout << std::endl;
        }

        std::cout << "[SERVER] User " << userId << " REGISTERED" << std::endl;

        // Отправляем подтверждение
        sendToClient(client, "REGISTER_OK");

        // Отправляем накопленные сообщения
        std::lock_guard<std::mutex> lock(users_mutex);
        auto &queue = pending_messages[userId];
        std::cout << "[SERVER] Pending messages for user " << userId << ": " << queue.size() << std::endl;

        while (!queue.empty())
        {
            std::string msg = queue.front();
            sendToClient(client, msg);
            std::cout << "[SERVER] Delivered pending message to " << userId << std::endl;
            queue.pop();
        }
    }
    else if (command == "LOGOUT")
    {
        std::lock_guard<std::mutex> lock(users_mutex);
        online_users.erase(client.userId);
        std::cout << "[SERVER] User " << client.userId << " DISCONNECTED" << std::endl;
    }
    else if (command == "SEND")
    {
        std::string fromIdStr, toIdStr, content, timestamp;
        std::getline(iss, fromIdStr, '|');
        std::getline(iss, toIdStr, '|');
        std::getline(iss, content, '|');
        std::getline(iss, timestamp, '|');

        int fromId = std::stoi(fromIdStr);
        int toId = std::stoi(toIdStr);

        std::string message = "MSG|" + fromIdStr + "|" + toIdStr + "|" + content + "|" + timestamp;

        std::cout << "[SERVER] SEND from " << fromId << " to " << toId << ": " << content << std::endl;

        std::lock_guard<std::mutex> lock(users_mutex);

        // Проверяем, онлайн ли получатель
        auto it = online_users.find(toId);
        if (it != online_users.end())
        {
            // Онлайн - отправляем сразу
            sendToClient(it->second, message);
            std::cout << "[SERVER] Message delivered IMMEDIATELY to " << toId << std::endl;
        }
        else
        {
            // Оффлайн - сохраняем
            pending_messages[toId].push(message);
            std::cout << "[SERVER] Message QUEUED for user " << toId << " (offline)" << std::endl;
        }
    }
    else if (command == "BROADCAST")
    {
        std::string fromIdStr, content, timestamp;
        std::getline(iss, fromIdStr, '|');
        std::getline(iss, content, '|');
        std::getline(iss, timestamp, '|');

        std::string message = "MSG|" + fromIdStr + "|0|" + content + "|" + timestamp;

        std::cout << "[SERVER] BROADCAST from " << fromIdStr << ": " << content << std::endl;
        broadcastToAll(message, std::stoi(fromIdStr));
    }
}

int main()
{
    SOCKET socket_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        std::cerr << "[SERVER] WSAStartup failed" << std::endl;
        return 1;
    }
#endif

    socket_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (socket_fd == INVALID_SOCKET)
    {
        std::cerr << "[SERVER] Socket creation failed" << std::endl;
        return 1;
    }

    g_socket_fd = socket_fd; // Сохраняем глобально

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        std::cerr << "[SERVER] Bind failed" << std::endl;
        close(socket_fd);
        return 1;
    }

    std::cout << "[SERVER] UDP Chat Server started on port " << PORT << std::endl;
    std::cout << "[SERVER] Waiting for connections..." << std::endl;

    while (true)
    {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        memset(buffer, 0, BUFFER_SIZE);

        int bytes = recvfrom(socket_fd, buffer, BUFFER_SIZE - 1, 0,
                             (struct sockaddr *)&client_addr, &client_len);

        if (bytes > 0 && bytes != SOCKET_ERROR)
        {
            buffer[bytes] = '\0';
            std::string packet(buffer);

            std::cout << "[SERVER] Received packet: " << packet.substr(0, 100) << std::endl;

            ClientInfo client;
            client.addr = client_addr;
            client.addr_len = client_len;

            // Обрабатываем в отдельном потоке, но передаем socket_fd
            std::thread([packet, client, socket_fd]()
                        { processPacket(packet, client, socket_fd); })
                .detach();
        }
    }

    close(socket_fd);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}