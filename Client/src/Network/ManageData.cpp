/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ManageData.cpp
*/

#include "../../include/Network/ManageData.hpp"

ManageData::ManageData(std::string& buffer, std::atomic<bool>& connected, int& client_id, bool debug_mode)
    : _network_buffer(buffer), _connected(connected), _client_id(client_id), _is_debug_mode(debug_mode)
{
}

ManageData::~ManageData()
{
}

void ManageData::handleReceivedData(const char* data, size_t length)
{
    _network_buffer.append(data, length);
    parseMessages();
}

void ManageData::parseMessages()
{
    size_t pos = 0;

    while ((pos = _network_buffer.find("\r\n")) != std::string::npos || (pos = _network_buffer.find("\n")) != std::string::npos) {
        std::string complete_msg = _network_buffer.substr(0, pos);
        if (!complete_msg.empty() && complete_msg.back() == '\r') {
            complete_msg.pop_back();
        }
        size_t erase_len = pos + (_network_buffer[pos] == '\r' ? 2 : 1);
        _network_buffer.erase(0, erase_len);
        if (!complete_msg.empty()) {
            processMessage(complete_msg);
        }
    }
}

void ManageData::processMessage(const std::string& message)
{
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Message reçu: " << message << std::endl;
    }

    if (message.find("HELLO") == 0) {
        std::cout << "[CLIENT] Message HELLO reçu du serveur" << std::endl;
        _connected = true;
    } else if (message.find("ID:") == 0) {
        std::string id_str = message.substr(3);
        _client_id = std::stoi(id_str);
        std::cout << "[CLIENT] ID reçu: " << _client_id << std::endl;
    } else if (message.find("BYE") == 0) {
        std::cout << "[CLIENT] Déconnexion confirmée par le serveur" << std::endl;
        _connected = false;
    } else if (message.find("PLAYER_COUNT:") == 0) {
        std::string count_str = message.substr(13);
        int player_count = std::stoi(count_str);
        if (_is_debug_mode) {
            std::cout << "[CLIENT] Nombre de joueurs: " << player_count << std::endl;
        }
        if (_on_player_count_update) {
            _on_player_count_update(player_count);
        }
    } else if (message.find("SHIP_POS:") == 0) {
        std::string pos_str = message.substr(9);
        size_t comma_pos = pos_str.find(',');
        if (comma_pos != std::string::npos) {
            float x = std::stof(pos_str.substr(0, comma_pos));
            float y = std::stof(pos_str.substr(comma_pos + 1));
            if (_is_debug_mode) {
                std::cout << "[CLIENT] Position du vaisseau: (" << x << ", " << y << ")" << std::endl;
            }
            if (_on_ship_position) {
                _on_ship_position(x, y);
            }
        }
    } else if (message.find("SHIPS:") == 0) {
        std::string ships_str = message.substr(6);
        std::map<int, ShipData> ships;
        size_t pos = 0;
        while (pos < ships_str.length()) {
            size_t semicolon_pos = ships_str.find(';', pos);
            std::string ship_data = (semicolon_pos != std::string::npos)
                ? ships_str.substr(pos, semicolon_pos - pos)
                : ships_str.substr(pos);
            size_t comma1 = ship_data.find(',');
            size_t comma2 = ship_data.find(',', comma1 + 1);
            if (comma1 != std::string::npos && comma2 != std::string::npos) {
                ShipData ship;
                ship.client_id = std::stoi(ship_data.substr(0, comma1));
                ship.x = std::stof(ship_data.substr(comma1 + 1, comma2 - comma1 - 1));
                ship.y = std::stof(ship_data.substr(comma2 + 1));
                ships[ship.client_id] = ship;
            }
            if (semicolon_pos == std::string::npos) break;
            pos = semicolon_pos + 1;
        }
        if (_on_ships_update) {
            _on_ships_update(ships);
        }
    }
}

void ManageData::setPlayerCountCallback(std::function<void(int)> callback)
{
    _on_player_count_update = callback;
}

void ManageData::setShipPositionCallback(std::function<void(float, float)> callback)
{
    _on_ship_position = callback;
}

void ManageData::setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback)
{
    _on_ships_update = callback;
}
