/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** MessageHandler.cpp
*/

#include "../../include/Network/MessageHandler.hpp"
#include <iostream>

MessageHandler::MessageHandler(ClientManager& client_manager, UdpSocket& socket, bool debug_mode)
    : _client_manager(client_manager), _socket(socket), _is_debug_mode(debug_mode)
{
}

MessageHandler::~MessageHandler()
{
}

void MessageHandler::handleConnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    std::string response = "HELLO\r\n";
    _socket.sendTo(response, client_addr, addr_len);

    response = "ID:" + std::to_string(client_id) + "\r\n";
    _socket.sendTo(response, client_addr, addr_len);

    ClientInfo* client = _client_manager.getClient(client_id);
    if (client) {
        response = "SHIP_POS:" + std::to_string(client->ship_position.x) + ","
                   + std::to_string(client->ship_position.y) + "\r\n";
        _socket.sendTo(response, client_addr, addr_len);
    }

    std::cout << "[SERVER] Client " << client_id << " connecté" << std::endl;
    broadcastPlayerCount();
    broadcastShipPositions();
}

void MessageHandler::handleDisconnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    std::cout << "[SERVER] Client " << client_id << " demande la déconnexion" << std::endl;

    std::string response = "BYE\r\n";
    _socket.sendTo(response, client_addr, addr_len);

    _client_manager.disconnectClient(client_id);
    broadcastPlayerCount();
    broadcastShipPositions();
}

void MessageHandler::processMessage(const std::string& message, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    if (_is_debug_mode) {
        std::cout << "[SERVER] Message de client " << client_id << ": " << message;
    }
    if (message.find("CONNECT") == 0) {
        handleConnect(client_id, client_addr, addr_len);
    } else if (message.find("DISCONNECT") == 0) {
        handleDisconnect(client_id, client_addr, addr_len);
    }
    // autres messages
}

void MessageHandler::sendToClient(const std::string& message, int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);
    if (client && client->connected) {
        _socket.sendTo(message, client->address, client->addr_len);
    }
}

void MessageHandler::broadcastToAll(const std::string& message)
{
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

    if (_is_debug_mode) {
        std::cout << "[SERVER] Broadcasting player count: " << player_count << std::endl;
    }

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
    
    if (_is_debug_mode) {
        std::cout << "[SERVER] Broadcasting ship positions: " << message;
    }
    
    broadcastToAll(message);
}
