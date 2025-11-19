/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpSocket.cpp
*/

#include "../../include/Network/UdpSocket.hpp"
#include <stdexcept>

UdpSocket::UdpSocket(int port, bool debug_mode)
    : _port(port), _is_debug_mode(debug_mode)
{
    _socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (_socket == -1) {
        throw std::runtime_error("Erreur lors de la création du socket: " + std::string(strerror(errno)));
    }
    memset(&_address, 0, sizeof(_address));
    _address.sin_family = AF_INET;
    _address.sin_port = htons(_port);
    _address.sin_addr.s_addr = INADDR_ANY;
}

UdpSocket::~UdpSocket()
{
    close(_socket);
}

void UdpSocket::bind()
{
    if (::bind(_socket, (struct sockaddr*)&_address, sizeof(_address)) < 0) {
        close(_socket);
        throw std::runtime_error("Erreur lors du bind: " + std::string(strerror(errno)));
    }
    std::cout << "[SERVER] Socket UDP lié sur le port " << _port << std::endl;
}

ssize_t UdpSocket::receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len)
{
    memset(buffer, 0, buffer_size);
    ssize_t bytes_received = recvfrom(_socket, buffer, buffer_size - 1, 0, (struct sockaddr*)&client_addr, &addr_len);
    if (bytes_received < 0) {
        std::cerr << "[SERVER] Erreur lors de la réception: " << strerror(errno) << std::endl;
        return -1;
    }
    if (bytes_received > 0 && _is_debug_mode) {
        buffer[bytes_received] = '\0';
        std::cout << "[SERVER] Reçu " << bytes_received << " octets" << std::endl;
    }
    return bytes_received;
}

void UdpSocket::sendTo(const std::string& message, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    ssize_t bytes_sent = sendto(_socket, message.c_str(), message.length(), 0, (struct sockaddr*)&client_addr, addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[SERVER] Erreur lors de l'envoi: " << strerror(errno) << std::endl;
    } else if (_is_debug_mode) {
        std::cout << "[SERVER] Message envoyé: " << message;
    }
}
