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

    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected && client.entity_id != entt::null && _registry.valid(client.entity_id)) {

            const auto* pos = _registry.try_get<Components::Position>(client.entity_id);

            if (pos) {
                BINARY::ShipPosition ship;
                ship.client_id = client.client_id;
                ship.x = pos->x;
                ship.y = pos->y;
                ships.push_back(ship);
            }
        }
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

    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected && client.entity_id != entt::null && _registry.valid(client.entity_id)) {
            auto* name_comp = _registry.try_get<Components::Name>(client.entity_id);
            if (name_comp) {
                BINARY::PlayerName player;
                player.client_id = client.client_id;
                player.name = name_comp->value;
                players.push_back(player);
            }
        }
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
