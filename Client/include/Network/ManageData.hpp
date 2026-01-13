/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ManageData.hpp
*/

#pragma once

#include <string>
#include <iostream>
#include <atomic>
#include <functional>
#include <map>
#include <unordered_map>
#include <vector>
#include <cstdint>
#include "../../Common/BinaryProtocol.hpp"

struct ShipData {
    int client_id;
    float x;
    float y;
};

class ManageData {
    private:
        std::atomic<bool>& _connected;
        int& _client_id;
        bool _is_debug_mode;

        std::function<void(int)> _on_player_count_update;
        std::function<void(const std::map<int, ShipData>&)> _on_ships_update;
        std::function<void(const std::map<int, std::string>&)> _on_player_names_update;
        std::function<void(const std::string&)> _on_chat_message;
        std::function<void(const std::map<int, bool>&)> _on_ready_states_update;
        std::function<void()> _on_game_start;
        std::function<void(int32_t id, float x, float y, int type, float vx, uint8_t charge_level)> _on_missile_spawn;
        std::function<void(int32_t id)> _on_missile_dispawn;
        std::function<void(int32_t id, float x, float y, uint8_t type)> _on_enemy_spawn;
        std::function<void(const std::vector<BINARY::EnemyPosition>&)> _on_enemy_update;
        std::function<void(int32_t id)> _on_enemy_destroy;
        std::function<void(int32_t enemy_id, int32_t missile_id, uint8_t missile_type, int32_t remaining_hp, float x, float y)> _on_enemy_hit;
        std::function<void(int32_t boss_id)> _on_boss_animation_start;
        std::function<void(int32_t player_id, int32_t damage, int32_t remaining_hp, float x, float y)> _on_player_collision;
        std::function<void(int32_t player_id, uint8_t missile_type, float x, float y)> _on_player_death;
        std::function<void(const std::map<int, uint8_t>&)> _on_player_hats;
        std::function<void(uint32_t elapsed_time, int32_t enemies_killed)> _on_game_info;
        std::function<void()> _on_connection_refused;
        std::function<void(const std::vector<BINARY::LobbyInfo>&)> _on_lobby_list;
        std::function<void(uint16_t)> _on_lobby_created;
        std::function<void(BINARY::ErrorCode, const std::string&, uint64_t)> _on_error_handler;
        std::function<void(bool)> _on_friendly_fire_toggle;
        std::function<void(int32_t id, float x, float y, uint8_t type)> _on_powerup_spawn;
        std::function<void(int32_t powerup_id, int32_t player_id)> _on_powerup_collect;
        std::function<void(int32_t id)> _on_powerup_despawn;
        std::function<void(int32_t player_id, uint8_t charge_level)> _on_charged_missile_start;
        std::function<void(int32_t player_id, uint8_t charge_level)> _on_charged_missile_update;
        std::function<void(int32_t player_id)> _on_charged_missile_launch;

        uint32_t _last_sequence_id = 0;
        uint32_t _total_packets_received = 0;
        uint32_t _packets_lost = 0;
        float _ping = 0.0f;

        using MessageHandlerFunc = std::function<void(const uint8_t*, size_t)>;
        std::unordered_map<BINARY::MessageType, MessageHandlerFunc> _message_handlers;
        void initializeHandlers();
        void processMessage(const uint8_t* data, size_t length);

        // Template helpers for handler creation
        template<typename Func>
        MessageHandlerFunc makeSimpleHandler(Func&& func) {
            return [func = std::forward<Func>(func)]([[maybe_unused]] const uint8_t* data, [[maybe_unused]] size_t length) {
                func();
            };
        }
        template<typename Func>
        MessageHandlerFunc makeDataHandler(Func&& func) {
            return [func = std::forward<Func>(func)](const uint8_t* data, size_t length) {
                func(data, length);
            };
        }

    public:
        ManageData(std::atomic<bool>& connected, int& client_id, bool debug_mode);
        ~ManageData();

        void handleReceivedData(const char* data, size_t length);

