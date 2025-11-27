/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** NetworkSocket.cpp - Implémentation de l'abstraction cross-platform pour les sockets
*/

#include "NetworkSocket.hpp"

#ifndef _WIN32
    #include <ifaddrs.h>
    #include <netdb.h>
#endif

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

std::string NetworkSocket::getLocalIP()
{
    std::string ipAddress = "127.0.0.1";
    #ifdef _WIN32
        char hostname[256];
        if (gethostname(hostname, sizeof(hostname)) != SOCKET_ERROR) {
            struct hostent* host = gethostbyname(hostname);
            if (host != nullptr) {
                struct in_addr** addr_list = (struct in_addr**)host->h_addr_list;
                for (int i = 0; addr_list[i] != nullptr; i++) {
                    std::string ip = inet_ntoa(*addr_list[i]);
                    if (ip != "127.0.0.1") {
                        return ip;
                    }
                }
            }
        }
    #else
        struct ifaddrs *ifaddr, *ifa;
        if (getifaddrs(&ifaddr) == -1) {
            return ipAddress;
        }

        for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
            if (ifa->ifa_addr == NULL) continue;

            if (ifa->ifa_addr->sa_family == AF_INET) { // IPv4
                char host[NI_MAXHOST];
                int s = getnameinfo(ifa->ifa_addr, sizeof(struct sockaddr_in),
                                    host, NI_MAXHOST, NULL, 0, NI_NUMERICHOST);
                if (s == 0) {
                    std::string ip(host);
                    if (ip != "127.0.0.1") {
                        ipAddress = ip;
                        // Prefer en0 (WiFi) or eth0 on unix-likes usually
                        if (std::string(ifa->ifa_name) == "en0" || std::string(ifa->ifa_name) == "eth0") {
                             freeifaddrs(ifaddr);
                             return ipAddress;
                        }
                    }
                }
            }
        }
        freeifaddrs(ifaddr);
    #endif
    return ipAddress;
}
