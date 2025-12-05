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
        if (instance.shouldStop) {
            instance.shouldStop->store(true);
        }
    }
    for (auto& [port, instance] : _lobbies) {
        if (instance.thread.joinable()) {
            instance.thread.join();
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
            cleanupFinishedLobbies();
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

void MasterServer::cleanupFinishedLobbies()
{
    std::lock_guard<std::mutex> lock(_lobbiesMutex);
    std::vector<uint16_t> toRemove;

    for (auto& [port, instance] : _lobbies) {
        // Remove lobbies where game has started and all players have left
        if (instance.gameStarted && instance.gameStarted->load() &&
            instance.playerCount && instance.playerCount->load() == 0) {
            toRemove.push_back(port);
        }
    }
    for (uint16_t port : toRemove) {
        if (_debugMode)
            std::cout << "[MASTER] Cleaning up finished lobby on port " << port << std::endl;
        auto& instance = _lobbies[port];
        if (instance.shouldStop) {
            instance.shouldStop->store(true);
        }
        if (instance.thread.joinable()) {
            instance.thread.join();
        }
        _lobbies.erase(port);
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
    BINARY::LobbyInfo info = createLobbyInfo(name, newPort);

    auto playerCount = std::make_shared<std::atomic<int>>(0);
    auto gameStarted = std::make_shared<std::atomic<bool>>(false);
    auto shouldStop = std::make_shared<std::atomic<bool>>(false);
    std::thread lobbyThread = std::thread([this, newPort, playerCount, gameStarted, shouldStop]() {
        launchLobbyThread(newPort, playerCount, gameStarted, shouldStop);
    });
    LobbyInstance instance;
    instance.thread = std::move(lobbyThread);
    instance.info = info;
    instance.playerCount = playerCount;
    instance.gameStarted = gameStarted;
    instance.shouldStop = shouldStop;
    instance.isRunning = true;

    if (_debugMode) {
        std::cout << "[MASTER] Creating lobby '" << name << "' on port " << newPort << std::endl;
    }
    _lobbies[newPort] = std::move(instance);
    if (addrLen > 0) {
        sendLobbyCreatedResponse(newPort, requester, addrLen);
    }
}

BINARY::LobbyInfo MasterServer::createLobbyInfo(const std::string& name, uint16_t port)
{
    BINARY::LobbyInfo info;
    info.port = port;
    info.name = name;
    info.currentPlayers = 0;
    info.maxPlayers = 5;
    return info;
}

void MasterServer::launchLobbyThread(uint16_t port,
    std::shared_ptr<std::atomic<int>> playerCount,
    std::shared_ptr<std::atomic<bool>> gameStarted,
    std::shared_ptr<std::atomic<bool>> shouldStop)
{
    try {
        ServerCore gameServer(port, _debugMode, playerCount, gameStarted, shouldStop);
        gameServer.run();
    } catch (const std::exception& e) {
        std::cerr << "[LOBBY " << port << "] Crashed: " << e.what() << std::endl;
    }
}

void MasterServer::sendLobbyCreatedResponse(uint16_t port, struct sockaddr_in& requester, socklen_t addrLen)
{
    auto response = BINARY::BinaryProtocol::serializeResLobbyCreated(port);
    _socket.sendTo(reinterpret_cast<const char*>(response.data()), response.size(), requester, addrLen);
}

void MasterServer::sendLobbyList(struct sockaddr_in& requester, socklen_t addrLen)
{
    std::lock_guard<std::mutex> lock(_lobbiesMutex);
    std::vector<BINARY::LobbyInfo> list;

    for (auto& [port, instance] : _lobbies) {
        if (instance.gameStarted && instance.gameStarted->load()) {
            continue;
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
