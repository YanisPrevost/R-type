/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** rtype_server.cpp
*/

#include "../include/rtype_server.hpp"

RTypeServer::RTypeServer(int port, bool debug_mode) : _port(port), _is_debug_mode(debug_mode), _next_client_id(1)
{
    _server_sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (_server_sock == -1) {
        throw std::runtime_error("Erreur lors de la création du socket: " + std::string(strerror(errno)));
    }
    memset(&_server_addr, 0, sizeof(_server_addr));
    _server_addr.sin_family = AF_INET;
    _server_addr.sin_port = htons(_port);
    _server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(_server_sock, (struct sockaddr*)&_server_addr, sizeof(_server_addr)) < 0) {
        close(_server_sock);
        throw std::runtime_error("Erreur lors du bind: " + std::string(strerror(errno)));
    }
    std::cout << "[SERVER] Serveur UDP démarré sur le port " << _port << std::endl;
}

RTypeServer::~RTypeServer()
{
    close(_server_sock);
    std::cout << "[SERVER] Serveur arrêté" << std::endl;
}

bool RTypeServer::isSameAddress(const struct sockaddr_in& addr1, const struct sockaddr_in& addr2)
{
    return (addr1.sin_addr.s_addr == addr2.sin_addr.s_addr && addr1.sin_port == addr2.sin_port);
}

int RTypeServer::findOrCreateClient(const struct sockaddr_in& client_addr)
{
    for (auto& pair : _clients) {
        if (isSameAddress(pair.second.address, client_addr)) {
            pair.second.last_activity = std::chrono::steady_clock::now();
            return pair.second.client_id;
        }
    }
    ClientInfo new_client;
    new_client.address = client_addr;
    new_client.addr_len = sizeof(client_addr);
    new_client.client_id = _next_client_id++;
    new_client.connected = true;
    new_client.last_activity = std::chrono::steady_clock::now();

    _clients[new_client.client_id] = new_client;

    std::cout << "[SERVER] Nouveau client connecté - ID: " << new_client.client_id << std::endl;

    return new_client.client_id;
}

void RTypeServer::sendToClient(const std::string& message, const struct sockaddr_in& client_addr, socklen_t addr_len)
{
    ssize_t bytes_sent = sendto(_server_sock, message.c_str(), message.length(), 0, (struct sockaddr*)&client_addr, addr_len);

    if (bytes_sent < 0) {
        std::cerr << "[SERVER] Erreur lors de l'envoi: " << strerror(errno) << std::endl;
    } else {
        std::cout << "[SERVER] Message envoyé: " << message;
    }
}

void RTypeServer::handleClientMessage(char* buffer, ssize_t bytes_received, struct sockaddr_in& client_addr, socklen_t addr_len)
{
    buffer[bytes_received] = '\0';
    std::string message(buffer);
    std::cout << "[SERVER] Message reçu: " << message;
    int client_id = findOrCreateClient(client_addr);

    if (message.find("CONNECT") == 0) {
        std::string response = "HELLO\r\n";
        sendToClient(response, client_addr, addr_len);
        response = "ID:" + std::to_string(client_id) + "\r\n";
        sendToClient(response, client_addr, addr_len);
        broadcastPlayerCount();
    } else if (message.find("DISCONNECT") == 0) {
        std::cout << "[SERVER] Client " << client_id << " demande la déconnexion" << std::endl;
        disconnectClient(client_id);
        std::string response = "BYE\r\n";
        sendToClient(response, client_addr, addr_len);
        broadcastPlayerCount();
    }
}

void RTypeServer::disconnectClient(int client_id)
{
    auto it = _clients.find(client_id);
    if (it != _clients.end()) {
        std::cout << "[SERVER] Client " << client_id << " déconnecté" << std::endl;
        _clients.erase(it);
    }
}

void RTypeServer::broadcastPlayerCount()
{
    std::string message = "PLAYERS:" + std::to_string(_clients.size()) + "\r\n";
    for (auto& pair : _clients) {
        sendToClient(message, pair.second.address, pair.second.addr_len);
    }
}

void RTypeServer::run()
{
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);

    std::cout << "[SERVER] En attente de connexions..." << std::endl;
    while (true) {
        memset(buffer, 0, BUFFER_SIZE);
        ssize_t bytes_received = recvfrom(_server_sock, buffer, BUFFER_SIZE - 1, 0, (struct sockaddr*)&client_addr, &addr_len);
        if (bytes_received < 0) {
            std::cerr << "[SERVER] Erreur lors de la réception: " << strerror(errno) << std::endl;
            continue;
        }
        if (bytes_received > 0) {
            handleClientMessage(buffer, bytes_received, client_addr, addr_len);
        }
    }
}
