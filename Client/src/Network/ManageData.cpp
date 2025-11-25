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
                    std::cout << "[CLIENT] Connecté" << std::endl;
                    break;
                case BINARY::MessageType::ID:
                case BINARY::MessageType::PLAYER_COUNT:
                    message_size = 5;
                    complete = (_network_buffer.size() >= message_size);
                    break;
                case BINARY::MessageType::PONG:
                    message_size = 9;
                    complete = (_network_buffer.size() >= message_size);
                    break;
                case BINARY::MessageType::SHIPS:
                case BINARY::MessageType::PLAYER_NAMES:
                    if (_network_buffer.size() >= 5) {
                        size_t offset = 1;
                        if (msg_type == BINARY::MessageType::SHIPS) {
                            // SHIPS: [Type:1][Seq:4][Count:4][Ships...]
                            if (_network_buffer.size() >= 9) {
                                offset = 5; // Skip Type + Seq
                            } else {
                                break; // Wait for more data
                            }
                        }
                        
                        int32_t count = 0;
                        count = (static_cast<int32_t>(_network_buffer[offset]) << 24) |
                                (static_cast<int32_t>(_network_buffer[offset + 1]) << 16) |
                                (static_cast<int32_t>(_network_buffer[offset + 2]) << 8) |
                                static_cast<int32_t>(_network_buffer[offset + 3]);
                        
                        if (msg_type == BINARY::MessageType::SHIPS) {
                            message_size = 9 + (count * 12);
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
