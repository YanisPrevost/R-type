/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ManageClient.cpp
*/

#include "../../include/Network/ManageClient.hpp"

ManageClient::ManageClient(bool debug_mode)
    : _running(false), _connected(false), _client_id(-1), _is_debug_mode(debug_mode)
{
    _server_addr_len = sizeof(_server_addr);
    _data_manager = std::make_unique<ManageData>(_network_buffer, _connected, _client_id, debug_mode);
}

ManageClient::~ManageClient()
{
    stop();
}

void ManageClient::connectToServer(const std::string& ip, int port)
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
    _network_thread = std::thread(&ManageClient::networkLoop, this);
    std::cout << "[CLIENT] Connexion en cours..." << std::endl;
}

void ManageClient::sendMessage(const std::string& message)
{
    ssize_t bytes_sent = sendto(_sock, message.c_str(), message.length(), 0,
        (struct sockaddr*)&_server_addr, _server_addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[CLIENT] Erreur lors de l'envoi: " << strerror(errno) << std::endl;
    } else if (_is_debug_mode) {
        std::cout << "[CLIENT] Message envoyé: " << message;
    }
}

void ManageClient::receiveData()
{
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    ssize_t bytes_received = recvfrom(_sock, buffer, BUFFER_SIZE - 1, 0, nullptr, nullptr);
    if (bytes_received < 0) {
        std::cerr << "[CLIENT] Erreur lors de la réception: " << strerror(errno) << std::endl;
        return;
    }
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        _data_manager->handleReceivedData(buffer, bytes_received);
    }
}

void ManageClient::networkLoop()
{
    while (_running) {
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
            receiveData();
        }
    }
}

void ManageClient::stop()
{
    if (!_running) {
        return;
    }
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

void ManageClient::setPlayerCountCallback(std::function<void(int)> callback)
{
    if (_data_manager) {
        _data_manager->setPlayerCountCallback(callback);
    }
}

void ManageClient::setShipPositionCallback(std::function<void(float, float)> callback)
{
    if (_data_manager) {
        _data_manager->setShipPositionCallback(callback);
    }
}

void ManageClient::setShipsUpdateCallback(std::function<void(const std::map<int, ShipData>&)> callback)
{
    if (_data_manager) {
        _data_manager->setShipsUpdateCallback(callback);
    }
}
