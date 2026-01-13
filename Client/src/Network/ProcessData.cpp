/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** ProcessData.cpp
*/

#include "../../include/Network/ManageData.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <chrono>

void ManageData::initializeHandlers()
{
    _message_handlers[BINARY::MessageType::HELLO] = makeSimpleHandler([this]() { handleHello(); });
    _message_handlers[BINARY::MessageType::ID] = makeDataHandler([this](auto* data, auto len) { handleID(data, len); });
    _message_handlers[BINARY::MessageType::PLAYER_COUNT] = makeDataHandler([this](auto* data, auto len) { handlePlayerCount(data, len); });
    _message_handlers[BINARY::MessageType::SHIPS] = makeDataHandler([this](auto* data, auto len) { handleShips(data, len); });
    _message_handlers[BINARY::MessageType::PLAYER_NAMES] = makeDataHandler([this](auto* data, auto len) { handlePlayerNames(data, len); });
    _message_handlers[BINARY::MessageType::PONG] = makeDataHandler([this](auto* data, auto len) { handlePong(data, len); });
    _message_handlers[BINARY::MessageType::CHAT_MESSAGE] = makeDataHandler([this](auto* data, auto len) { handleChatMessage(data, len); });
    _message_handlers[BINARY::MessageType::READY_PLAYERS] = makeDataHandler([this](auto* data, auto len) { handleReadyPlayers(data, len); });
    _message_handlers[BINARY::MessageType::GAME_START] = makeDataHandler([this](auto* data, auto len) { handleGameStart(data, len); });
    _message_handlers[BINARY::MessageType::CONNECTION_REFUSED] = makeSimpleHandler([this]() { handleConnectionRefused(); });
    _message_handlers[BINARY::MessageType::MISSILE_SPAWN] = makeDataHandler([this](auto* data, auto len) { handleMissileSpawn(data, len); });
    _message_handlers[BINARY::MessageType::MISSILE_DISPAWN] = makeDataHandler([this](auto* data, auto len) { handleMissileDispawn(data, len); });
    _message_handlers[BINARY::MessageType::ENEMY_SPAWN] = makeDataHandler([this](auto* data, auto len) { handleEnemySpawn(data, len); });
    _message_handlers[BINARY::MessageType::ENEMY_UPDATE] = makeDataHandler([this](auto* data, auto len) { handleEnemyUpdate(data, len); });
    _message_handlers[BINARY::MessageType::ENEMY_DESTROY] = makeDataHandler([this](auto* data, auto len) { handleEnemyDestroy(data, len); });
    _message_handlers[BINARY::MessageType::ENEMY_HIT] = makeDataHandler([this](auto* data, auto len) { handleEnemyHit(data, len); });
    _message_handlers[BINARY::MessageType::BOSS_ANIMATION_START] = makeDataHandler([this](auto* data, auto len) { handleBossAnimationStart(data, len); });
    _message_handlers[BINARY::MessageType::PLAYER_COLLISION] = makeDataHandler([this](auto* data, auto len) { handlePlayerCollision(data, len); });
    _message_handlers[BINARY::MessageType::PLAYER_DEATH] = makeDataHandler([this](auto* data, auto len) { handlePlayerDeath(data, len); });
    _message_handlers[BINARY::MessageType::PLAYER_HATS] = makeDataHandler([this](auto* data, auto len) { handlePlayerHats(data, len); });
    _message_handlers[BINARY::MessageType::GAME_INFO] = makeDataHandler([this](auto* data, auto len) { handleGameInfo(data, len); });
    _message_handlers[BINARY::MessageType::RES_LOBBY_LIST] = makeDataHandler([this](auto* data, auto len) { handleResLobbyList(data, len); });
    _message_handlers[BINARY::MessageType::RES_LOBBY_CREATED] = makeDataHandler([this](auto* data, auto len) { handleResLobbyCreated(data, len); });
    _message_handlers[BINARY::MessageType::ERROR_HANDLER] = makeDataHandler([this](auto* data, auto len) { handleErrorHandler(data, len); });
    _message_handlers[BINARY::MessageType::FRIENDLY_FIRE_TOGGLE] = makeDataHandler([this](auto* data, auto len) { handleFriendlyFireToggle(data, len); });
    _message_handlers[BINARY::MessageType::POWERUP_SPAWN] = makeDataHandler([this](auto* data, auto len) { handlePowerUpSpawn(data, len); });
    _message_handlers[BINARY::MessageType::POWERUP_COLLECT] = makeDataHandler([this](auto* data, auto len) { handlePowerUpCollect(data, len); });
    _message_handlers[BINARY::MessageType::POWERUP_DESPAWN] = makeDataHandler([this](auto* data, auto len) { handlePowerUpDespawn(data, len); });
    _message_handlers[BINARY::MessageType::CHARGED_MISSILE_START] = makeDataHandler([this](auto* data, auto len) { handleChargedMissileStart(data, len); });
    _message_handlers[BINARY::MessageType::CHARGED_MISSILE_UPDATE] = makeDataHandler([this](auto* data, auto len) { handleChargedMissileUpdate(data, len); });
    _message_handlers[BINARY::MessageType::CHARGED_MISSILE_LAUNCH] = makeDataHandler([this](auto* data, auto len) { handleChargedMissileLaunch(data, len); });
}

