/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** ProcessData.cpp
*/

#include "../../include/Network/ManageData.hpp"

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
                if (_is_debug_mode && !ships.empty()) {
                    std::cout << "[CLIENT] SHIPS: ";
                    for (const auto& ship : ships) {
                        std::cout << "player" << ship.client_id << ":(" << ship.x << "," << ship.y << ") ";
                    }
                    std::cout << std::endl;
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
