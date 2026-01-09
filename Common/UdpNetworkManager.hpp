/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpNetworkManager.hpp - Classe commune de gestion réseau UDP pour Client et Serveur
*/

#pragma once

#include <string>
#include <cstring>
#include <iostream>
#include <vector>
#include <cstdint>
#include <stdexcept>
#include "NetworkSocket.hpp"

#define BUFFER_SIZE 1024

class UdpNetworkManager {
    private:
        NetworkSocket::socket_t _socket;
        struct sockaddr_in _address;
        int _port;
        bool _is_server;
        bool _is_bound;
        bool _debug_mode;

    public:
        UdpNetworkManager(bool debug_mode = false);
        UdpNetworkManager(int port, bool debug_mode = false);
        ~UdpNetworkManager();
        void bind();
        void setDestination(const std::string& ip, int port);
        ssize_t sendTo(const char* data, size_t length, const struct sockaddr_in& dest_addr, socklen_t addr_len);
        ssize_t sendTo(const std::vector<uint8_t>& data, const struct sockaddr_in& dest_addr, socklen_t addr_len);
        ssize_t send(const char* data, size_t length);
        ssize_t send(const std::vector<uint8_t>& data);
        ssize_t receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& src_addr, socklen_t& addr_len);
        ssize_t receive(char* buffer, size_t buffer_size);
        bool waitForData(int timeout_ms);

        void close();

        // Getters
        NetworkSocket::socket_t getSocket() const { return _socket; }
        int getPort() const { return _port; }
        bool isServer() const { return _is_server; }
        bool isBound() const { return _is_bound; }
        const struct sockaddr_in& getAddress() const { return _address; }
};
