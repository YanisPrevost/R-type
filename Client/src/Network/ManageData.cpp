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
        _connected = true;
    } else if (message.find("ID:") == 0) {
        std::string id_str = message.substr(3);
        _client_id = std::stoi(id_str);
    } else if (message.find("BYE") == 0) {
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
    } else if (message.find("PLAYER_NAMES:") == 0) {
        std::string names_str = message.substr(13);
        std::map<int, std::string> player_names;
        size_t pos = 0;
        while (pos < names_str.length()) {
            size_t semicolon_pos = names_str.find(';', pos);
            std::string name_data = (semicolon_pos != std::string::npos)
                ? names_str.substr(pos, semicolon_pos - pos)
                : names_str.substr(pos);
            size_t comma_pos = name_data.find(',');
            if (comma_pos != std::string::npos) {
                int client_id = std::stoi(name_data.substr(0, comma_pos));
                std::string name = name_data.substr(comma_pos + 1);
                player_names[client_id] = name;
            }
            if (semicolon_pos == std::string::npos) break;
            pos = semicolon_pos + 1;
        }
        if (_on_player_names_update) {
            _on_player_names_update(player_names);
        }
    }
}
