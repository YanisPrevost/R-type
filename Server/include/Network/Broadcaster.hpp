/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** Broadcaster.hpp
*/

#pragma once

#include <string>
#include <functional>
#include <vector>
#include <cstdint>
#include "ClientManager.hpp"
#include "UdpSocket.hpp"
#include "BinaryProtocol.hpp"
#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"

class Broadcaster {
    private:
        ClientManager& _client_manager;
        UdpSocket& _socket;
        entt::registry& _registry;
        bool _is_debug_mode;
        uint32_t& _sequence_id;

        template<typename ComponentType, typename DataType>
        void broadcastComponentData(
            const std::function<DataType(const ComponentType&, int)>& converter,
            const std::function<std::vector<uint8_t>(const std::vector<DataType>&)>& serializer
        );

    public:
        Broadcaster(ClientManager& client_manager, UdpSocket& socket, entt::registry& registry, uint32_t& sequence_id, bool debug_mode = false);
        ~Broadcaster();

        void broadcastToAll(const std::vector<uint8_t>& data);
        void broadcastPlayerCount();
        void broadcastShipPositions();
        void broadcastPlayerNames();
        void broadcastPlayerHats();
        void broadcastReadyStates();
        void broadcastGameStart();
        void broadcastMissileDispawn(int32_t id);
        void broadcastEnemySpawn(int32_t id, float x, float y, uint8_t type);
        void broadcastEnemyPositions();
        void broadcastEnemyDestroy(int32_t id);
        void broadcastEnemyHit(const BINARY::EnemyHitData& hit);
        void broadcastPlayerCollision(const BINARY::PlayerCollisionData& collision);
        void broadcastPlayerDeath(const BINARY::PlayerDeathData& death);
        void broadcastGameInfo(const BINARY::GameInfoData& info);
        void broadcastBossAnimationStart(int32_t boss_id);
        void broadcastFriendlyFireToggle(bool enabled);
        void broadcastPowerUpSpawn(int32_t id, float x, float y, uint8_t type);
        void broadcastPowerUpCollect(int32_t powerup_id, int32_t player_id);
        void broadcastPowerUpDespawn(int32_t id);
};
