/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_client.hpp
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
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

#define BUFFER_SIZE 1024

class RTypeClient {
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
    public:
        RTypeClient(bool debug_mode = false);
        ~RTypeClient();
        void connectToServer(const std::string& ip, int port);
        void networkLoop();
        void processMessage(const std::string& message);
        void sendMessage(const std::string& message);
        void stop();
        bool isConnected() const { return _connected; }
        int getClientId() const { return _client_id; }
};