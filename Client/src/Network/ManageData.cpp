/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ManageData.cpp
*/

#include "../../include/Network/ManageData.hpp"

ManageData::ManageData(std::atomic<bool>& connected, int& client_id, bool debug_mode)
    : _connected(connected), _client_id(client_id), _is_debug_mode(debug_mode),
      _last_sequence_id(0), _total_packets_received(0), _packets_lost(0), _ping(0.0f)
{
}

ManageData::~ManageData()
{
}

float ManageData::getPacketLoss() const
{
    if (_total_packets_received == 0) return 0.0f;
    return (static_cast<float>(_packets_lost) / static_cast<float>(_total_packets_received + _packets_lost)) * 100.0f;
}

void ManageData::handleReceivedData(const char* data, size_t length)
{
    processMessage(reinterpret_cast<const uint8_t*>(data), length);
}

void ManageData::handleGameStart(const uint8_t* data, size_t length)
{
    int32_t level = BINARY::BinaryProtocol::deserializeGameStart(data, length);

    if (_is_debug_mode) {
        std::cout << "[CLIENT] GAME_START Level: " << level << std::endl;
    }
    if (_on_game_start) {
        _on_game_start(level);
    }
}
