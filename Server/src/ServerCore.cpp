/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ServerCore.cpp
*/

#include "../include/ServerCore.hpp"
#include "../include/ECS/Systems.hpp"
#include <iostream>

ServerCore::ServerCore(uint16_t port, bool debug_mode, std::shared_ptr<std::atomic<int>> playerCount, std::shared_ptr<std::atomic<bool>> gameStarted)
    : _port(port), _is_debug_mode(debug_mode), _running(false), _player_count_ref(playerCount), _game_started_ref(gameStarted)
{
    initialize();
}

ServerCore::~ServerCore()
{
    stop();
    if (_broadcast_thread.joinable()) {
        _broadcast_thread.join();
    }
}

void ServerCore::initialize()
{
    _socket = std::make_unique<UdpSocket>(_port, _is_debug_mode);
    _socket->bind();

    _client_manager = std::make_unique<ClientManager>(_registry);
    _message_handler = std::make_unique<MessageHandler>(*_client_manager, *_socket, _registry, _is_debug_mode);
    _message_handler->setServerCore(this);
}

void ServerCore::updateSystems(float deltaTime)
{
    auto dead_entities = Systems::Movement(_registry, deltaTime);
    for (auto entity : dead_entities) {
        _message_handler->broadcastMissileDispawn(static_cast<int32_t>(entity));
        _registry.destroy(entity);
    }
}

void ServerCore::receiveAndProcess()
{
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    ssize_t bytes_received = _socket->receiveFrom(buffer, BUFFER_SIZE, client_addr, addr_len);
    if (bytes_received > 0) {
        int client_id = _client_manager->findOrCreateClient(client_addr);
        _message_handler->processMessage(reinterpret_cast<const uint8_t*>(buffer), bytes_received, client_id, client_addr, addr_len);
    }
}

void ServerCore::run()
{
    _running = true;
    {
        std::lock_guard<std::mutex> lock(g_console_mutex);
        std::cout << "[SERVER " << _port << "] En attente de connexions..." << std::endl;
    }

    _broadcast_thread = std::thread(&ServerCore::broadcastLoop, this);

    while (_running) {
        receiveAndProcess();
    }
}

void ServerCore::broadcastLoop()
{
    const std::chrono::milliseconds interval(33); // (~30Hz)
    auto lastTime = std::chrono::steady_clock::now();

    while (_running) {
        auto start = std::chrono::steady_clock::now();

        // Calcul du Delta Time en secondes
        std::chrono::duration<float> diff = start - lastTime;
        float deltaTime = diff.count();
        lastTime = start;

        // Mise à jour de la logique ECS
        updateSystems(deltaTime);

        if (_player_count_ref) {
            _player_count_ref->store(_client_manager->getClientCount());
        }

        if (!_game_started && _client_manager->getClientCount() > 0 && _client_manager->areAllPlayersReady()) {
            _game_started = true;
            if (_game_started_ref) {
                _game_started_ref->store(true);
            }
            _message_handler->broadcastGameStart(1);
            {
                std::lock_guard<std::mutex> lock(g_console_mutex);
                std::cout << "[SERVER " << _port << "] La partie commence !" << std::endl;
            }
        }

        if (_client_manager->getClientCount() > 0) {
            _message_handler->broadcastShipPositions();
            // Autre broadcasts en boucle ici si nécessaire
        }
        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        if (elapsed < interval) {
            std::this_thread::sleep_for(interval - elapsed);
        }
    }
}

void ServerCore::stop()
{
    _running = false;
    {
        std::lock_guard<std::mutex> lock(g_console_mutex);
        std::cout << "[SERVER " << _port << "] Serveur arrêté" << std::endl;
    }
}

void ServerCore::resetGameStarted()
 {
    _game_started = false;
    if (_game_started_ref)
        _game_started_ref->store(false);
}
