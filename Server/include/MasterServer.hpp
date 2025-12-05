/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** MasterServer.hpp - Manages lobbies and game instances
*/

#pragma once

#include <thread>
#include <vector>
#include <map>
#include <mutex>
#include <atomic>
#include <memory>
#include "Network/UdpSocket.hpp"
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
        void cleanupFinishedLobbies();
        BINARY::LobbyInfo createLobbyInfo(const std::string& name, uint16_t port);
        void launchLobbyThread(uint16_t port,
            std::shared_ptr<std::atomic<int>> playerCount,
            std::shared_ptr<std::atomic<bool>> gameStarted,
            std::shared_ptr<std::atomic<bool>> shouldStop);
        void sendLobbyCreatedResponse(uint16_t port, struct sockaddr_in& requester, socklen_t addrLen);

        uint16_t findAvailablePort();
        UdpSocket _socket;
        bool _debugMode;
        std::atomic<bool> _running;

        // Lobby management
        struct LobbyInstance {
            std::thread thread;
            BINARY::LobbyInfo info;
            std::shared_ptr<std::atomic<int>> playerCount;
            std::shared_ptr<std::atomic<bool>> gameStarted;
            std::shared_ptr<std::atomic<bool>> shouldStop;
            bool isRunning;
        };

        std::map<uint16_t, LobbyInstance> _lobbies;
        std::mutex _lobbiesMutex;
        uint16_t _basePort;
};
