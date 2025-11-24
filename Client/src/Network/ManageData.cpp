/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ManageData.cpp
*/

#include "../../include/Network/ManageData.hpp"

ManageData::ManageData(std::atomic<bool>& connected, int& client_id, bool debug_mode)
    : _connected(connected), _client_id(client_id), _is_debug_mode(debug_mode)
{
}

ManageData::~ManageData()
{
}

void ManageData::handleReceivedData(const char* data, size_t length)
{
    _network_buffer.insert(_network_buffer.end(), reinterpret_cast<const uint8_t*>(data), reinterpret_cast<const uint8_t*>(data) + length);
    parseMessages();
}

void ManageData::parseMessages()
{
    while (_network_buffer.size() >= 1) {
        try {
            BINARY::MessageType msg_type = BINARY::BinaryProtocol::getMessageType(_network_buffer.data(), _network_buffer.size());
            size_t message_size = 0;
            bool complete = false;

            switch (msg_type) {
                case BINARY::MessageType::HELLO:
                    message_size = 1;
                    complete = true;
                    break;
                case BINARY::MessageType::ID:
                case BINARY::MessageType::PLAYER_COUNT:
                    message_size = 5;
                    complete = (_network_buffer.size() >= message_size);
                    break;
                case BINARY::MessageType::SHIPS:
                case BINARY::MessageType::PLAYER_NAMES:
                    if (_network_buffer.size() >= 5) {
                        size_t offset = 1;
                        int32_t count = 0;
                        count = (static_cast<int32_t>(_network_buffer[offset]) << 24) |
                                (static_cast<int32_t>(_network_buffer[offset + 1]) << 16) |
                                (static_cast<int32_t>(_network_buffer[offset + 2]) << 8) |
                                static_cast<int32_t>(_network_buffer[offset + 3]);
                        if (msg_type == BINARY::MessageType::SHIPS) {
                            message_size = 5 + (count * 12);
                        } else {
                            message_size = _network_buffer.size();
                        }
                        complete = (_network_buffer.size() >= message_size);
                    }
                    break;
                default:
                    _network_buffer.erase(_network_buffer.begin());
                    continue;
            }
            if (!complete) { break; }
            processMessage(_network_buffer.data(), message_size);
            _network_buffer.erase(_network_buffer.begin(), _network_buffer.begin() + message_size);
        } catch (const std::exception& e) {
            if (_is_debug_mode) {
                std::cerr << "[CLIENT] Error parsing message: " << e.what() << std::endl;
            }
            if (!_network_buffer.empty()) {
                _network_buffer.erase(_network_buffer.begin());
            }
        }
    }
}

void ManageData::processMessage(const uint8_t* data, size_t length)
{
    try {
        BINARY::MessageType msg_type = BINARY::BinaryProtocol::getMessageType(data, length);
        switch (msg_type) {
            case BINARY::MessageType::HELLO:
                _connected = true;
                if (_is_debug_mode) {
                    std::cout << "[CLIENT] Connecté au serveur" << std::endl;
                }
                break;
            case BINARY::MessageType::ID: {
                int32_t client_id = BINARY::BinaryProtocol::deserializeID(data, length);
                _client_id = client_id;
                if (_is_debug_mode) {
                    std::cout << "[CLIENT] ID reçu: " << client_id << std::endl;
                }
                break;
            }
            case BINARY::MessageType::PLAYER_COUNT: {
                int32_t player_count = BINARY::BinaryProtocol::deserializePlayerCount(data, length);
                if (_is_debug_mode) {
                    std::cout << "[CLIENT] Nombre de joueurs: " << player_count << std::endl;
                }
                if (_on_player_count_update) {
                    _on_player_count_update(player_count);
                }
                break;
            }
            case BINARY::MessageType::SHIPS: {
                std::vector<BINARY::ShipPosition> ships = BINARY::BinaryProtocol::deserializeShips(data, length);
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
                break;
            }
            case BINARY::MessageType::PLAYER_NAMES: {
                std::vector<BINARY::PlayerName> players = BINARY::BinaryProtocol::deserializePlayerNames(data, length);
                std::map<int, std::string> names_map;
                for (const auto& player : players) {
                    names_map[player.client_id] = player.name;
                }
                if (_on_player_names_update) {
                    _on_player_names_update(names_map);
                }
                break;
            }
            default:
                if (_is_debug_mode) {
                    std::cout << "[CLIENT] Message inconnu" << std::endl;
                }
                break;
        }
    } catch (const std::exception& e) {
        if (_is_debug_mode) {
            std::cerr << "[CLIENT] Error processing message: " << e.what() << std::endl;
        }
    }
}
