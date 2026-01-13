/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ManageClient.hpp
*/

#pragma once

#include <string>
#include <cstring>
#include <iostream>
#include <thread>
#include <atomic>
#include <memory>
#include <vector>
#include <cstdint>
#include "UdpNetworkManager.hpp"
#include "ManageData.hpp"

#define BUFFER_SIZE 1024

class ManageClient {
    private:
        std::unique_ptr<UdpNetworkManager> _network_manager;
        std::string _server_ip;
        int _server_port;
        std::atomic<bool> _running;
        std::atomic<bool> _connected;
        std::thread _network_thread;
        int _client_id;
        bool _is_debug_mode;
        std::unique_ptr<ManageData> _data_manager;

        void networkLoop();
        void receiveData();

    public:
        ManageClient(bool debug_mode = false);
        ~ManageClient();
        void connectToServer(const std::string& ip, int port);
        void sendBinaryMessage(const std::vector<uint8_t>& data);
        void sendPing();
        void sendChatMessage(const std::string& message);
        void sendReady(bool ready);
        void sendPlayerHats(const std::map<int, uint8_t>& hats);
        void sendFriendlyFireToggle(bool enabled);
        void stop();
        bool isConnected() const { return _connected; }
        int getClientId() const { return _client_id; }
        float getPacketLoss() const { return _data_manager->getPacketLoss(); }
        float getPing() const { return _data_manager->getPing(); }
        // Callbacks for updating game state
        void setPlayerCountCallback(std::function<void(int)> callback);
        void setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback);
        void setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback);
        void setChatMessageCallback(std::function<void(const std::string&)> callback);
        void setReadyStatesCallback(std::function<void(const std::map<int, bool>&)> callback);
        void setGameStartCallback(std::function<void()> callback);
        void setConnectionRefusedCallback(std::function<void()> callback);
        void setOnMissileSpawn(std::function<void(int32_t, float, float, int, float, uint8_t)> callback);
        void setOnMissileDispawn(std::function<void(int32_t)> callback);
        void setOnLobbyList(std::function<void(const std::vector<BINARY::LobbyInfo>&)> callback);
        void setOnLobbyCreated(std::function<void(uint16_t)> callback);
        void setOnEnemySpawn(std::function<void(int32_t, float, float, uint8_t)> callback);
        void setOnEnemyUpdate(std::function<void(const std::vector<BINARY::EnemyPosition>&)> callback);
        void setOnEnemyDestroy(std::function<void(int32_t)> callback);
        void setOnEnemyHit(std::function<void(int32_t, int32_t, uint8_t, int32_t, float, float)> callback);
        void setOnBossAnimationStart(std::function<void(int32_t)> callback);
        void setOnPlayerCollision(std::function<void(int32_t, int32_t, int32_t, float, float)> callback);
        void setOnPlayerDeath(std::function<void(int32_t, uint8_t, float, float)> callback);
        void setOnPlayerHats(std::function<void(const std::map<int, uint8_t>&)> callback);
        void setOnGameInfo(std::function<void(uint32_t, int32_t)> callback);
        void setOnErrorHandler(std::function<void(BINARY::ErrorCode, const std::string&, uint64_t)> callback);
        void setOnFriendlyFireToggle(std::function<void(bool)> callback);
        void setOnPowerUpSpawn(std::function<void(int32_t, float, float, uint8_t)> callback);
        void setOnPowerUpCollect(std::function<void(int32_t, int32_t)> callback);
        void setOnPowerUpDespawn(std::function<void(int32_t)> callback);
        void setOnChargedMissileStart(std::function<void(int32_t, uint8_t)> callback);
        void setOnChargedMissileUpdate(std::function<void(int32_t, uint8_t)> callback);
        void setOnChargedMissileLaunch(std::function<void(int32_t)> callback);

        // Lobby methods
        void requestLobbyList();
        void requestCreateLobby(const std::string& name);
};
