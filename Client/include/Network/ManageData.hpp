/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ManageData.hpp
*/

#pragma once

#include <string>
#include <iostream>
#include <atomic>
#include <functional>
#include <map>
#include <vector>
#include <cstdint>
#include "BinaryProtocol.hpp"

struct ShipData {
    int client_id;
    float x;
    float y;
};

class ManageData {
    private:
        std::atomic<bool>& _connected;
        int& _client_id;
        bool _is_debug_mode;
        uint32_t _last_ship_seq = 0;
        std::vector<uint8_t> _network_buffer;

        std::function<void(int)> _on_player_count_update;
        std::function<void(float, float)> _on_ship_position;
        std::function<void(const std::map<int, ShipData>&)> _on_ships_update;
        std::function<void(const std::map<int, std::string>&)> _on_player_names_update;

        uint32_t _last_sequence_id = 0;
        uint32_t _total_packets_received = 0;
        uint32_t _packets_lost = 0;
        float _ping = 0.0f;

        void parseMessages();
        void processMessage(const uint8_t* data, size_t length);

    public:
        ManageData(std::atomic<bool>& connected, int& client_id, bool debug_mode);
        ~ManageData();

        void handleReceivedData(const char* data, size_t length);

        void handleHello();
        void handleID(const uint8_t* data, size_t length);
        void handlePlayerCount(const uint8_t* data, size_t length);
        void handlePlayerNames(const uint8_t* data, size_t length);
        void handleShips(const uint8_t* data, size_t length);
        void handlePong(const uint8_t* data, size_t length);

        float getPacketLoss() const;
        float getPing() const { return _ping; }

        // pointers to callback functions
        void setPlayerCountCallback(std::function<void(int)> callback);
        void setShipPositionCallback(std::function<void(float, float)> callback);
        void setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback);
        void setPlayerNamesCallback(std::function<void(const std::map<int, std::string>&)> callback);
};
