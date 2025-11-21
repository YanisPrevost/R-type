/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** MessageHandler.hpp
*/

#pragma once

#include <string>
#include <functional>
#include "ClientManager.hpp"
#include "UdpSocket.hpp"
#include <iostream>

class MessageHandler {
    private:
        ClientManager& _client_manager;
        UdpSocket& _socket;
        bool _is_debug_mode;
        void handleConnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void handleDisconnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void handleSetName(const std::string& message, int client_id);

    public:
        MessageHandler(ClientManager& client_manager, UdpSocket& socket, bool debug_mode = false);
        ~MessageHandler();
        void processMessage(const std::string& message, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void sendToClient(const std::string& message, int client_id);

        // Broadcasting methods
        void broadcastToAll(const std::string& message);
        void broadcastPlayerCount();
        void broadcastShipPositions();
        void broadcastPlayerNames();
};
