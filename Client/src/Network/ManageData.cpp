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
    processMessage(reinterpret_cast<const uint8_t*>(data), length);
}

void ManageData::parseMessages()
{

}
