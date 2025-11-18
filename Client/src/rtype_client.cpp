/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_client.cpp
*/

#include "../include/rtype_client.hpp"

RTypeClient::RTypeClient(bool debug_mode) : _running(false), _connected(false), _client_id(-1), _is_debug_mode(debug_mode)
{
    _server_addr_len = sizeof(_server_addr);
}

RTypeClient::~RTypeClient()
{
    stop();
}

void RTypeClient::connectToServer(const std::string& ip, int port)
{
    _server_ip = ip;
    _server_port = port;
    _sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (_sock < 0) {
        throw std::runtime_error("Erreur lors de la création du socket");
    }
    memset(&_server_addr, 0, sizeof(_server_addr));
    _server_addr.sin_family = AF_INET;
    _server_addr.sin_port = htons(_server_port);
    if (inet_pton(AF_INET, _server_ip.c_str(), &_server_addr.sin_addr) <= 0) {
        close(_sock);
        throw std::runtime_error("Adresse IP invalide");
    }
    std::cout << "[CLIENT] Tentative de connexion à " << ip << ":" << port << std::endl;
    sendMessage("CONNECT\r\n");
    _running = true;
    _network_thread = std::thread(&RTypeClient::networkLoop, this);
    std::cout << "[CLIENT] Connexion en cours..." << std::endl;
}

void RTypeClient::sendMessage(const std::string& message)
{
    ssize_t bytes_sent = sendto(_sock, message.c_str(), message.length(), 0, (struct sockaddr*)&_server_addr, _server_addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[CLIENT] Erreur lors de l'envoi: " << strerror(errno) << std::endl;
    } else {
        std::cout << "[CLIENT] Message envoyé: " << message;
    }
}

void RTypeClient::processMessage(const std::string& message)
{
    std::cout << "[CLIENT] Message reçu: " << message << std::endl;

    if (message.find("HELLO") == 0) {
        std::cout << "[CLIENT] Message HELLO reçu du serveur" << std::endl;
        _connected = true;
    } else if (message.find("ID:") == 0) {
        std::string id_str = message.substr(3);
        _client_id = std::stoi(id_str);
        std::cout << "[CLIENT] ID reçu: " << _client_id << std::endl;
    } else if (message.find("BYE") == 0) {
        std::cout << "[CLIENT] Déconnexion confirmée par le serveur" << std::endl;
        _connected = false;
    }
}

void RTypeClient::networkLoop()
{
    char buffer[BUFFER_SIZE];

    while (_running) {
        memset(buffer, 0, BUFFER_SIZE);
        struct timeval tv;
        tv.tv_sec = 0;
        tv.tv_usec = 100000;
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(_sock, &readfds);
        int activity = select(_sock + 1, &readfds, nullptr, nullptr, &tv);
        if (activity < 0) {
            std::cerr << "[CLIENT] Erreur select: " << strerror(errno) << std::endl;
            break;
        }
        if (activity == 0) {
            continue;
        }
        if (FD_ISSET(_sock, &readfds)) {
            ssize_t bytes_received = recvfrom(_sock, buffer, BUFFER_SIZE - 1, 0, nullptr, nullptr);
            if (bytes_received < 0) {
                std::cerr << "[CLIENT] Erreur lors de la réception: " << strerror(errno) << std::endl;
                continue;
            }
            if (bytes_received > 0) {
                buffer[bytes_received] = '\0';
                _network_buffer += buffer;
                size_t pos = 0;
                while ((pos = _network_buffer.find("\r\n")) != std::string::npos || (pos = _network_buffer.find("\n")) != std::string::npos) {
                    std::string complete_msg = _network_buffer.substr(0, pos);
                    if (!complete_msg.empty() && complete_msg.back() == '\r') {
                        complete_msg.pop_back();
                    }
                    size_t erase_len = pos + (_network_buffer[pos] == '\r' ? 2 : 1);
                    _network_buffer.erase(0, erase_len);
                    if (!complete_msg.empty()) {
                        processMessage(complete_msg);
                    }
                }
            }
        }
    }
}

void RTypeClient::stop()
{
    if (!_running) { return;}
    if (_connected) {
        sendMessage("DISCONNECT\r\n");
        std::cout << "[CLIENT] Déconnexion..." << std::endl;
    }
    _running = false;
    _connected = false;
    if (_network_thread.joinable()) {
        _network_thread.join();
    }
    if (_sock >= 0) {
        close(_sock);
        _sock = -1;
    }
    std::cout << "[CLIENT] Déconnecté" << std::endl;
}
