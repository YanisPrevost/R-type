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

void ManageClient::setPlayerCountCallback(std::function<void(int)> callback)
{
    if (_data_manager) {
        _data_manager->setPlayerCountCallback(callback);
    }
}

void ManageClient::setShipPositionCallback(std::function<void(float, float)> callback)
{
    if (_data_manager) {
        _data_manager->setShipPositionCallback(callback);
    }
}

void ManageClient::setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback)
{
    if (_data_manager) {
        _data_manager->setShipsUpdateCallback(callback);
    }
}