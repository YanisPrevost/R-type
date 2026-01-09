/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpSocket.cpp
*/

#include "../../include/Network/UdpSocket.hpp"
#include <stdexcept>

UdpSocket::UdpSocket(int port, bool debug_mode) : _port(port)
{
    _network_manager = std::make_unique<UdpNetworkManager>(port, debug_mode);
}

UdpSocket::~UdpSocket()
{
}

void UdpSocket::bind()
{
    _network_manager->bind();
}

ssize_t UdpSocket::receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& client_addr, socklen_t& addr_len)
{
    return _network_manager->receiveFrom(buffer, buffer_size, client_addr, addr_len);
}

void UdpSocket::sendTo(const char* data, size_t length, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    _network_manager->sendTo(data, length, client_addr, addr_len);
}
