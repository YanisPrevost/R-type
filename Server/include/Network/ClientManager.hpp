/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ClientManager.hpp
*/

#pragma once

#include <map>
#include <set>
#include <chrono>
#include <iostream>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
#endif

#define MAX_CLIENTS 5

struct ShipPosition {
    float x;
    float y;
};

struct ClientInfo {
    struct sockaddr_in address;
    socklen_t addr_len;
    int client_id;
    bool connected;
    std::chrono::steady_clock::time_point last_activity;
    ShipPosition ship_position;
    std::string name;
};

class ClientManager {
    private:
        std::map<int, ClientInfo> _clients;
        std::set<int> _available_ids;
        bool isSameAddress(const struct sockaddr_in& addr1, const struct sockaddr_in& addr2);
        int getNextAvailableId();
        void releaseId(int client_id);

    public:
        ClientManager();
        ~ClientManager();
        int findOrCreateClient(const struct sockaddr_in& client_addr);
        bool hasClient(int client_id) const;
        ClientInfo* getClient(int client_id);
        const std::map<int, ClientInfo>& getAllClients() const;
        void updateClientActivity(int client_id);
        void disconnectClient(int client_id);
        size_t getClientCount() const;
};
