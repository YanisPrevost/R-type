/*
** EPITECH PROJECT, 2024
** R-Type
** File description:
** ManageClient.cpp
*/

#include "../../include/Network/ManageClient.hpp"

ManageClient::ManageClient(bool debug_mode)
    : _sock(-1), _running(false), _connected(false), _client_id(-1), _is_debug_mode(debug_mode)
{
    NetworkSocket::initializeNetworking();
    _server_addr_len = sizeof(_server_addr);
    _data_manager = std::make_unique<ManageData>(_connected, _client_id, debug_mode);
}

ManageClient::~ManageClient()
{
    stop();
}

void ManageClient::connectToServer(const std::string& ip, int port)
{
    if (_running) { stop(); }
    _server_ip = ip;
    _server_port = port;

    _sock = NetworkSocket::createUdpSocket();

    memset(&_server_addr, 0, sizeof(_server_addr));
    _server_addr.sin_family = AF_INET;
    _server_addr.sin_port = htons(_server_port);

    if (inet_pton(AF_INET, _server_ip.c_str(), &_server_addr.sin_addr) <= 0) {
        NetworkSocket::closeSocket(_sock);
        throw std::runtime_error("Adresse IP invalide");
    }

    if (_data_manager) {
        _data_manager->reset();
    }
    std::cout << "[CLIENT] Tentative de connexion à " << ip << ":" << port << std::endl;
    auto hello_data = BINARY::BinaryProtocol::serializeHello();
    sendBinaryMessage(hello_data);
    _running = true;
    _network_thread = std::thread(&ManageClient::networkLoop, this);
    std::cout << "[CLIENT] Connexion en cours..." << std::endl;
}

void ManageClient::sendBinaryMessage(const std::vector<uint8_t>& data)
{
    ssize_t bytes_sent = sendto(_sock, reinterpret_cast<const char*>(data.data()), data.size(), 0,
        (struct sockaddr*)&_server_addr, _server_addr_len);
    if (bytes_sent < 0) {
        std::cerr << "[CLIENT] Erreur lors de l'envoi: " << NetworkSocket::getLastErrorMessage() << std::endl;
    }
}

void ManageClient::receiveData()
{
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    ssize_t bytes_received = recvfrom(_sock, buffer, BUFFER_SIZE - 1, 0, nullptr, nullptr);
    if (bytes_received < 0) {
        std::cerr << "[CLIENT] Erreur lors de la réception: " << NetworkSocket::getLastErrorMessage() << std::endl;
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
            std::cerr << "[CLIENT] Erreur select: " << NetworkSocket::getLastErrorMessage() << std::endl;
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
    if (!_running) { return; }
    if (_connected) {
        auto disconnect_data = BINARY::BinaryProtocol::serializeDisconnect();
        sendBinaryMessage(disconnect_data);
        std::cout << "[CLIENT] Déconnexion..." << std::endl;
    }
    _running = false;
    _connected = false;
    if (_network_thread.joinable()) {
        _network_thread.join();
    }
    if (NetworkSocket::isValid(_sock)) {
        NetworkSocket::closeSocket(_sock);
        _sock = NetworkSocket::INVALID_SOCKET_VALUE;
    }
    std::cout << "[CLIENT] Déconnecté" << std::endl;
}

void ManageClient::sendPing()
{
    if (!_connected) return;
    auto now = std::chrono::system_clock::now().time_since_epoch();
    uint64_t timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(now).count();
    auto ping_msg = BINARY::BinaryProtocol::serializePing(timestamp);
    sendBinaryMessage(ping_msg);
}

void ManageClient::sendChatMessage(const std::string& message)
{
    if (!_connected) {
        std::cerr << "[CLIENT] Impossible d'envoyer le message : non connecté" << std::endl;
        return;
    }
    if (message.empty()) {
        return;
    }
    auto chat_data = BINARY::BinaryProtocol::serializeChatMessage(message);
    sendBinaryMessage(chat_data);
}

void ManageClient::sendReady(bool ready)
{
    if (!_connected) {
        std::cerr << "[CLIENT] Impossible d'envoyer ready : non connecté" << std::endl;
        return;
    }
    auto ready_data = BINARY::BinaryProtocol::serializeReady(ready);
    sendBinaryMessage(ready_data);
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Ready envoyé : " << (ready ? "true" : "false") << std::endl;
    }
}

void ManageClient::sendFriendlyFireToggle(bool enabled)
{
    if (!_connected) {
        std::cerr << "[CLIENT] Impossible d'envoyer friendly fire toggle : non connecté" << std::endl;
        return;
    }
    auto ff_data = BINARY::BinaryProtocol::serializeFriendlyFireToggle(enabled);
    sendBinaryMessage(ff_data);
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Friendly fire toggle envoyé : " << (enabled ? "enabled" : "disabled") << std::endl;
    }
}

void ManageClient::sendPlayerHats(const std::map<int, uint8_t>& hats)
{
    if (!_connected) {
        std::cerr << "[CLIENT] Impossible d'envoyer les hats : non connecté" << std::endl;
        return;
    }
    std::vector<BINARY::PlayerHatData> hat_list;
    for (const auto& [player_id, hat_id] : hats) {
        BINARY::PlayerHatData hat;
        hat.player_id = player_id;
        hat.hat_id = hat_id;
        hat_list.push_back(hat);
    }
    auto hat_data = BINARY::BinaryProtocol::serializePlayerHats(hat_list);
    sendBinaryMessage(hat_data);
    if (_is_debug_mode) {
        std::cout << "[CLIENT] Player hats envoyés: " << hats.size() << " joueurs" << std::endl;
    }
}

void ManageClient::requestLobbyList()
{
    auto data = BINARY::BinaryProtocol::serializeReqLobbyList();
    sendBinaryMessage(data);
}

void ManageClient::requestCreateLobby(const std::string& name)
{
    auto data = BINARY::BinaryProtocol::serializeReqCreateLobby(name);
    sendBinaryMessage(data);
}
