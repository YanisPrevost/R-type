/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpSocket.hpp
*/

#pragma once

#include <string>
#include <memory>
#include <cstring>
#include <iostream>
#include "UdpNetworkManager.hpp"

#define BUFFER_SIZE 1024

class UdpSocket {
    private:
        std::unique_ptr<UdpNetworkManager> _network_manager;
        int _port;

    public:
        UdpSocket(int port, bool debug_mode = false);
        ~UdpSocket();
        void bind();
        ssize_t receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len);
        void sendTo(const char* data, size_t length, const struct sockaddr_in& client_addr, socklen_t addr_len);

        int getSocket() const { return _network_manager->getSocket(); }
        int getPort() const { return _port; }
};
