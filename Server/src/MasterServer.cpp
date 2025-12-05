/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** MasterServer.cpp - Implementation of MasterServer
*/

#include "../include/MasterServer.hpp"
#include <iostream>

MasterServer::MasterServer(int port, bool debugMode)
    : _socket(port, debugMode), _debugMode(debugMode), _running(false), _basePort(port)
{
    _socket.bind();
    _lobbyManager = std::make_unique<LobbyManager>(port, debugMode);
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
    if (_lobbyManager) {
        _lobbyManager->stopAll();
    }
}

bool MasterServer::waitForNetworkActivity()
{
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(_socket.getSocket(), &readfds);
    struct timeval tv;
    tv.tv_sec = 0;
    tv.tv_usec = 100000;
    int activity = select(_socket.getSocket() + 1, &readfds, nullptr, nullptr, &tv);

    if (activity < 0 && _running) {
        std::cerr << "[MASTER] Error in select" << std::endl;
        return false;
    }
    return activity > 0 && FD_ISSET(_socket.getSocket(), &readfds);
}

void MasterServer::processIncomingData(char* buffer, struct sockaddr_in& clientAddr, socklen_t& addrLen)
{
    std::memset(buffer, 0, 4096);
    addrLen = sizeof(clientAddr);
    ssize_t bytesReceived = _socket.receiveFrom(buffer, 4096, clientAddr, addrLen);

    if (bytesReceived > 0) {
        std::vector<uint8_t> data(buffer, buffer + bytesReceived);
        handlePacket(data, clientAddr, addrLen);
    }
}

void MasterServer::run()
{
    _running = true;
    std::cout << "[MASTER] Listening for lobby requests..." << std::endl;

    // Create a default public lobby
    _lobbyManager->createLobby("Public Lobby");

    char buffer[4096];
    struct sockaddr_in clientAddr;
    socklen_t addrLen = sizeof(clientAddr);
    auto lastCleanup = std::chrono::steady_clock::now();
    const auto cleanupInterval = std::chrono::seconds(2);

    while (_running) {
        try {
            auto now = std::chrono::steady_clock::now();
            if (now - lastCleanup >= cleanupInterval) {
                _lobbyManager->cleanupFinishedLobbies();
                lastCleanup = now;
            }
            if (waitForNetworkActivity()) {
                processIncomingData(buffer, clientAddr, addrLen);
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
                if (_debugMode)
                    std::cout << "[MASTER] Received unknown or unhandled packet type: " << static_cast<int>(type) << std::endl;
                break;
        }
    } catch (const std::exception& e) {
        std::cerr << "[MASTER] Protocol error: " << e.what() << std::endl;
    }
}

void MasterServer::createLobby(const std::string& name, struct sockaddr_in& requester, socklen_t addrLen)
{
    uint16_t newPort = 0;
    _lobbyManager->createLobby(name, &newPort);

    if (addrLen > 0 && newPort != 0) {
        sendLobbyCreatedResponse(newPort, requester, addrLen);
    }
}

void MasterServer::sendLobbyCreatedResponse(uint16_t port, struct sockaddr_in& requester, socklen_t addrLen)
{
    auto response = BINARY::BinaryProtocol::serializeResLobbyCreated(port);
    _socket.sendTo(reinterpret_cast<const char*>(response.data()), response.size(), requester, addrLen);
}

void MasterServer::sendLobbyList(struct sockaddr_in& requester, socklen_t addrLen)
{
    std::vector<BINARY::LobbyInfo> list = _lobbyManager->getLobbyList();
    auto response = BINARY::BinaryProtocol::serializeResLobbyList(list);
    _socket.sendTo(reinterpret_cast<const char*>(response.data()), response.size(), requester, addrLen);

    if (_debugMode) {
        std::cout << "[MASTER] Sent lobby list (" << list.size() << " lobbies)" << std::endl;
    }
}
