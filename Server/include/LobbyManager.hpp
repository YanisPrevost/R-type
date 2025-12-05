/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** LobbyManager.hpp
*/

#pragma once

#include <thread>
#include <atomic>
#include <memory>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <cstdint>
#include "BinaryProtocol.hpp"

struct LobbyInstance {
    std::thread thread;
    BINARY::LobbyInfo info;
    std::shared_ptr<std::atomic<int>> playerCount;
    std::shared_ptr<std::atomic<bool>> gameStarted;
    std::shared_ptr<std::atomic<bool>> shouldStop;
    bool isRunning;
};

class LobbyManager {
    private:
        std::unordered_map<uint16_t, LobbyInstance> _lobbies;
        std::mutex _lobbiesMutex;
        uint16_t _basePort;
        bool _debugMode;

        uint16_t findAvailablePort();
        BINARY::LobbyInfo createLobbyInfo(const std::string& name, uint16_t port);
        void launchLobbyThread(uint16_t port,
            std::shared_ptr<std::atomic<int>> playerCount,
            std::shared_ptr<std::atomic<bool>> gameStarted,
            std::shared_ptr<std::atomic<bool>> shouldStop);

        void identifyLobbiesForCleanup(std::vector<uint16_t>& toRemove, std::vector<uint16_t>& toRestart);
        bool isLobbyEmpty(const LobbyInstance& instance) const;
        bool isDefaultLobby(uint16_t port) const;
        void stopLobbyThread(LobbyInstance& instance);
        void restartLobby(uint16_t port, LobbyInstance& instance);
        void restartDefaultLobbies(const std::vector<uint16_t>& toRestart);
        void removeFinishedLobbies(const std::vector<uint16_t>& toRemove);

    public:
        LobbyManager(uint16_t basePort, bool debugMode);
        ~LobbyManager();

        void createLobby(const std::string& name, uint16_t* outPort = nullptr);
        void cleanupFinishedLobbies();
        void stopAll();
        std::vector<BINARY::LobbyInfo> getLobbyList();
        bool hasLobby(uint16_t port) const;
};
