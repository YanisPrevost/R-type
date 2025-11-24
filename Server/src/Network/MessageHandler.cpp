/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** MessageHandler.cpp
*/

#include "../../include/Network/MessageHandler.hpp"
#include <algorithm>

MessageHandler::MessageHandler(ClientManager& client_manager, UdpSocket& socket, bool debug_mode)
    : _client_manager(client_manager), _socket(socket), _is_debug_mode(debug_mode)
{
}

MessageHandler::~MessageHandler()
{
}

void MessageHandler::handleConnect(int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    // Send HELLO
    auto hello_data = BINARY::BinaryProtocol::serializeHello();
    _socket.sendTo(reinterpret_cast<const char*>(hello_data.data()), hello_data.size(), client_addr, addr_len);

    // Send ID
    auto id_data = BINARY::BinaryProtocol::serializeID(client_id);
    _socket.sendTo(reinterpret_cast<const char*>(id_data.data()), id_data.size(), client_addr, addr_len);

    std::cout << "[SERVER] Client " << client_id << " connecté" << std::endl;
    broadcastPlayerCount();
    broadcastShipPositions();
    broadcastPlayerNames();
}

void MessageHandler::handleDisconnect(int client_id)
{
    std::cout << "[SERVER] Client " << client_id << " demande la déconnexion" << std::endl;

    _client_manager.disconnectClient(client_id);
    broadcastPlayerCount();
    broadcastShipPositions();
    broadcastPlayerNames();
}

void MessageHandler::processMessage(const uint8_t* data, size_t length, int client_id, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    if (length < 1) { return;  }
    try {
        BINARY::MessageType msg_type = BINARY::BinaryProtocol::getMessageType(data, length);

        switch (msg_type) {
            case BINARY::MessageType::HELLO:
                handleConnect(client_id, client_addr, addr_len);
                break;
            case BINARY::MessageType::DISCONNECT:
                handleDisconnect(client_id);
                break;
            case BINARY::MessageType::SET_NAME: {
                std::string player_name = BINARY::BinaryProtocol::deserializeSetName(data, length);
                ClientInfo* client = _client_manager.getClient(client_id);
                if (client) {
                    client->name = player_name;
                    if (_is_debug_mode) {
                        std::cout << "[SERVER] Client " << client_id << " changed name to: " << player_name << std::endl;
                    }
                    broadcastPlayerNames();
                }
                break;
            }
            case BINARY::MessageType::INPUT: {
                BINARY::InputKey key = BINARY::BinaryProtocol::deserializeInput(data, length);
                ClientInfo* client = _client_manager.getClient(client_id);
                if (client) {
                    const float move_speed = 5.0f;  // Pixels par input
                    switch (key) {
                        case BINARY::InputKey::Z:
                            client->ship_position.y -= move_speed;
                            if (_is_debug_mode) {
                                std::cout << "[SERVER] INPUT: player" << client_id << ",Z -> (" 
                                          << client->ship_position.x << "," << client->ship_position.y << ")" << std::endl;
                            }
                            break;
                        case BINARY::InputKey::S:
                            client->ship_position.y += move_speed;
                            if (_is_debug_mode) {
                                std::cout << "[SERVER] INPUT: player" << client_id << ",S -> (" 
                                          << client->ship_position.x << "," << client->ship_position.y << ")" << std::endl;
                            }
                            break;
                        case BINARY::InputKey::Q:
                            client->ship_position.x -= move_speed;
                            if (_is_debug_mode) {
                                std::cout << "[SERVER] INPUT: player" << client_id << ",Q -> (" 
                                          << client->ship_position.x << "," << client->ship_position.y << ")" << std::endl;
                            }
                            break;
                        case BINARY::InputKey::D:
                            client->ship_position.x += move_speed;
                            if (_is_debug_mode) {
                                std::cout << "[SERVER] INPUT: player" << client_id << ",D -> (" 
                                          << client->ship_position.x << "," << client->ship_position.y << ")" << std::endl;
                            }
                            break;
                    }
                    broadcastShipPositions();
                }
                break;
            }
            default:
                if (_is_debug_mode) {
                    std::cout << "[SERVER] Unknown message type from client " << client_id << std::endl;
                }
                break;
        }
    } catch (const std::exception& e) {
        if (_is_debug_mode) {
            std::cerr << "[SERVER] Error processing message: " << e.what() << std::endl;
        }
    }
}

void MessageHandler::sendToClient(const std::vector<uint8_t>& data, int client_id)
{
    ClientInfo* client = _client_manager.getClient(client_id);
    if (client && client->connected) {
        _socket.sendTo(reinterpret_cast<const char*>(data.data()), data.size(), client->address, client->addr_len);
    }
}
