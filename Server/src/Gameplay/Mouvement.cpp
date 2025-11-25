/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** Mouvement.cpp
*/

#include "../../include/Network/MessageHandler.hpp"
#include "../../include/Network/BinaryProtocol.hpp"

void MessageHandler::handleInput(const uint8_t* data, size_t length, int client_id)
{
    BINARY::InputKey key = BINARY::BinaryProtocol::deserializeInput(data, length);
    ClientInfo* client = _client_manager.getClient(client_id);

    if (!client) return;

    const float move_speed = 10.0f;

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
}