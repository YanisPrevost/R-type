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
    _network_manager = std::make_unique<UdpNetworkManager>(debug_mode);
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

    _network_manager = std::make_unique<UdpNetworkManager>(_is_debug_mode);

    try {
        _network_manager->setDestination(ip, port);
    } catch (const std::exception& e) {
        throw std::runtime_error("Erreur lors de la configuration de la destination: " + std::string(e.what()));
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
    _network_manager->send(data);
}

void ManageClient::receiveData()
{
    char buffer[BUFFER_SIZE];

    ssize_t bytes_received = _network_manager->receive(buffer, BUFFER_SIZE);
    if (bytes_received < 0) {
        return;
    }
    if (bytes_received > 0) {
        _data_manager->handleReceivedData(buffer, bytes_received);
    }
}

void ManageClient::networkLoop()
{
    while (_running) {
        if (_network_manager->waitForData(100)) {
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
    _network_manager->close();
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
