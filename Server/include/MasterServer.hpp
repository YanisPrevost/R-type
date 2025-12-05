/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** MasterServer.hpp - Manages lobbies and game instances
*/

#pragma once

#include <thread>
#include <vector>
#include <mutex>
#include <atomic>
#include <memory>
#include "Network/UdpSocket.hpp"
#include "LobbyManager.hpp"
#include "../../Common/BinaryProtocol.hpp"

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#else
    #include <netinet/in.h>
    #include <arpa/inet.h>
#endif

class MasterServer {
    public:
        MasterServer(int port, bool debugMode = false);
        ~MasterServer();

        void run();
        void stop();

    private:
        void handlePacket(const std::vector<uint8_t>& data, struct sockaddr_in& senderAddr, socklen_t addrLen);
        void createLobby(const std::string& name, struct sockaddr_in& requester, socklen_t addrLen);
        void sendLobbyList(struct sockaddr_in& requester, socklen_t addrLen);
        bool waitForNetworkActivity();
        void processIncomingData(char* buffer, struct sockaddr_in& clientAddr, socklen_t& addrLen);
        void sendLobbyCreatedResponse(uint16_t port, struct sockaddr_in& requester, socklen_t addrLen);

        UdpSocket _socket;
        bool _debugMode;
        std::atomic<bool> _running;
        uint16_t _basePort;
        std::unique_ptr<LobbyManager> _lobbyManager;
};
