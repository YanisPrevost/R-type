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

static const float MAP_WIDTH = 1920.0f;
static const float MAP_HEIGHT = 1080.0f;

class ServerCore {
    private:
        int _port;
        bool _is_debug_mode;
        std::atomic<bool> _running;
        std::unique_ptr<UdpSocket> _socket;
        std::unique_ptr<ClientManager> _client_manager;
        std::unique_ptr<MessageHandler> _message_handler;
        std::thread _broadcast_thread;
        bool _game_started = false;
        // ECS
        entt::registry _registry;

        void initialize();
        void initECS();
        void updateSystems(float deltaTime);
        void receiveAndProcess();
        void broadcastLoop();

    public:
        ServerCore(int port, bool debug_mode = false);
        ~ServerCore();
        void run();
        void stop();
        void resetGameStarted() { _game_started = false; }
        bool isGameStarted() const { return _game_started; }
};