void ManageData::processMessage(const uint8_t* data, size_t length)
{
    try {
        BINARY::MessageType msg_type = BINARY::BinaryProtocol::getMessageType(data, length);

        auto it = _message_handlers.find(msg_type);
        if (it != _message_handlers.end()) {
            it->second(data, length);
        } else if (_is_debug_mode) {
            std::cout << "[CLIENT] Message inconnu: " << static_cast<int>(msg_type) << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "[CLIENT] Erreur lors du traitement du message: " << e.what() << std::endl;
    }
}

void ManageData::handleHello()
{
    _connected = true;
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Connecté au serveur" << std::endl;
    }
}

void ManageData::handleID(const uint8_t* data, size_t length)
{
    int32_t client_id = BINARY::BinaryProtocol::deserializeID(data, length);
    _client_id = client_id;
    if (_is_debug_mode) {
        std::cout << "[CLIENT] ID reçu: " << client_id << std::endl;
    }
}

void ManageData::handlePlayerCount(const uint8_t* data, size_t length)
{
    int32_t player_count = BINARY::BinaryProtocol::deserializePlayerCount(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] Nombre de joueurs: " << player_count << std::endl;
    }
    if (_on_player_count_update) {
        _on_player_count_update(player_count);
    }
}

void ManageData::handleShips(const uint8_t* data, size_t length)
{
    auto result = BINARY::BinaryProtocol::deserializeShips(data, length);
    uint32_t sequence_id = result.first;
    std::vector<BINARY::ShipPosition>& ships = result.second;

    if (sequence_id < _last_sequence_id) { return; }

    if (_last_sequence_id != 0 && sequence_id > _last_sequence_id + 1) {
        _packets_lost += (sequence_id - _last_sequence_id - 1);
    }
    _last_sequence_id = sequence_id;
    _total_packets_received++;

    std::map<int, ShipData> ships_map;

    for (const auto& ship : ships) {
        ShipData ship_data;
        ship_data.client_id = ship.client_id;
        ship_data.x = ship.x;
        ship_data.y = ship.y;
        ships_map[ship.client_id] = ship_data;
    }
    if (_on_ships_update) {
        _on_ships_update(ships_map);
    }
}

void ManageData::handlePlayerNames(const uint8_t* data, size_t length)
{
    std::vector<BINARY::PlayerName> players = BINARY::BinaryProtocol::deserializePlayerNames(data, length);
    std::map<int, std::string> names_map;

    for (const auto& player : players) {
        names_map[player.client_id] = player.name;
    }
    if (_is_debug_mode && !players.empty()) {
        std::cout << "[CLIENT] PLAYER_NAMES: ";
        for (const auto& player : players) {
            std::cout << "player" << player.client_id << ":\"" << player.name << "\" ";
        }
        std::cout << std::endl;
    }
    if (_on_player_names_update) {
        _on_player_names_update(names_map);
    }
}

void ManageData::handlePong(const uint8_t* data, size_t length)
{
    uint64_t timestamp = BINARY::BinaryProtocol::deserializePingPong(data, length);
    auto now = std::chrono::system_clock::now().time_since_epoch();
    uint64_t current_time = std::chrono::duration_cast<std::chrono::milliseconds>(now).count();

    if (current_time >= timestamp) {
        _ping = static_cast<float>(current_time - timestamp);
    }
}

