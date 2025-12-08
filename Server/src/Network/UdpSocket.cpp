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
    NetworkSocket::initializeNetworking();
    _socket = NetworkSocket::createUdpSocket();
    memset(&_address, 0, sizeof(_address));
    _address.sin_family = AF_INET;
    _address.sin_port = htons(_port);
    _address.sin_addr.s_addr = INADDR_ANY;
}

UdpSocket::~UdpSocket()
{
    NetworkSocket::closeSocket(_socket);
}

void UdpSocket::bind()
{
    if (::bind(_socket, (struct sockaddr*)&_address, sizeof(_address)) < 0) {
        NetworkSocket::closeSocket(_socket);
        throw std::runtime_error("Erreur lors du bind: " + NetworkSocket::getLastErrorMessage());
    }
    std::cout << "[SERVER] Socket UDP lié sur le port " << _port << std::endl;
}

ssize_t UdpSocket::receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len)
{
    memset(buffer, 0, buffer_size);
    ssize_t bytes_received = recvfrom(_socket, buffer, buffer_size - 1, 0, (struct sockaddr*)&client_addr, &addr_len);
    if (bytes_received < 0) {
        std::cerr << "[SERVER] Erreur lors de la réception: " << NetworkSocket::getLastErrorMessage() << std::endl;
        return -1;

    }
    return bytes_received;
}

void UdpSocket::sendTo(const char* data, size_t length, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    ssize_t bytes_sent = sendto(_socket, data, length, 0, (struct sockaddr*)&client_addr, addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[SERVER] Erreur lors de l'envoi: " << NetworkSocket::getLastErrorMessage() << std::endl;
    }
}
