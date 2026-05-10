#pragma once
#include "IChatManager.h"
#include "Message.h"
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <queue>
#include <mutex>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
typedef int SOCKET;
#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#define closesocket close
#endif

class UDPChatManager : public IChatManager {
private:
    SOCKET socket_fd;
    struct sockaddr_in server_addr;
    int userId;
    std::atomic<bool> running;
    std::thread receive_thread;
    std::queue<Message> incoming_messages;
    std::mutex messages_mutex;
    
    void receiveLoop();
    std::string getCurrentTimestamp() const;
    bool sendToServer(const std::string& command, const std::string& data);
    
public:
    UDPChatManager(const std::string& serverAddress, int port);
    ~UDPChatManager();
    
    void setUserId(int id) { userId = id; }
    int getUserId() const { return userId; }
    
    bool sendMessage(int fromUserId, int toUserId, const std::string& content) override;
    bool broadcastMessage(int fromUserId, const std::string& content, const std::vector<int>& allUserIds) override;
    std::vector<Message> getUnreadMessages(int userId) override;
    std::vector<Message> getMessageHistory(int userId, int otherUserId) override;
    bool markAsRead(int userId, int messageId) override;
    void displayConversation(int user1Id, int user2Id) override;
};