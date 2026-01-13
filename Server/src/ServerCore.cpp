/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ServerCore.cpp
*/

#include "../include/ServerCore.hpp"
#include "../include/ECS/Systems.hpp"
#include "../include/Gameplay/LevelManager.hpp"
#include "../include/ECS/EntityFactory.hpp"
#include <iostream>

ServerCore::ServerCore(uint16_t port, bool debug_mode,
    std::shared_ptr<std::atomic<int>> playerCount,
    std::shared_ptr<std::atomic<bool>> gameStarted,
    std::shared_ptr<std::atomic<bool>> shouldStop)
    : _port(port), _is_debug_mode(debug_mode), _running(false),
      _player_count_ref(playerCount), _game_started_ref(gameStarted),
      _should_stop_ref(shouldStop), _game_time(0.0f), _friendly_fire_enabled(false)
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
    _level_manager = std::make_unique<Gameplay::LevelManager>();
}

int ServerCore::getSocketFd() const
{
    return _socket->getSocket();
}

bool ServerCore::waitForNetworkActivity()
{
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(getSocketFd(), &readfds);
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 100000;
    int activity = select(getSocketFd() + 1, &readfds, nullptr, nullptr, &tv);
    if (activity < 0 && _running) {
        return false;
    }
    return activity > 0 && FD_ISSET(getSocketFd(), &readfds);
}

void ServerCore::updateSystems(float deltaTime)
{
    _message_handler->updateChargeStates(_game_time);
    auto destroyCallback = [this](int32_t id) { _message_handler->getBroadcaster()->broadcastEnemyDestroy(id); };
    Systems::UpdatePowerUpEffects(_registry, _game_time);
    Systems::CollisionDetection(_registry,
        [this](const BINARY::EnemyHitData& hit) { _message_handler->getBroadcaster()->broadcastEnemyHit(hit); },
        [this](const BINARY::PlayerCollisionData& collision) { _message_handler->getBroadcaster()->broadcastPlayerCollision(collision); },
        [this](const BINARY::PlayerDeathData& death) { _message_handler->getBroadcaster()->broadcastPlayerDeath(death); },
        [this](int32_t missile_id) { _message_handler->getBroadcaster()->broadcastMissileDispawn(missile_id); },
        [this, destroyCallback](entt::entity entity) {_level_manager->getCurrentLevel()->onEnemyKilled(entity, _registry, destroyCallback); },
        [this, destroyCallback](int32_t powerup_id, int32_t player_id, uint8_t powerup_type) {
            _message_handler->getBroadcaster()->broadcastPowerUpCollect(powerup_id, player_id);
            _message_handler->getBroadcaster()->broadcastPowerUpDespawn(powerup_id);
            auto destroyEnemyCallback = [this](int32_t id) { _message_handler->getBroadcaster()->broadcastEnemyDestroy(id); };
            auto enemyKilledCallback = [this, destroyCallback](entt::entity entity) { _level_manager->getCurrentLevel()->onEnemyKilled(entity, _registry, destroyCallback); };
            Systems::ApplyPowerUpEffect(_registry, player_id, static_cast<Components::PowerUpType>(powerup_type), _game_time, destroyEnemyCallback, enemyKilledCallback);
        },
        _friendly_fire_enabled
    );
    // mouvement
    auto dead_entities = Systems::Movement(_registry, deltaTime);
    for (auto entity : dead_entities) {
        if (_registry.any_of<Components::Missile>(entity)) {
            int32_t missile_id = _message_handler->getMissileId(entity);
            if (missile_id != -1) {
                // Vérifier si c'est un laser pour ne pas envoyer de despawn
                if (auto missile_type = _registry.try_get<Components::Missile_type>(entity)) {
                    if (missile_type->type == Components::M_Type::Laser) {
                        _message_handler->removeMissileIdMapping(entity);
                        _registry.destroy(entity);
                        continue;
                    }
                }
                _message_handler->getBroadcaster()->broadcastMissileDispawn(missile_id);
                _message_handler->removeMissileIdMapping(entity);
            }
        } else if (_registry.any_of<Components::Enemy>(entity)) {
            auto& netId = _registry.get<Components::NetworkId>(entity);
            _message_handler->getBroadcaster()->broadcastEnemyDestroy(netId.id);
            if (_level_manager && _level_manager->getCurrentLevel()) {
                _level_manager->getCurrentLevel()->onEnemyKilled(entity, _registry, destroyCallback);
            }
        }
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
        if (_should_stop_ref && _should_stop_ref->load()) {
            stop();
            break;
        }
        if (waitForNetworkActivity()) {
            receiveAndProcess();
        }
    }
}