void ManageData::handleChatMessage(const uint8_t* data, size_t length)
{
    std::string message = BINARY::BinaryProtocol::deserializeChatMessage(data, length);

    if (_is_debug_mode) {
        std::cout << "[CHAT] " << message << std::endl;
    }

    if (_on_chat_message) {
        _on_chat_message(message);
    }
}

void ManageData::handleReadyPlayers(const uint8_t* data, size_t length)
{
    std::vector<BINARY::PlayerReadyState> players = BINARY::BinaryProtocol::deserializeReadyPlayers(data, length);
    std::map<int, bool> ready_states;

    for (const auto& player : players) {
        ready_states[player.client_id] = player.ready;
    }

    if (_is_debug_mode && !players.empty()) {
        std::cout << "[CLIENT] READY_PLAYERS: ";
        for (const auto& player : players) {
            std::cout << "player" << player.client_id << ":" << (player.ready ? "ready" : "not_ready") << " ";
        }
        std::cout << std::endl;
    }

    if (_on_ready_states_update) {
        _on_ready_states_update(ready_states);
    }
}
void ManageData::handleGameStart(const uint8_t* data, size_t length)
{
    BINARY::BinaryProtocol::deserializeGameStart(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] GAME_START: Infinite Mode" << std::endl;
    }
    if (_on_game_start) {
        _on_game_start();
    }
}

void ManageData::handleConnectionRefused()
{
    std::cout << "\n========================================" << std::endl;
    std::cout << "  CONNEXION IMPOSSIBLE" << std::endl;
    std::cout << "  Une partie est déjà en cours." << std::endl;
    std::cout << "  Veuillez réessayer plus tard." << std::endl;
    std::cout << "========================================\n" << std::endl;
    if (_on_connection_refused) {
        _on_connection_refused();
    }
}

void ManageData::handleMissileSpawn(const uint8_t* data, size_t length)
{
    auto spawnData = BINARY::BinaryProtocol::deserializeMissileSpawn(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] MISSILE_SPAWN: ID " << spawnData.id << " Type " << (int)spawnData.type << " at (" << spawnData.x << ", " << spawnData.y << ")" << std::endl;
    }
    if (_on_missile_spawn) {
        _on_missile_spawn(spawnData.id, spawnData.x, spawnData.y, spawnData.type, spawnData.vx, spawnData.charge_level);
    }
}

void ManageData::handleMissileDispawn(const uint8_t* data, size_t length)
{
    int32_t id = BINARY::BinaryProtocol::deserializeMissileDispawn(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] MISSILE_DISPAWN: ID " << id << std::endl;
    }
    if (_on_missile_dispawn) {
        _on_missile_dispawn(id);
    }
}

void ManageData::handleEnemySpawn(const uint8_t* data, size_t length)
{
    auto spawnData = BINARY::BinaryProtocol::deserializeEnemySpawn(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] ENEMY_SPAWN: ID " << spawnData.id << " Type " << (int)spawnData.type << " at (" << spawnData.x << ", " << spawnData.y << ")" << std::endl;
    }
    if (_on_enemy_spawn) {
        _on_enemy_spawn(spawnData.id, spawnData.x, spawnData.y, spawnData.type);
    }
}

void ManageData::handleEnemyUpdate(const uint8_t* data, size_t length)
{
    auto enemies = BINARY::BinaryProtocol::deserializeEnemyUpdate(data, length);

    if (_on_enemy_update) {
        _on_enemy_update(enemies);
    }
}

void ManageData::handleEnemyDestroy(const uint8_t* data, size_t length)
{
    int32_t id = BINARY::BinaryProtocol::deserializeEnemyDestroy(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] ENEMY_DESTROY: ID " << id << std::endl;
    }
    if (_on_enemy_destroy) {
        _on_enemy_destroy(id);
    }
}

void ManageData::handleEnemyHit(const uint8_t* data, size_t length)
{
    auto hitData = BINARY::BinaryProtocol::deserializeEnemyHit(data, length);

    if (_on_enemy_hit) {
        _on_enemy_hit(hitData.enemy_id, hitData.missile_id, hitData.missile_type, hitData.remaining_hp, hitData.x, hitData.y);
    }
}

void ManageData::handlePlayerCollision(const uint8_t* data, size_t length)
{
    auto collision = BINARY::BinaryProtocol::deserializePlayerCollision(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] PLAYER_COLLISION: Player " << collision.player_id
            << " collided with enemy " << collision.enemy_id
            << ", Damage: " << collision.damage
            << ", HP remaining: " << collision.remaining_hp << std::endl;
    }
    if (_on_player_collision) {
        _on_player_collision(collision.player_id, collision.damage, collision.remaining_hp, collision.x, collision.y);
    }
}

