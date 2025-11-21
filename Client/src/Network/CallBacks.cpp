/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** CallBacks.cpp
*/

#include "../../include/Network/ManageData.hpp"
#include "../../include/Network/ManageClient.hpp"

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

void ManageData::setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback)
{
    _on_player_names_update = callback;
}

void ManageClient::setPlayerCountCallback(std::function<void(int)> callback) // Callback for player count update
{
    if (_data_manager) {
        _data_manager->setPlayerCountCallback(callback);
    }
}

void ManageClient::setShipPositionCallback(std::function<void(float, float)> callback) // Callback for ship position update
{
    if (_data_manager) {
        _data_manager->setShipPositionCallback(callback);
    }
}

void ManageClient::setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback) // Callback for ships update
{
    if (_data_manager) {
        _data_manager->setShipsUpdateCallback(callback);
    }
}

void ManageClient::setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback) // Callback for player names update
{
    if (_data_manager) {
        _data_manager->setPlayerNamesCallback(callback);
    }
}