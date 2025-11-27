/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** NetworkSocket.hpp - Abstraction cross-platform pour les sockets réseau
*/

#pragma once

#include <string>
#include <cstring>
#include <stdexcept>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
    typedef int socklen_t;
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
#endif

class NetworkSocket {
    public:
        #ifdef _WIN32
            typedef SOCKET socket_t;
            static constexpr socket_t INVALID_SOCKET_VALUE = INVALID_SOCKET;
        #else
            typedef int socket_t;
            static constexpr socket_t INVALID_SOCKET_VALUE = -1;
        #endif

        static void initializeNetworking();
        static void cleanupNetworking();
        static socket_t createUdpSocket();
        static int closeSocket(socket_t sock);
        static bool isValid(socket_t sock);
        static int getLastError();
        static std::string getLastErrorMessage();
        static std::string getLocalIP();

    private:
        #ifdef _WIN32
            static bool _winsock_initialized;
        #endif
};
