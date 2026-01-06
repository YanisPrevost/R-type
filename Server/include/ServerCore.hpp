/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ServerCore.hpp
*/

#pragma once

#include <memory>
#include <thread>
#include <atomic>
#include <chrono>
#include "../../External/entt.hpp"
#include "../../Common/Components.hpp"
#include "Network/UdpSocket.hpp"
#include "Network/ClientManager.hpp"
#include "Network/MessageHandler.hpp"
#include "Gameplay/LevelManager.hpp"
#include "ServerConfig.hpp"
#include <mutex>

static std::mutex g_console_mutex;

class ServerCore {
    private:
        int _port;
        bool _is_debug_mode;
        std::atomic<bool> _running;
        std::unique_ptr<UdpSocket> _socket;
        std::unique_ptr<ClientManager> _client_manager;
        std::unique_ptr<MessageHandler> _message_handler;
        std::unique_ptr<Gameplay::LevelManager> _level_manager;
        std::thread _broadcast_thread;
        // ECS
        entt::registry _registry;
        std::shared_ptr<std::atomic<int>> _player_count_ref;
        std::shared_ptr<std::atomic<bool>> _game_started_ref;
        std::shared_ptr<std::atomic<bool>> _should_stop_ref;
        float _game_time;
        bool _friendly_fire_enabled;

        void initialize();
        void updateSystems(float deltaTime);
        void receiveAndProcess();
        void broadcastLoop();
        int getSocketFd() const;
        bool waitForNetworkActivity();
        void updateGameState(float deltaTime);
        void checkAndStartGame();
        void broadcastGameData(float deltaTime);

    public:
        ServerCore(uint16_t port, bool debug_mode = false,
            std::shared_ptr<std::atomic<int>> playerCount = nullptr,
            std::shared_ptr<std::atomic<bool>> gameStarted = nullptr,
            std::shared_ptr<std::atomic<bool>> shouldStop = nullptr);
        ~ServerCore();
        void run();
        void stop();
        void resetGameStarted();
        bool isGameStarted();
        float getGameTime() const { return _game_time; }
        bool isFriendlyFireEnabled() const { return _friendly_fire_enabled; }
        void setFriendlyFire(bool enabled) { _friendly_fire_enabled = enabled; }
};
