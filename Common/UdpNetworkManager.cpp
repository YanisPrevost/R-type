/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** UdpNetworkManager.cpp - Implémentation de la classe commune réseau UDP
*/

#include "UdpNetworkManager.hpp"

UdpNetworkManager::UdpNetworkManager(bool debug_mode) : _socket(NetworkSocket::INVALID_SOCKET_VALUE), _port(0), _is_server(false), _is_bound(false), _debug_mode(debug_mode)
{
    NetworkSocket::initializeNetworking();
    _socket = NetworkSocket::createUdpSocket();

    if (!NetworkSocket::isValid(_socket)) {
        throw std::runtime_error("Impossible de créer le socket UDP: " + NetworkSocket::getLastErrorMessage());
    }
    memset(&_address, 0, sizeof(_address));
    if (_debug_mode) {
        std::cout << "[UDP] Socket UDP créé en mode client" << std::endl;
    }
}

UdpNetworkManager::UdpNetworkManager(int port, bool debug_mode) : _socket(NetworkSocket::INVALID_SOCKET_VALUE), _port(port), _is_server(true), _is_bound(false), _debug_mode(debug_mode)
{
    NetworkSocket::initializeNetworking();
    _socket = NetworkSocket::createUdpSocket();

    if (!NetworkSocket::isValid(_socket)) {
        throw std::runtime_error("Impossible de créer le socket UDP: " + NetworkSocket::getLastErrorMessage());
    }
    memset(&_address, 0, sizeof(_address));
    _address.sin_family = AF_INET;
    _address.sin_port = htons(_port);
    _address.sin_addr.s_addr = INADDR_ANY;
    if (_debug_mode) {
        std::cout << "[UDP] Socket UDP créé en mode serveur sur port " << _port << std::endl;
    }
}

UdpNetworkManager::~UdpNetworkManager()
{
    close();
}

void UdpNetworkManager::bind()
{
    if (!_is_server) {
        throw std::runtime_error("bind() ne peut être appelé qu'en mode serveur");
    }
    if (_is_bound) {
        if (_debug_mode) {
            std::cout << "[UDP] Socket déjà lié" << std::endl;
        }
        return;
    }
    if (::bind(_socket, (struct sockaddr*)&_address, sizeof(_address)) < 0) {
        throw std::runtime_error("Erreur lors du bind sur le port " + std::to_string(_port) + ": " + NetworkSocket::getLastErrorMessage());
    }
    _is_bound = true;

    if (_debug_mode) {
        std::cout << "[UDP] Socket lié sur le port " << _port << std::endl;
    }
}

void UdpNetworkManager::setDestination(const std::string& ip, int port)
{
    memset(&_address, 0, sizeof(_address));
    _address.sin_family = AF_INET;
    _address.sin_port = htons(port);
    _port = port;

    if (inet_pton(AF_INET, ip.c_str(), &_address.sin_addr) <= 0) {
        throw std::runtime_error("Adresse IP invalide: " + ip);
    }

    if (_debug_mode) {
        std::cout << "[UDP] Destination configurée: " << ip << ":" << port << std::endl;
    }
}

ssize_t UdpNetworkManager::sendTo(const char* data, size_t length, const struct sockaddr_in& dest_addr, socklen_t addr_len)
{
    if (!NetworkSocket::isValid(_socket)) {
        std::cerr << "[UDP] Erreur: socket invalide" << std::endl;
        return -1;
    }
    ssize_t bytes_sent = sendto(_socket, data, length, 0, (struct sockaddr*)&dest_addr, addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[UDP] Erreur lors de l'envoi: " << NetworkSocket::getLastErrorMessage() << std::endl;
        return -1;
    }
    if (_debug_mode) {
        std::cout << "[UDP] " << bytes_sent << " bytes envoyés" << std::endl;
    }
    return bytes_sent;
}

ssize_t UdpNetworkManager::sendTo(const std::vector<uint8_t>& data, const struct sockaddr_in& dest_addr, socklen_t addr_len)
{
    return sendTo(reinterpret_cast<const char*>(data.data()), data.size(), dest_addr, addr_len);
}

ssize_t UdpNetworkManager::send(const char* data, size_t length)
{
    if (_is_server) {
        throw std::runtime_error("send() sans adresse ne peut être utilisé qu'en mode client. Utilisez sendTo() en mode serveur.");
    }

    return sendTo(data, length, _address, sizeof(_address));
}

ssize_t UdpNetworkManager::send(const std::vector<uint8_t>& data)
{
    return send(reinterpret_cast<const char*>(data.data()), data.size());
}

ssize_t UdpNetworkManager::receiveFrom(char* buffer, size_t buffer_size, struct sockaddr_in& src_addr, socklen_t& addr_len)
{
    if (!NetworkSocket::isValid(_socket)) {
        std::cerr << "[UDP] Erreur: socket invalide" << std::endl;
        return -1;
    }
    memset(buffer, 0, buffer_size);
    ssize_t bytes_received = recvfrom(_socket, buffer, buffer_size - 1, 0, (struct sockaddr*)&src_addr, &addr_len);
    if (bytes_received < 0) {
        std::cerr << "[UDP] Erreur lors de la réception: " << NetworkSocket::getLastErrorMessage() << std::endl;
        return -1;
    }
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        if (_debug_mode) {
            std::cout << "[UDP] " << bytes_received << " bytes reçus" << std::endl;
        }
    }
    return bytes_received;
}

ssize_t UdpNetworkManager::receive(char* buffer, size_t buffer_size)
{
    struct sockaddr_in temp_addr;
    socklen_t addr_len = sizeof(temp_addr);

    return receiveFrom(buffer, buffer_size, temp_addr, addr_len);
}

bool UdpNetworkManager::waitForData(int timeout_ms)
{
    if (!NetworkSocket::isValid(_socket)) {
        return false;
    }

    struct timeval tv;
    tv.tv_sec = timeout_ms / 1000;
    tv.tv_usec = (timeout_ms % 1000) * 1000;

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(_socket, &readfds);

    int activity = select(_socket + 1, &readfds, nullptr, nullptr, &tv);
    if (activity < 0) {
        if (_debug_mode) {
            std::cerr << "[UDP] Erreur select: " << NetworkSocket::getLastErrorMessage() << std::endl;
        }
        return false;
    }
    if (activity == 0) {
        return false;
    }
     return FD_ISSET(_socket, &readfds);
}

void UdpNetworkManager::close()
{
    if (NetworkSocket::isValid(_socket)) {
        NetworkSocket::closeSocket(_socket);
        _socket = NetworkSocket::INVALID_SOCKET_VALUE;
        _is_bound = false;
        if (_debug_mode) {
            std::cout << "[UDP] Socket fermé" << std::endl;
        }
    }
}
