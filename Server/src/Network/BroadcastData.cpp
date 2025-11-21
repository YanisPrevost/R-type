/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** BroadcastData.cpp
*/

#include "../../include/Network/MessageHandler.hpp"

void MessageHandler::broadcastToAll(const std::string& message)
{
    if (_is_debug_mode)
        std::cout << "[SERVER] Send message to all clients: " << message;
    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            _socket.sendTo(message, client.address, client.addr_len);
        }
    }
}

void MessageHandler::broadcastPlayerCount()
{
    size_t player_count = _client_manager.getClientCount();
    std::string message = "PLAYER_COUNT:" + std::to_string(player_count) + "\r\n";

    broadcastToAll(message);
}

void MessageHandler::broadcastShipPositions()
{
    std::string message = "SHIPS:";
    bool first = true;

    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            if (!first) {
                message += ";";
            }
            message += std::to_string(client.client_id) + ","
                + std::to_string(client.ship_position.x) + ","
                + std::to_string(client.ship_position.y);
            first = false;
        }
    }
    message += "\r\n";
    broadcastToAll(message);
}

void MessageHandler::broadcastPlayerNames()
{
    std::string message = "PLAYER_NAMES:";
    bool first = true;

    for (const auto& pair : _client_manager.getAllClients()) {
        const ClientInfo& client = pair.second;
        if (client.connected) {
            if (!first)
                message += ";";
            message += std::to_string(client.client_id) + "," + client.name;
            first = false;
        }
    }
    message += "\r\n";
    broadcastToAll(message);
}
