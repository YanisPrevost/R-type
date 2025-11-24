/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpSocket.hpp
*/

#pragma once

#include <string>
#include <cstring>
#include <iostream>
#include "NetworkSocket.hpp"

#define BUFFER_SIZE 1024

class UdpSocket {
    private:
        NetworkSocket::socket_t _socket;
        struct sockaddr_in _address;
        int _port;
        bool _is_debug_mode;

    public:
        UdpSocket(int port, bool debug_mode = false);
        ~UdpSocket();
        void bind();
        ssize_t receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len);
        void sendTo(const char* data, size_t length, const struct sockaddr_in& client_addr, socklen_t addr_len);

        int getSocket() const { return _socket; }
        int getPort() const { return _port; }
};
