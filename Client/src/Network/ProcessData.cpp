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

void ManageData::processMessage(const uint8_t* data, size_t length)
{
    BINARY::MessageType msg_type = BINARY::BinaryProtocol::getMessageType(data, length);
    switch (msg_type) {
        case BINARY::MessageType::HELLO:
            handleHello();
            break;
        case BINARY::MessageType::ID:
            handleID(data, length);
            break;
        case BINARY::MessageType::PLAYER_COUNT:
            handlePlayerCount(data, length);
            break;
        case BINARY::MessageType::SHIPS:
            handleShips(data, length);
            break;
        case BINARY::MessageType::PLAYER_NAMES:
            handlePlayerNames(data, length);
            break;
        case BINARY::MessageType::PONG:
            handlePong(data, length);
            break;
        case BINARY::MessageType::CHAT_MESSAGE:
            handleChatMessage(data, length);
            break;
        case BINARY::MessageType::READY_PLAYERS:
            handleReadyPlayers(data, length);
            break;
        case BINARY::MessageType::GAME_START:
            handleGameStart(data, length);
            break;
        case BINARY::MessageType::CONNECTION_REFUSED:
            handleConnectionRefused();
            break;
        case BINARY::MessageType::MISSILE_SPAWN:
            handleMissileSpawn(data, length);
            break;
        case BINARY::MessageType::MISSILE_DISPAWN:
            handleMissileDispawn(data, length);
            break;
        case BINARY::MessageType::RES_LOBBY_LIST:
            handleResLobbyList(data, length);
            break;
        case BINARY::MessageType::RES_LOBBY_CREATED:
            handleResLobbyCreated(data, length);
            break;
        default:
            std::cout << "[CLIENT] Message inconnu" << std::endl;
            break;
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
    int32_t level = BINARY::BinaryProtocol::deserializeGameStart(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] GAME_START: Level " << level << std::endl;
    }
    if (_on_game_start) {
        _on_game_start(level);
    }
}

void ManageData::handleConnectionRefused()
{
    std::cout << "\n========================================" << std::endl;
    std::cout << "  CONNEXION IMPOSSIBLE" << std::endl;
    std::cout << "  Une partie est déjà en cours." << std::endl;
    std::cout << "  Veuillez réessayer plus tard." << std::endl;
    std::cout << "========================================\n" << std::endl;
}

void ManageData::handleMissileSpawn(const uint8_t* data, size_t length)
{
    auto spawnData = BINARY::BinaryProtocol::deserializeMissileSpawn(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] MISSILE_SPAWN: ID " << spawnData.id << " Type " << (int)spawnData.type << " at (" << spawnData.x << ", " << spawnData.y << ")" << std::endl;
    }
    if (_on_missile_spawn) {
        _on_missile_spawn(spawnData.id, spawnData.x, spawnData.y, spawnData.type, spawnData.vx);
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