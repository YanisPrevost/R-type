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
    broadcastToAll(data);
}

void MessageHandler::broadcastShipPositions()
{
    std::vector<BINARY::ShipPosition> ships;

    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            BINARY::ShipPosition ship;
            ship.client_id = client.client_id;
            ship.x = client.ship_position.x;
            ship.y = client.ship_position.y;
            ships.push_back(ship);
        }
    }

    auto data = BINARY::BinaryProtocol::serializeShips(ships);
    broadcastToAll(data);
}

void MessageHandler::broadcastPlayerNames()
{
    std::vector<BINARY::PlayerName> players;

    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            BINARY::PlayerName player;
            player.client_id = client.client_id;
            player.name = client.name;
            players.push_back(player);
        }
    }

    auto data = BINARY::BinaryProtocol::serializePlayerNames(players);
    broadcastToAll(data);
}
