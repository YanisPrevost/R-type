/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ManageClient.hpp
*/

#pragma once

#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <iostream>
#include <thread>
#include <atomic>
#include <memory>
#include "ManageData.hpp"

#define BUFFER_SIZE 1024

class ManageClient {
    private:
        int _sock;
        std::string _server_ip;
        int _server_port;
        struct sockaddr_in _server_addr;
        socklen_t _server_addr_len;
        std::atomic<bool> _running;
        std::atomic<bool> _connected;
        std::thread _network_thread;
        int _client_id;
        std::string _network_buffer;
        bool _is_debug_mode;
        std::unique_ptr<ManageData> _data_manager;

        void networkLoop();
        void receiveData();

    public:
        ManageClient(bool debug_mode = false);
        ~ManageClient();
        void connectToServer(const std::string& ip, int port);
        void sendMessage(const std::string& message);
        void stop();
        bool isConnected() const { return _connected; }
        int getClientId() const { return _client_id; }
        int getPlayerCount() const { return _data_manager ? _data_manager->getPlayerCount() : 1; }
};
