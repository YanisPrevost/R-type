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
#include "Broadcaster.hpp"
#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include <iostream>
#include <vector>
#include <cstdint>
#include <unordered_map>
#include <functional>
#include <memory>

class MessageHandler {
    private:
        ClientManager& _client_manager;
        UdpSocket& _socket;
        entt::registry& _registry;
        bool _is_debug_mode;
        class ServerCore* _server_core;
        uint32_t _sequence_id = 0;
        int32_t _next_missile_id = 1;
        std::unique_ptr<Broadcaster> _broadcaster;
        std::unordered_map<entt::entity, int32_t> _entity_to_missile_id;

        void handleConnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void handleDisconnect(int client_id);
        using MessageHandlerFunc = std::function<void(const uint8_t*, size_t, int, const struct sockaddr_in&, socklen_t)>;
        std::unordered_map<BINARY::MessageType, MessageHandlerFunc> _message_handlers;
        void initializeHandlers();

        // Helper to create handlers
        template<typename Func>
        MessageHandlerFunc makeSimpleHandler(Func&& func) {
            return [func](const uint8_t*, size_t, int client_id, const struct sockaddr_in&, socklen_t) {
                func(client_id);
            };
        }
        template<typename Func>
        MessageHandlerFunc makeDataHandler(Func&& func) {
            return [func](const uint8_t* data, size_t length, int client_id, const struct sockaddr_in&, socklen_t) {
                func(data, length, client_id);
            };
        }
        MessageHandlerFunc makeConnectHandler() {
            return [this](const uint8_t*, size_t, int client_id, const struct sockaddr_in& addr, socklen_t addr_len) {
                handleConnect(client_id, addr, addr_len);
            };
        }

    public:
        MessageHandler(ClientManager& client_manager, UdpSocket& socket, entt::registry& registry, bool debug_mode = false);
        ~MessageHandler();
        void processMessage(const uint8_t* data, size_t length, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len);
        void sendToClient(const std::vector<uint8_t>& data, int client_id);

        void handleSetName(const uint8_t* data, size_t length, int client_id);
        void handleInput(const uint8_t* data, size_t length, int client_id);
        void handleMoveInput(BINARY::InputKey key, int client_id);
        void handleShootInput(BINARY::InputKey key, int client_id);
        void handleChargeStart(int client_id);
        void handleChargeRelease(int client_id);
        void handlePing(const uint8_t* data, size_t length, int client_id);
        Components::M_Type getMissileTypeFromKey(BINARY::InputKey key) const;
        bool canShoot(entt::entity player_entity, Components::M_Type type, float current_time);
        void createAndBroadcastMissile(int client_id, float spawnX, float spawnY, Components::M_Type type);
        void handleChatMessage(const uint8_t* data, size_t length, int client_id);
        void handleReady(const uint8_t* data, size_t length, int client_id);
        void handlePlayerHats(const uint8_t* data, size_t length, int client_id);
        void handleFriendlyFireToggle(const uint8_t* data, size_t length, int client_id);

        void updateChargeStates(float current_time);
        void setServerCore(class ServerCore* server_core) { _server_core = server_core; }
        Broadcaster* getBroadcaster() const { return _broadcaster.get(); }
        int32_t getMissileId(entt::entity entity) const;
        void removeMissileIdMapping(entt::entity entity);
        int32_t registerMissileEntity(entt::entity missile);
};