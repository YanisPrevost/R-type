/*
** EPITECH PROJECT, 2025
** R-type
** File description:
** LobbyManager.cpp
*/

#include "../include/LobbyManager.hpp"
#include "../include/ServerCore.hpp"
#include <iostream>
#include <algorithm>

LobbyManager::LobbyManager(uint16_t basePort, bool debugMode)
    : _basePort(basePort), _debugMode(debugMode)
{
}

LobbyManager::~LobbyManager()
{
    stopAll();
}

void LobbyManager::stopAll()
{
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

void LobbyManager::createLobby(const std::string& name, uint16_t* outPort)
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
        std::cout << "[LOBBY_MGR] Creating lobby '" << name << "' on port " << newPort << std::endl;
    }
    _lobbies[newPort] = std::move(instance);
    if (outPort) {
        *outPort = newPort;
    }
}

BINARY::LobbyInfo LobbyManager::createLobbyInfo(const std::string& name, uint16_t port)
{
    BINARY::LobbyInfo info;
    info.port = port;
    info.name = name;
    info.currentPlayers = 0;
    info.maxPlayers = 5;
    return info;
}

void LobbyManager::launchLobbyThread(uint16_t port,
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

void LobbyManager::cleanupFinishedLobbies()
{
    std::lock_guard<std::mutex> lock(_lobbiesMutex);
    std::vector<uint16_t> toRemove;
    std::vector<uint16_t> toRestart;

    identifyLobbiesForCleanup(toRemove, toRestart);
    restartDefaultLobbies(toRestart);
    removeFinishedLobbies(toRemove);
}

void LobbyManager::identifyLobbiesForCleanup(std::vector<uint16_t>& toRemove, std::vector<uint16_t>& toRestart)
{
    for (auto& [port, instance] : _lobbies) {
        if (!isLobbyEmpty(instance)) {
            continue;
        }
        if (isDefaultLobby(port)) {
            toRestart.push_back(port);
            std::cout << "[LOBBY_MGR] Default lobby on port " << port << " is empty and will be restarted." << std::endl;
        } else {
            toRemove.push_back(port);
            std::cout << "[LOBBY_MGR] Lobby on port " << port << " is empty and will be cleaned up." << std::endl;
        }
    }
}

bool LobbyManager::isLobbyEmpty(const LobbyInstance& instance) const
{
    if (!instance.playerCount || !instance.gameStarted) {
        return false;
    }
    int currentPlayers = instance.playerCount->load();
    bool isGameStarted = instance.gameStarted->load();
    return currentPlayers == 0 && isGameStarted;
}

bool LobbyManager::isDefaultLobby(uint16_t port) const
{
    return port == _basePort + 1;
}

void LobbyManager::stopLobbyThread(LobbyInstance& instance)
{
    if (instance.shouldStop) {
        instance.shouldStop->store(true);
    }
    if (instance.thread.joinable()) {
        instance.thread.join();
    }
}

void LobbyManager::restartLobby(uint16_t port, LobbyInstance& instance)
{
    stopLobbyThread(instance);

    auto playerCount = std::make_shared<std::atomic<int>>(0);
    auto gameStarted = std::make_shared<std::atomic<bool>>(false);
    auto shouldStop = std::make_shared<std::atomic<bool>>(false);

    std::thread lobbyThread = std::thread([this, port, playerCount, gameStarted, shouldStop]() {
        launchLobbyThread(port, playerCount, gameStarted, shouldStop);
    });

    instance.thread = std::move(lobbyThread);
    instance.playerCount = playerCount;
    instance.gameStarted = gameStarted;
    instance.shouldStop = shouldStop;
    instance.isRunning = true;
}

void LobbyManager::restartDefaultLobbies(const std::vector<uint16_t>& toRestart)
{
    for (uint16_t port : toRestart) {
        auto& instance = _lobbies[port];
        restartLobby(port, instance);
    }
}

void LobbyManager::removeFinishedLobbies(const std::vector<uint16_t>& toRemove)
{
    for (uint16_t port : toRemove) {
        if (_debugMode) {
            std::cout << "[LOBBY_MGR] Cleaning up finished lobby on port " << port << std::endl;
        }
        auto& instance = _lobbies[port];
        stopLobbyThread(instance);
        _lobbies.erase(port);
    }
}

std::vector<BINARY::LobbyInfo> LobbyManager::getLobbyList()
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
    return list;
}

bool LobbyManager::hasLobby(uint16_t port) const
{
    std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(_lobbiesMutex));

    return _lobbies.find(port) != _lobbies.end();
}

uint16_t LobbyManager::findAvailablePort()
{
    uint16_t candidate = _basePort + 1;

    while (_lobbies.find(candidate) != _lobbies.end()) {
        candidate++;
    }
    return candidate;
}
