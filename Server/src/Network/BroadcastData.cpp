/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** BroadcastData.cpp
*/

#include "../../include/Network/MessageHandler.hpp"

void MessageHandler::broadcastToAll(const std::vector<uint8_t>& data)
{
    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            _socket.sendTo(reinterpret_cast<const char*>(data.data()), data.size(), client.address, client.addr_len);
        }
    }
}

void MessageHandler::broadcastPlayerCount()
{
    size_t player_count = _client_manager.getClientCount();
    auto data = BINARY::BinaryProtocol::serializePlayerCount(static_cast<int32_t>(player_count));

    if (_is_debug_mode) {
        std::cout << "[SERVER] PLAYER_COUNT: " << player_count << " joueurs connectés" << std::endl;
    }

    broadcastToAll(data);
}

void MessageHandler::broadcastShipPositions()
{
    std::vector<BINARY::ShipPosition> ships;

    auto view = _registry.view<Components::Position, Components::NetworkId>();
    for (auto entity : view) {
        const auto& pos = view.get<Components::Position>(entity);
        const auto& netId = view.get<Components::NetworkId>(entity);

        BINARY::ShipPosition ship;
        ship.client_id = netId.id;
        ship.x = pos.x;
        ship.y = pos.y;
        ships.push_back(ship);
    }

    if (_is_debug_mode && !ships.empty()) {
        std::cout << "[SERVER] SHIPS (Seq: " << _sequence_id << "): ";
        for (const auto& ship : ships) {
            std::cout << "player" << ship.client_id << ":(" << ship.x << "," << ship.y << ") ";
        }
        std::cout << std::endl;
    }

    auto data = BINARY::BinaryProtocol::serializeShips(ships, _sequence_id++);
    broadcastToAll(data);
}

void MessageHandler::broadcastPlayerNames()
{
    std::vector<BINARY::PlayerName> players;

    auto view = _registry.view<Components::Name, Components::NetworkId>();
    for (auto entity : view) {
        const auto& name = view.get<Components::Name>(entity);
        const auto& netId = view.get<Components::NetworkId>(entity);

        BINARY::PlayerName player;
        player.client_id = netId.id;
        player.name = name.value;
        players.push_back(player);
    }

    if (_is_debug_mode && !players.empty()) {
        std::cout << "[SERVER] PLAYER_NAMES: ";
        for (const auto& player : players) {
            std::cout << "player" << player.client_id << ":\"" << player.name << "\" ";
        }
        std::cout << std::endl;
    }
    auto data = BINARY::BinaryProtocol::serializePlayerNames(players);
    broadcastToAll(data);
}

void MessageHandler::broadcastReadyStates()
{
    std::vector<BINARY::PlayerReadyState> ready_states;

    auto view = _registry.view<Components::IsReady, Components::NetworkId>();
    for (auto entity : view) {
        const auto& ready = view.get<Components::IsReady>(entity);
        const auto& netId = view.get<Components::NetworkId>(entity);

        BINARY::PlayerReadyState state;
        state.client_id = netId.id;
        state.ready = ready.ready;
        ready_states.push_back(state);
    }
    if (_is_debug_mode && !ready_states.empty()) {
        std::cout << "[SERVER] READY_PLAYERS: ";
        for (const auto& state : ready_states) {
            std::cout << "player" << state.client_id << ":" << (state.ready ? "ready" : "not_ready") << " ";
        }
        std::cout << std::endl;
    }
    auto data = BINARY::BinaryProtocol::serializeReadyPlayers(ready_states);
    broadcastToAll(data);
}

void MessageHandler::broadcastGameStart(int32_t level)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeGameStart(level);
    broadcastToAll(data);
}

void MessageHandler::broadcastMissileDispawn(int32_t id)
{
    std::vector<uint8_t> data = BINARY::BinaryProtocol::serializeMissileDispawn(id);
    broadcastToAll(data);
}
