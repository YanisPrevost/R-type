/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpSocket.cpp
*/

#include "../../include/Network/UdpSocket.hpp"
#include <stdexcept>

#ifdef _WIN32
    static bool winsock_initialized = false;
#endif

UdpSocket::UdpSocket(int port, bool debug_mode)
    : _port(port), _is_debug_mode(debug_mode)
{
#ifdef _WIN32
    if (!winsock_initialized) {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            throw std::runtime_error("Erreur lors de l'initialisation de Winsock");
        }
        winsock_initialized = true;
    }
    _socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (_socket == INVALID_SOCKET) {
        throw std::runtime_error("Erreur lors de la création du socket: " + std::to_string(WSAGetLastError()));
    }
#else
    _socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (_socket == -1) {
        throw std::runtime_error("Erreur lors de la création du socket: " + std::string(strerror(errno)));
    }
#endif
    memset(&_address, 0, sizeof(_address));
    _address.sin_family = AF_INET;
    _address.sin_port = htons(_port);
    _address.sin_addr.s_addr = INADDR_ANY;
}

UdpSocket::~UdpSocket()
{
#ifdef _WIN32
    closesocket(_socket);
#else
    close(_socket);
#endif
}

void UdpSocket::bind()
{
    if (::bind(_socket, (struct sockaddr*)&_address, sizeof(_address)) < 0) {
#ifdef _WIN32
        closesocket(_socket);
        throw std::runtime_error("Erreur lors du bind: " + std::to_string(WSAGetLastError()));
#else
        close(_socket);
        throw std::runtime_error("Erreur lors du bind: " + std::string(strerror(errno)));
#endif
    }
    std::cout << "[SERVER] Socket UDP lié sur le port " << _port << std::endl;
}

ssize_t UdpSocket::receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len)
{
    memset(buffer, 0, buffer_size);
#ifdef _WIN32
    int bytes_received = recvfrom(_socket, buffer, buffer_size - 1, 0, (struct sockaddr*)&client_addr, &addr_len);
    if (bytes_received == SOCKET_ERROR) {
        std::cerr << "[SERVER] Erreur lors de la réception: " << WSAGetLastError() << std::endl;
        return -1;
    }
#else
    ssize_t bytes_received = recvfrom(_socket, buffer, buffer_size - 1, 0, (struct sockaddr*)&client_addr, &addr_len);
    if (bytes_received < 0) {
        std::cerr << "[SERVER] Erreur lors de la réception: " << strerror(errno) << std::endl;
        return -1;
    }
#endif
    if (bytes_received > 0 && _is_debug_mode) {
        buffer[bytes_received] = '\0';
        std::cout << "[SERVER] Reçu " << bytes_received << " octets" << std::endl;
    }
    return bytes_received;
}

void UdpSocket::sendTo(const std::string& message, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
#ifdef _WIN32
    int bytes_sent = sendto(_socket, message.c_str(), message.length(), 0, (struct sockaddr*)&client_addr, addr_len);
    if (bytes_sent == SOCKET_ERROR) {
        std::cerr << "[SERVER] Erreur lors de l'envoi: " << WSAGetLastError() << std::endl;
    } else if (_is_debug_mode) {
        std::cout << "[SERVER] Message envoyé: " << message;
    }
#else
    ssize_t bytes_sent = sendto(_socket, message.c_str(), message.length(), 0, (struct sockaddr*)&client_addr, addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[SERVER] Erreur lors de l'envoi: " << strerror(errno) << std::endl;
    } else if (_is_debug_mode) {
        std::cout << "[SERVER] Message envoyé: " << message;
    }
#endif
}