void ManageData::handleBossAnimationStart(const uint8_t* data, size_t length)
{
    int32_t boss_id = BINARY::BinaryProtocol::deserializeBossAnimationStart(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] BOSS_ANIMATION_START: Boss " << boss_id << " animation started!" << std::endl;
    }
    if (_on_boss_animation_start) {
        _on_boss_animation_start(boss_id);
    }
}

void ManageData::handlePlayerDeath(const uint8_t* data, size_t length)
{
    auto death = BINARY::BinaryProtocol::deserializePlayerDeath(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] PLAYER_DEATH: Player " << death.player_id
            << " died by missile type " << static_cast<int>(death.missile_type) << "!" << std::endl;
    }
    if (_on_player_death) {
        _on_player_death(death.player_id, death.missile_type, death.x, death.y);
    }
}

void ManageData::handlePlayerHats(const uint8_t* data, size_t length)
{
    auto hats = BINARY::BinaryProtocol::deserializePlayerHats(data, length);
    std::map<int, uint8_t> hats_map;

    for (const auto& hat : hats) {
        hats_map[hat.player_id] = hat.hat_id;
    }

    if (_is_debug_mode && !hats.empty()) {
        std::cout << "[CLIENT] PLAYER_HATS: ";
        for (const auto& hat : hats) {
            std::cout << "player" << hat.player_id << ":hat" << static_cast<int>(hat.hat_id) << " ";
        }
        std::cout << std::endl;
    }
    if (_on_player_hats) {
        _on_player_hats(hats_map);
    }
}

void ManageData::handleGameInfo(const uint8_t* data, size_t length)
{
    auto info = BINARY::BinaryProtocol::deserializeGameInfo(data, length);

    if (_on_game_info) {
        _on_game_info(info.elapsed_time, info.enemies_killed);
    }
}

void ManageData::handleResLobbyList(const uint8_t* data, size_t length)
{
    auto lobbies = BINARY::BinaryProtocol::deserializeResLobbyList(data, length);
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Received Lobby List: " << lobbies.size() << " lobbies." << std::endl;
        for (const auto& l : lobbies) {
            std::cout << " - Lobby: '" << l.name << "' Port: " << l.port << " Players: " << (int)l.currentPlayers << std::endl;
        }
    }
    if (_on_lobby_list) {
        _on_lobby_list(lobbies);
    }
}

void ManageData::handleResLobbyCreated(const uint8_t* data, size_t length)
{
    uint16_t port = BINARY::BinaryProtocol::deserializeResLobbyCreated(data, length);
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Lobby Created on port: " << port << std::endl;
    }
    if (_on_lobby_created) {
        _on_lobby_created(port);
    }
}

void ManageData::handleErrorHandler(const uint8_t* data, size_t length)
{
    auto error = BINARY::BinaryProtocol::deserializeErrorHandler(data, length);

    std::string error_type;
    switch (error.error_code) {
        case BINARY::ErrorCode::PACKET_LOSS:
            error_type = "PERTE DE PAQUETS";
            break;
        case BINARY::ErrorCode::SERVER_CRASH:
            error_type = "CRASH SERVEUR";
            _connected = false;
            break;
        case BINARY::ErrorCode::CONNECTION_TIMEOUT:
            error_type = "TIMEOUT DE CONNEXION";
            _connected = false;
            break;
        case BINARY::ErrorCode::INVALID_PACKET:
            error_type = "PAQUET INVALIDE";
            break;
        case BINARY::ErrorCode::SERVER_FULL:
            error_type = "SERVEUR PLEIN";
            _connected = false;
            break;
        case BINARY::ErrorCode::GAME_ERROR:
            error_type = "ERREUR DE JEU";
            break;
        case BINARY::ErrorCode::NETWORK_ERROR:
            error_type = "ERREUR RÉSEAU";
            break;
        case BINARY::ErrorCode::AUTHENTICATION_FAILED:
            error_type = "ÉCHEC D'AUTHENTIFICATION";
            _connected = false;
            break;
        case BINARY::ErrorCode::VERSION_MISMATCH:
            error_type = "VERSION INCOMPATIBLE";
            _connected = false;
            break;
        case BINARY::ErrorCode::UNKNOWN_ERROR:
        default:
            error_type = "ERREUR INCONNUE";
            break;
    }

    std::cout << "\n========================================" << std::endl;
    std::cout << "  ⚠️  ERREUR SERVEUR" << std::endl;
    std::cout << "  Type: " << error_type << std::endl;
    std::cout << "  Code: 0x" << std::hex << static_cast<uint16_t>(error.error_code) << std::dec << std::endl;
    std::cout << "  Message: " << error.error_message << std::endl;
    std::cout << "  Timestamp: " << error.timestamp << std::endl;
    std::cout << "========================================\n" << std::endl;

    if (_on_error_handler) {
        _on_error_handler(error.error_code, error.error_message, error.timestamp);
    }

    if (error.error_code == BINARY::ErrorCode::SERVER_CRASH) {
        std::cout << "[CLIENT] Déconnexion due au crash du serveur..." << std::endl;
    } else if (error.error_code == BINARY::ErrorCode::CONNECTION_TIMEOUT) {
        std::cout << "[CLIENT] Connexion perdue (timeout)..." << std::endl;
    } else if (error.error_code == BINARY::ErrorCode::PACKET_LOSS) {
        std::cout << "[CLIENT] Perte de paquets détectée. Latence possible." << std::endl;
    }
}

