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

class ManageData {
    private:
        std::string& _network_buffer;
        std::atomic<bool>& _connected;
        int& _client_id;
        bool _is_debug_mode;
        std::function<void(int)> _on_player_count_update;

        void parseMessages();
        void processMessage(const std::string& message);

    public:
        ManageData(std::string& buffer, std::atomic<bool>& connected, int& client_id, bool debug_mode);
        ~ManageData();

        void handleReceivedData(const char* data, size_t length);
        void setPlayerCountCallback(std::function<void(int)> callback);
};
