/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ServerCore.cpp
*/

#include "../include/ServerCore.hpp"
#include <iostream>

ServerCore::ServerCore(int port, bool debug_mode)
    : _port(port), _is_debug_mode(debug_mode), _running(false)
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
}

void ServerCore::initECS()
{
    // Exemple : Création d'une entité de test (ex: un ennemi ou un obstacle)
    // auto entity = _registry.create();
    // _registry.emplace<Components::Position>(entity, 100.0f, 100.0f);
    // _registry.emplace<Components::Velocity>(entity, 1.0f, 0.0f);
    // _registry.emplace<Components::Enemy>(entity);

    std::cout << "[SERVER] ECS Initialisé." << std::endl;
}

void ServerCore::updateSystems(float deltaTime)
{
    (void)deltaTime; // Pour éviter les warnings si non utilisé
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
    std::cout << "[SERVER] En attente de connexions..." << std::endl;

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

        // Mise à jour de la logique ECS (Mouvement, Collisions, etc.)
        updateSystems(deltaTime);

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
    std::cout << "[SERVER] Serveur arrêté" << std::endl;
}