void ManageData::handleFriendlyFireToggle(const uint8_t* data, size_t length)
{
    bool enabled = BINARY::BinaryProtocol::deserializeFriendlyFireToggle(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] Friendly fire toggle received: " << (enabled ? "enabled" : "disabled") << std::endl;
    }

    if (_on_friendly_fire_toggle) {
        _on_friendly_fire_toggle(enabled);
    }
}
void ManageData::handlePowerUpSpawn(const uint8_t* data, size_t length)
{
    BINARY::PowerUpSpawnData spawnData = BINARY::BinaryProtocol::deserializePowerUpSpawn(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] POWERUP_SPAWN: ID " << spawnData.id 
                  << " Type " << (int)spawnData.type 
                  << " at (" << spawnData.x << ", " << spawnData.y << ")" << std::endl;
    }

    if (_on_powerup_spawn) {
        _on_powerup_spawn(spawnData.id, spawnData.x, spawnData.y, spawnData.type);
    }
}

void ManageData::handlePowerUpCollect(const uint8_t* data, size_t length)
{
    BINARY::PowerUpCollectData collectData = BINARY::BinaryProtocol::deserializePowerUpCollect(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] POWERUP_COLLECT: PowerUp ID " << collectData.powerup_id 
                  << " collected by Player " << collectData.player_id << std::endl;
    }

    if (_on_powerup_collect) {
        _on_powerup_collect(collectData.powerup_id, collectData.player_id);
    }
}

void ManageData::handlePowerUpDespawn(const uint8_t* data, size_t length)
{
    int32_t id = BINARY::BinaryProtocol::deserializePowerUpDespawn(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] POWERUP_DESPAWN: ID " << id << std::endl;
    }

    if (_on_powerup_despawn) {
        _on_powerup_despawn(id);
    }
}

void ManageData::handleChargedMissileStart(const uint8_t* data, size_t length)
{
    auto startData = BINARY::BinaryProtocol::deserializeChargedMissileStart(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] CHARGED_MISSILE_START: Player " << startData.player_id << " Level " << (int)startData.charge_level << std::endl;
    }
    if (_on_charged_missile_start) {
        _on_charged_missile_start(startData.player_id, startData.charge_level);
    }
}

void ManageData::handleChargedMissileUpdate(const uint8_t* data, size_t length)
{
    auto updateData = BINARY::BinaryProtocol::deserializeChargedMissileStart(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] CHARGED_MISSILE_UPDATE: Player " << updateData.player_id << " Level " << (int)updateData.charge_level << std::endl;
    }
    if (_on_charged_missile_update) {
        _on_charged_missile_update(updateData.player_id, updateData.charge_level);
    }
}

void ManageData::handleChargedMissileLaunch(const uint8_t* data, size_t length)
{
    auto launchData = BINARY::BinaryProtocol::deserializeChargedMissileLaunch(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] CHARGED_MISSILE_LAUNCH: Player " << launchData.player_id << " Level " << (int)launchData.charge_level << std::endl;
    }
    if (_on_charged_missile_launch) {
        _on_charged_missile_launch(launchData.player_id);
    }
}
