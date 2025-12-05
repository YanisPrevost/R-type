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
#include "BinaryProtocol.hpp"
#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include <iostream>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <functional>

class MessageHandler {
    private:
        ClientManager& _client_manager;
        UdpSocket& _socket;
        entt::registry& _registry;
        bool _is_debug_mode;
        class ServerCore* _server_core;
        uint32_t _sequence_id = 0;

        void handleConnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void handleDisconnect(int client_id);
        
        using MessageHandlerFunc = std::function<void(const uint8_t*, size_t, int, const struct sockaddr_in&, socklen_t)>;
        std::unordered_map<BINARY::MessageType, MessageHandlerFunc> _message_handlers;
        void initializeHandlers();

    public:
        MessageHandler(ClientManager& client_manager, UdpSocket& socket, entt::registry& registry, bool debug_mode = false);
        ~MessageHandler();
        void processMessage(const uint8_t* data, size_t length, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void sendToClient(const std::vector<uint8_t>& data, int client_id);

        void handleSetName(const uint8_t* data, size_t length, int client_id);
        void handleInput(const uint8_t* data, size_t length, int client_id);
        void handleMoveInput(BINARY::InputKey key, int client_id);
        void handleShootInput(BINARY::InputKey key, int client_id);
        void handlePing(const uint8_t* data, size_t length, int client_id);
        void handleChatMessage(const uint8_t* data, size_t length, int client_id);
        void handleReady(const uint8_t* data, size_t length, int client_id);

        // Broadcasting methods
        void broadcastToAll(const std::vector<uint8_t>& data);
        void broadcastPlayerCount();
        void broadcastShipPositions();
        void broadcastPlayerNames();
        void broadcastReadyStates();
        void broadcastGameStart(int32_t level);
        void broadcastMissileDispawn(int32_t id);
        void setServerCore(class ServerCore* server_core) { _server_core = server_core; }
};
