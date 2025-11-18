/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_server.hpp
*/

#pragma once

#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>
#include <vector>
#include <map>
#include <chrono>

#define MAX_CLIENTS 4
#define BUFFER_SIZE 1024

class RTypeServer {
    private:
        int _server_sock;
        struct sockaddr_in _server_addr;
        int _port;
        bool _is_debug_mode;

        struct ClientInfo {
            struct sockaddr_in address;
            socklen_t addr_len;
            int client_id;
            bool connected;
            std::chrono::steady_clock::time_point last_activity;
        };

        std::map<int, ClientInfo> _clients;
        int _next_client_id;

    public:
        RTypeServer(int port, bool debug_mode = false);
        ~RTypeServer();

        void run();
        void handleClientMessage(char* buffer, ssize_t bytes_received, struct sockaddr_in& client_addr, socklen_t addr_len);
        void sendToClient(const std::string& message, const struct sockaddr_in& client_addr, socklen_t addr_len);
        int findOrCreateClient(const struct sockaddr_in& client_addr);
        bool isSameAddress(const struct sockaddr_in& addr1, const struct sockaddr_in& addr2);
        void disconnectClient(int client_id);
        void broadcastPlayerCount();
};