        void handleHello();
        void handleID(const uint8_t* data, size_t length);
        void handlePlayerCount(const uint8_t* data, size_t length);
        void handlePlayerNames(const uint8_t* data, size_t length);
        void handleShips(const uint8_t* data, size_t length);
        void handlePong(const uint8_t* data, size_t length);
        void handleChatMessage(const uint8_t* data, size_t length);
        void handleReadyPlayers(const uint8_t* data, size_t length);
        void handleGameStart(const uint8_t* data, size_t length);
        void handleConnectionRefused();
        void handleMissileSpawn(const uint8_t* data, size_t length);
        void handleMissileDispawn(const uint8_t* data, size_t length);
        void handleEnemySpawn(const uint8_t* data, size_t length);
        void handleEnemyUpdate(const uint8_t* data, size_t length);
        void handleEnemyDestroy(const uint8_t* data, size_t length);
        void handleEnemyHit(const uint8_t* data, size_t length);
        void handleBossAnimationStart(const uint8_t* data, size_t length);
        void handlePlayerCollision(const uint8_t* data, size_t length);
        void handlePlayerDeath(const uint8_t* data, size_t length);
        void handlePlayerHats(const uint8_t* data, size_t length);
        void handleGameInfo(const uint8_t* data, size_t length);
        void handleResLobbyList(const uint8_t* data, size_t length);
        void handleResLobbyCreated(const uint8_t* data, size_t length);
        void handleErrorHandler(const uint8_t* data, size_t length);
        void handleFriendlyFireToggle(const uint8_t* data, size_t length);
        void handlePowerUpSpawn(const uint8_t* data, size_t length);
        void handlePowerUpCollect(const uint8_t* data, size_t length);
        void handlePowerUpDespawn(const uint8_t* data, size_t length);
        void handleChargedMissileStart(const uint8_t* data, size_t length);
        void handleChargedMissileUpdate(const uint8_t* data, size_t length);
        void handleChargedMissileLaunch(const uint8_t* data, size_t length);

        void reset();

        float getPacketLoss() const;
        float getPing() const { return _ping; }

        // pointers to callback functions
        void setPlayerCountCallback(std::function<void(int)> callback);
        void setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback);
        void setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback);
        void setChatMessageCallback(std::function<void(const std::string&)> callback);
        void setReadyStatesCallback(std::function<void(const std::map<int, bool>&)> callback);
        void setGameStartCallback(std::function<void()> callback);
        void setConnectionRefusedCallback(std::function<void()> callback);
        void setOnMissileSpawn(std::function<void(int32_t, float, float, int, float, uint8_t)> callback);
        void setOnMissileDispawn(std::function<void(int32_t)> callback);
        void setOnEnemySpawn(std::function<void(int32_t, float, float, uint8_t)> callback);
        void setOnEnemyUpdate(std::function<void(const std::vector<BINARY::EnemyPosition>&)> callback);
        void setOnEnemyDestroy(std::function<void(int32_t)> callback);
        void setOnEnemyHit(std::function<void(int32_t, int32_t, uint8_t, int32_t, float, float)> callback);
        void setOnBossAnimationStart(std::function<void(int32_t)> callback);
        void setOnPlayerCollision(std::function<void(int32_t, int32_t, int32_t, float, float)> callback);
        void setOnPlayerDeath(std::function<void(int32_t, uint8_t, float, float)> callback);
        void setOnPlayerHats(std::function<void(const std::map<int, uint8_t>&)> callback);
        void setOnGameInfo(std::function<void(uint32_t, int32_t)> callback);
        void setOnLobbyList(std::function<void(const std::vector<BINARY::LobbyInfo>&)> callback);
        void setOnLobbyCreated(std::function<void(uint16_t)> callback);
        void setOnErrorHandler(std::function<void(BINARY::ErrorCode, const std::string&, uint64_t)> callback);
        void setOnFriendlyFireToggle(std::function<void(bool)> callback);
        void setOnPowerUpSpawn(std::function<void(int32_t, float, float, uint8_t)> callback);
        void setOnPowerUpCollect(std::function<void(int32_t, int32_t)> callback);
        void setOnPowerUpDespawn(std::function<void(int32_t)> callback);
        void setOnChargedMissileStart(std::function<void(int32_t, uint8_t)> callback);
        void setOnChargedMissileUpdate(std::function<void(int32_t, uint8_t)> callback);
        void setOnChargedMissileLaunch(std::function<void(int32_t)> callback);

        bool isConnected() const { return _connected; }
};