void ServerCore::broadcastLoop()
{
    const auto interval = ServerConfig::TICK_INTERVAL_MS;
    auto lastTime = std::chrono::steady_clock::now();

    while (_running) {
        if (_should_stop_ref && _should_stop_ref->load())
            break;
        auto start = std::chrono::steady_clock::now();

        std::chrono::duration<float> diff = start - lastTime;
        float deltaTime = diff.count();
        lastTime = start;

        updateGameState(deltaTime);
        checkAndStartGame();
        broadcastGameData(deltaTime);

        auto end = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
        if (elapsed < interval) {
            std::this_thread::sleep_for(interval - elapsed);
        }
    }
}

void ServerCore::updateGameState(float deltaTime)
{
    _game_time += deltaTime;
    updateSystems(deltaTime);
    _client_manager->checkClientTimeouts();

    if (_level_manager && _level_manager->isLevelActive()) {
        int playerCount = _client_manager->getClientCount();
        auto EnemiesCallback = [this](int32_t id, float x, float y, uint8_t type) { _message_handler->getBroadcaster()->broadcastEnemySpawn(id, x, y, type); };
        auto bossAnimCallback = [this](int32_t boss_id) { _message_handler->getBroadcaster()->broadcastBossAnimationStart(boss_id); };
        auto destroyCallback = [this](int32_t id) { _message_handler->getBroadcaster()->broadcastEnemyDestroy(id); };
        auto powerUpCallback = [this](int32_t id, float x, float y, uint8_t type) { _message_handler->getBroadcaster()->broadcastPowerUpSpawn(id, x, y, type); };
        auto despawnCallback = [this](int32_t id) { _message_handler->getBroadcaster()->broadcastPowerUpDespawn(id); };
        _level_manager->setPlayerCount(playerCount);
        _level_manager->update(_registry, deltaTime, EnemiesCallback, bossAnimCallback, destroyCallback, powerUpCallback, despawnCallback);
    }
    if (_player_count_ref) {
        int count = _client_manager->getClientCount();
        _player_count_ref->store(count);
        if (_is_debug_mode && count == 0 && _game_started_ref && _game_started_ref->load()) {
            std::lock_guard<std::mutex> lock(g_console_mutex);
        }
    }
}

void ServerCore::checkAndStartGame()
{
    bool gameStarted = _game_started_ref ? _game_started_ref->load() : false;
    if (!gameStarted && _client_manager->getClientCount() > 0 && _client_manager->areAllPlayersReady()) {
        if (_game_started_ref) {
            _game_started_ref->store(true);
        }
        _level_manager->loadLevel();
        _level_manager->startLevel();
        _message_handler->getBroadcaster()->broadcastGameStart();
        {
            std::lock_guard<std::mutex> lock(g_console_mutex);
            std::cout << "[SERVER " << _port << "] La partie commence !" << std::endl;
        }
    }
}

void ServerCore::broadcastGameData(float deltaTime)
{
    if (_client_manager->getClientCount() > 0) {
        _message_handler->getBroadcaster()->broadcastShipPositions();
        if (_level_manager && _level_manager->isLevelActive()) {
            // move enemies
            Systems::EnemyMovement(_registry, ServerConfig::TICK_INTERVAL_MS.count() / 1000.0f);
            // enemy shooting
            if (_message_handler) {
                _level_manager->updateEnemyShooting(_registry, deltaTime,[this](entt::entity missile) {
                    _message_handler->registerMissileEntity(missile);
                });
            }
            _message_handler->getBroadcaster()->broadcastEnemyPositions();
            auto gameInfo = _level_manager->getGameInfo();
            _message_handler->getBroadcaster()->broadcastGameInfo(gameInfo);
        }
    }
}

void ServerCore::stop()
{
    if (!_running)
        return;
    _running = false;
    {
        std::lock_guard<std::mutex> lock(g_console_mutex);
        std::cout << "[SERVER " << _port << "] Serveur arrêté" << std::endl;
    }
}

void ServerCore::resetGameStarted()
 {
    if (_game_started_ref)
        _game_started_ref->store(false);
}

bool ServerCore::isGameStarted()
{
    if (_game_started_ref)
        return _game_started_ref->load();
    return false;
}