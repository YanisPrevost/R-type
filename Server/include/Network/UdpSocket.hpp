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

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
    typedef SOCKET socket_t;
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    typedef int socket_t;
#endif

#define BUFFER_SIZE 1024

class UdpSocket {
    private:
        socket_t _socket;
        struct sockaddr_in _address;
        int _port;
        bool _is_debug_mode;

    public:
        UdpSocket(int port, bool debug_mode = false);
        ~UdpSocket();
        void bind();
        ssize_t receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len);
        void sendTo(const std::string& message, const struct sockaddr_in& client_addr, socklen_t addr_len);

        int getSocket() const { return _socket; }
        int getPort() const { return _port; }
};
