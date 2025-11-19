/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** CallBacks.cpp
*/

#include "../../include/Network/ManageData.hpp"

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
