/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** NetworkSocket.cpp - Implémentation de l'abstraction cross-platform pour les sockets
*/

#include "NetworkSocket.hpp"

#ifdef _WIN32
    bool NetworkSocket::_winsock_initialized = false;
#endif

void NetworkSocket::initializeNetworking()
{
    #ifdef _WIN32
        if (!_winsock_initialized) {
            WSADATA wsaData;
            if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
                throw std::runtime_error("Failed to initialize Winsock: " + getLastErrorMessage());
            }
            _winsock_initialized = true;
        }
    #endif
}

void NetworkSocket::cleanupNetworking()
{
    #ifdef _WIN32
        if (_winsock_initialized) {
            WSACleanup();
            _winsock_initialized = false;
        }
    #endif
}

NetworkSocket::socket_t NetworkSocket::createUdpSocket()
{
    socket_t sock = socket(AF_INET, SOCK_DGRAM, 0);
    
    if (!isValid(sock)) {
        throw std::runtime_error("Failed to create UDP socket: " + getLastErrorMessage());
    }
    
    return sock;
}

int NetworkSocket::closeSocket(socket_t sock)
{
    #ifdef _WIN32
        return closesocket(sock);
    #else
        return close(sock);
    #endif
}

bool NetworkSocket::isValid(socket_t sock)
{
    #ifdef _WIN32
        return sock != INVALID_SOCKET;
    #else
        return sock >= 0;
    #endif
}

int NetworkSocket::getLastError()
{
    #ifdef _WIN32
        return WSAGetLastError();
    #else
        return errno;
    #endif
}

std::string NetworkSocket::getLastErrorMessage()
{
    #ifdef _WIN32
        int error = WSAGetLastError();
        return "Error code " + std::to_string(error);
    #else
        return strerror(errno);
    #endif
}
