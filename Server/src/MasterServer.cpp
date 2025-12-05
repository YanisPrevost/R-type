/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** MasterServer.cpp - Implementation of MasterServer
*/

#include "../include/MasterServer.hpp"
#include "../include/ServerCore.hpp"
#include <iostream>
#include <algorithm>

MasterServer::MasterServer(int port, bool debugMode) : _socket(port, debugMode), _debugMode(debugMode), _running(false), _basePort(port)
{
    _socket.bind();
    if (_debugMode) {
        std::cout << "[MASTER] Master Server initialized on port " << port << std::endl;
    }
}

MasterServer::~MasterServer()
{
    stop();
}

void MasterServer::stop()
{
    _running = false;

    std::lock_guard<std::mutex> lock(_lobbiesMutex);
    for (auto& [port, instance] : _lobbies) {
        if (instance.thread.joinable()) {
            instance.thread.detach();
        }
    }
    _lobbies.clear();
}

void MasterServer::run()
{
    _running = true;
    std::cout << "[MASTER] Listening for lobby requests..." << std::endl;

    // Create a default public lobby
    struct sockaddr_in dummyAddr = {};
    createLobby("Public Lobby", dummyAddr, 0);

    char buffer[4096];
    struct sockaddr_in clientAddr;
    socklen_t addrLen = sizeof(clientAddr);

    while (_running) {
        try {
            std::memset(buffer, 0, sizeof(buffer));
            addrLen = sizeof(clientAddr);
            ssize_t bytesReceived = _socket.receiveFrom(buffer, sizeof(buffer), clientAddr, addrLen);

            if (bytesReceived > 0) {
                std::vector<uint8_t> data(buffer, buffer + bytesReceived);
                handlePacket(data, clientAddr, addrLen);
            }
        } catch (const std::exception& e) {
            std::cerr << "[MASTER] Error in run loop: " << e.what() << std::endl;
        }
    }
}

void MasterServer::handlePacket(const std::vector<uint8_t>& data, struct sockaddr_in& senderAddr, socklen_t addrLen)
{
    try {
        BINARY::MessageType type = BINARY::BinaryProtocol::getMessageType(data.data(), data.size());

        switch (type) {
            case BINARY::MessageType::HELLO: {
                auto response = BINARY::BinaryProtocol::serializeHello();
                _socket.sendTo(reinterpret_cast<const char*>(response.data()), response.size(), senderAddr, addrLen);
                break;
            }
            case BINARY::MessageType::REQ_LOBBY_LIST:
                sendLobbyList(senderAddr, addrLen);
                break;
            case BINARY::MessageType::REQ_CREATE_LOBBY: {
                std::string name = BINARY::BinaryProtocol::deserializeReqCreateLobby(data.data(), data.size());
                createLobby(name, senderAddr, addrLen);
                break;
            }
            case BINARY::MessageType::PING:
                break;
            case BINARY::MessageType::DISCONNECT:
                break;
            default:
                if (_debugMode) {
                    std::cout << "[MASTER] Received unknown or unhandled packet type: " << static_cast<int>(type) << std::endl;
                }
                break;
        }
    } catch (const std::exception& e) {
        std::cerr << "[MASTER] Protocol error: " << e.what() << std::endl;
    }
}

void MasterServer::createLobby(const std::string& name, struct sockaddr_in& requester, socklen_t addrLen)
{
    std::lock_guard<std::mutex> lock(_lobbiesMutex);
    uint16_t newPort = findAvailablePort();

    if (_debugMode) {
        std::cout << "[MASTER] Creating lobby '" << name << "' on port " << newPort << std::endl;
    }

    BINARY::LobbyInfo info;
    info.port = newPort;
    info.name = name;
    info.currentPlayers = 0;
    info.maxPlayers = 5;

    auto playerCount = std::make_shared<std::atomic<int>>(0);
    auto gameStarted = std::make_shared<std::atomic<bool>>(false);

    // Launch ServerCore in a new thread
    std::thread lobbyThread([newPort, this, playerCount, gameStarted]() {
        try {
            ServerCore gameServer(newPort, _debugMode, playerCount, gameStarted);
            gameServer.run();
        } catch (const std::exception& e) {
            std::cerr << "[LOBBY " << newPort << "] Crashed: " << e.what() << std::endl;
        }
    });

    LobbyInstance instance;
    instance.thread = std::move(lobbyThread);
    instance.info = info;
    instance.playerCount = playerCount;
    instance.gameStarted = gameStarted;
    instance.isRunning = true;

    _lobbies[newPort] = std::move(instance);

    if (addrLen > 0) {
        auto response = BINARY::BinaryProtocol::serializeResLobbyCreated(newPort);
        _socket.sendTo(reinterpret_cast<const char*>(response.data()), response.size(), requester, addrLen);
    }
}

void MasterServer::sendLobbyList(struct sockaddr_in& requester, socklen_t addrLen)
{
    std::lock_guard<std::mutex> lock(_lobbiesMutex);
    std::vector<BINARY::LobbyInfo> list;

    for (auto& [port, instance] : _lobbies) {
        if (instance.gameStarted && instance.gameStarted->load()) {
            continue; // Skip lobbies where game has started
        }
        if (instance.playerCount) {
            instance.info.currentPlayers = static_cast<uint8_t>(instance.playerCount->load());
        }
        list.push_back(instance.info);
    }

    auto response = BINARY::BinaryProtocol::serializeResLobbyList(list);
    _socket.sendTo(reinterpret_cast<const char*>(response.data()), response.size(), requester, addrLen);

    if (_debugMode) {
        std::cout << "[MASTER] Sent lobby list (" << list.size() << " lobbies)" << std::endl;
    }
}

uint16_t MasterServer::findAvailablePort()
{
    uint16_t candidate = _basePort + 1;
    while (_lobbies.find(candidate) != _lobbies.end()) {
        candidate++;
    }
    return candidate;
}
